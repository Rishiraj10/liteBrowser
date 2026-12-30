#include "split_layout.h"

#include <algorithm>
#include <utility>

namespace lbsplit {

Layout::Layout() = default;

void Layout::Clear() {
    nodes_.clear();
    preset_ = -1;
}

bool Layout::Empty() const {
    return nodes_.empty();
}

int Layout::NewLeaf(int tabId) {
    Node n;
    n.leaf = true;
    n.tabId = tabId;
    nodes_.push_back(n);
    return static_cast<int>(nodes_.size()) - 1;
}

int Layout::AddInternalPlaceholder(bool horizontal, float ratio) {
    Node n;
    n.leaf = false;
    n.horizontal = horizontal;
    n.ratio = ratio;
    n.tabId = 0;
    n.a = -1;
    n.b = -1;
    nodes_.push_back(n);
    return static_cast<int>(nodes_.size()) - 1;
}

void Layout::SetChildren(int parent, int a, int b) {
    nodes_[parent].a = a;
    nodes_[parent].b = b;
}

int Layout::FindLeafRec(int idx, int tabId) const {
    if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return -1;
    const Node& n = nodes_[idx];
    if (n.leaf) return n.tabId == tabId ? idx : -1;
    int found = FindLeafRec(n.a, tabId);
    if (found >= 0) return found;
    return FindLeafRec(n.b, tabId);
}

int Layout::FindLeaf(int tabId) const {
    if (nodes_.empty()) return -1;
    return FindLeafRec(0, tabId);
}

bool Layout::HasTab(int tabId) const {
    return FindLeaf(tabId) >= 0;
}

void Layout::CollectTabsRec(int idx, std::vector<int>& out) const {
    if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return;
    const Node& n = nodes_[idx];
    if (n.leaf) {
        out.push_back(n.tabId);
        return;
    }
    CollectTabsRec(n.a, out);
    CollectTabsRec(n.b, out);
}

std::vector<int> Layout::Tabs() const {
    std::vector<int> out;
    if (!nodes_.empty()) CollectTabsRec(0, out);
    return out;
}

int Layout::PaneCount() const {
    return static_cast<int>(Tabs().size());
}

int Layout::FirstTab() const {
    int idx = 0;
    while (idx >= 0 && idx < static_cast<int>(nodes_.size())) {
        const Node& n = nodes_[idx];
        if (n.leaf) return n.tabId;
        idx = n.a;
    }
    return 0;
}

void Layout::SetSingle(int tabId) {
    nodes_.clear();
    preset_ = -1;
    if (tabId > 0) NewLeaf(tabId);
}

bool Layout::FindParentRec(int idx, int target, int& parent, bool& isA) const {
    if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return false;
    const Node& n = nodes_[idx];
    if (n.leaf) return false;
    if (n.a == target) {
        parent = idx;
        isA = true;
        return true;
    }
    if (n.b == target) {
        parent = idx;
        isA = false;
        return true;
    }
    if (FindParentRec(n.a, target, parent, isA)) return true;
    return FindParentRec(n.b, target, parent, isA);
}

bool Layout::CollapseLeaf(int leafIdx) {
    if (leafIdx <= 0 || leafIdx >= static_cast<int>(nodes_.size())) return false;
    int parent = -1;
    bool isA = false;
    if (!FindParentRec(0, leafIdx, parent, isA)) return false;
    const int siblingIdx = isA ? nodes_[parent].b : nodes_[parent].a;
    if (siblingIdx < 0 || siblingIdx >= static_cast<int>(nodes_.size())) return false;
    // The sibling takes the parent's place. The old sibling slot and any dead
    // nodes beneath it stay in the array but are unreachable from the root.
    const Node sibling = nodes_[siblingIdx];
    nodes_[parent] = sibling;
    return true;
}

int Layout::InsertAt(int newTab, int targetTab, int edge) {
    if (edge < 0 || edge > 3) return 3;
    int targetIdx = FindLeaf(targetTab);
    if (targetIdx < 0) return 3;
    if (newTab == targetTab) return 2;

    const int existingIdx = FindLeaf(newTab);
    const bool moved = existingIdx >= 0;

    if (existingIdx >= 0) {
        // The pane leaves its old slot first, so moving a pane works the same with 4 panes
        // as with 2 or 3 (4 -> 3 -> 4): the drop edge decides where it lands.
        if (!CollapseLeaf(existingIdx)) return 5;
        targetIdx = FindLeaf(targetTab);
        if (targetIdx < 0) return 3;
    } else if (PaneCount() >= 4) {
        return 5;
    }

    // Split the target leaf in place: it becomes the new internal node and its
    // two children are appended at the end of the array.
    const int oldTab = nodes_[targetIdx].tabId;
    const int oldLeaf = NewLeaf(oldTab);
    const int newLeaf = NewLeaf(newTab);
    Node internal;
    internal.leaf = false;
    internal.horizontal = (edge == 0 || edge == 1);
    internal.ratio = 0.5f;
    internal.tabId = 0;
    const bool newFirst = (edge == 0 || edge == 2);
    internal.a = newFirst ? newLeaf : oldLeaf;
    internal.b = newFirst ? oldLeaf : newLeaf;
    nodes_[targetIdx] = internal;
    preset_ = -1;
    return moved ? 1 : 0;
}

bool Layout::RemoveTab(int tabId) {
    const int idx = FindLeaf(tabId);
    if (idx < 0) return false;
    if (nodes_[0].leaf) {
        nodes_.clear();
        preset_ = -1;
        return true;
    }
    if (!CollapseLeaf(idx)) return false;
    preset_ = -1;
    return true;
}

bool Layout::SwapTabs(int tabA, int tabB) {
    const int ia = FindLeaf(tabA);
    const int ib = FindLeaf(tabB);
    if (ia < 0 || ib < 0) return false;
    if (ia != ib) {
        std::swap(nodes_[ia].tabId, nodes_[ib].tabId);
        preset_ = -1;
    }
    return true;
}

bool Layout::ReplaceTab(int oldTab, int newTab) {
    const int idx = FindLeaf(oldTab);
    if (idx < 0) return false;
    if (oldTab != newTab) {
        nodes_[idx].tabId = newTab;
        preset_ = -1;
    }
    return true;
}

int Layout::MinExtent(int idx, bool horizontalAxis, int gap, int minPane) const {
    if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return minPane > 0 ? minPane : 0;
    const Node& n = nodes_[idx];
    if (n.leaf) return minPane > 0 ? minPane : 0;
    const int g = gap < 0 ? 0 : gap;
    const int a = MinExtent(n.a, horizontalAxis, gap, minPane);
    const int b = MinExtent(n.b, horizontalAxis, gap, minPane);
    if (n.horizontal == horizontalAxis) return a + g + b;
    return a > b ? a : b;
}

int Layout::FirstSize(int total, int gap, int minFirst, int minSecond, float ratio) {
    long long avail = static_cast<long long>(total) - static_cast<long long>(gap);
    if (avail < 0) avail = 0;
    const long long lo = minFirst > 0 ? static_cast<long long>(minFirst) : 0LL;
    const long long hi = avail - (minSecond > 0 ? static_cast<long long>(minSecond) : 0LL);
    if (hi < lo) return static_cast<int>(avail / 2);
    double raw = static_cast<double>(avail) * static_cast<double>(ratio);
    if (raw < static_cast<double>(lo)) raw = static_cast<double>(lo);
    if (raw > static_cast<double>(hi)) raw = static_cast<double>(hi);
    long long size = static_cast<long long>(raw + 0.5);
    if (size < lo) size = lo;
    if (size > hi) size = hi;
    return static_cast<int>(size);
}

void Layout::ChildRects(const Node& n, Rect rc, int gap, int minPane, Rect& first, Rect& second) const {
    const bool axisHoriz = n.horizontal;
    const int total = axisHoriz ? rc.w() : rc.h();
    const long long avail = static_cast<long long>(total) - (gap < 0 ? 0 : gap);
    const int minA = MinExtent(n.a, axisHoriz, gap, minPane);
    const int minB = MinExtent(n.b, axisHoriz, gap, minPane);
    // Keep every nested pane at the minimum size when the space allows it; in a layout too small
    // for that (for example four equal rows in a short window) only guard the two sides.
    int f;
    if (static_cast<long long>(minA) + minB <= avail) f = FirstSize(total, gap, minA, minB, n.ratio);
    else f = FirstSize(total, gap, minPane, minPane, n.ratio);
    if (axisHoriz) {
        first = Rect{rc.l, rc.t, rc.l + f, rc.b};
        second = Rect{rc.l + f + gap, rc.t, rc.r, rc.b};
    } else {
        first = Rect{rc.l, rc.t, rc.r, rc.t + f};
        second = Rect{rc.l, rc.t + f + gap, rc.r, rc.b};
    }
}

void Layout::DividerRect(bool horizontalNode, Rect parent, const Rect& first, const Rect& second, Rect& out) {
    if (horizontalNode) {
        // Children side by side: the gap is a vertical strip.
        out = Rect{first.r, parent.t, second.l, parent.b};
    } else {
        // Children stacked: the gap is a horizontal strip.
        out = Rect{parent.l, first.b, parent.r, second.t};
    }
}

void Layout::CollectRectsRec(int idx, Rect rc, int gap, int minPane, std::vector<int>& outTabs,
                             std::vector<Rect>& outRects, std::vector<Divider>& outDividers) const {
    if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return;
    const Node& n = nodes_[idx];
    if (n.leaf) {
        outTabs.push_back(n.tabId);
        outRects.push_back(rc);
        return;
    }
    Rect first;
    Rect second;
    ChildRects(n, rc, gap, minPane, first, second);
    Divider d;
    d.node = idx;
    DividerRect(n.horizontal, rc, first, second, d.rc);
    d.horizontal = !n.horizontal;
    outDividers.push_back(d);
    CollectRectsRec(n.a, first, gap, minPane, outTabs, outRects, outDividers);
    CollectRectsRec(n.b, second, gap, minPane, outTabs, outRects, outDividers);
}

bool Layout::IsLinear4(bool* horizontalOut) const {
    if (nodes_.empty()) return false;
    std::vector<int> stack;
    stack.push_back(0);
    int internalCount = 0;
    int orientation = -1;
    while (!stack.empty()) {
        const int idx = stack.back();
        stack.pop_back();
        if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return false;
        const Node& n = nodes_[idx];
        if (n.leaf) continue;
        const int dir = n.horizontal ? 1 : 0;
        if (orientation < 0) orientation = dir;
        else if (orientation != dir) return false;
        ++internalCount;
        stack.push_back(n.a);
        stack.push_back(n.b);
    }
    if (internalCount == 3 && horizontalOut) *horizontalOut = (orientation == 1);
    return internalCount == 3;
}

void Layout::CollectInternalRec(int idx, std::vector<int>& out) const {
    if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return;
    const Node& n = nodes_[idx];
    if (n.leaf) return;
    out.push_back(idx);
    CollectInternalRec(n.a, out);
    CollectInternalRec(n.b, out);
}

void Layout::Compute(Rect content, int gap, int minPane, std::vector<int>& outTabs, std::vector<Rect>& outRects,
                     std::vector<Divider>& outDividers, bool* outReflowed) const {
    outTabs.clear();
    outRects.clear();
    outDividers.clear();
    if (outReflowed) *outReflowed = false;
    if (nodes_.empty()) return;

    const int g = gap < 0 ? 0 : gap;
    CollectRectsRec(0, content, g, minPane, outTabs, outRects, outDividers);

    // Display-only reflow for four equal columns/rows squeezed too small:
    // show the same leaves as a 2x2 grid without mutating the tree.
    bool linearH = false;
    if (outRects.size() == 4 && IsLinear4(&linearH)) {
        // Columns are squeezed when too narrow, rows when too short. The first panes in line
        // hold their minimum while the last ones collapse, so look at the smallest pane: once it
        // falls under 70% of the minimum pane size the line layout is no longer usable and the
        // 2x2 grid takes over (four equal columns/rows that merely sit near the minimum keep
        // their layout, for example the 4-rows preset in a normal window).
        const int crampedBelow = (minPane * 7) / 10;
        bool allNarrow = false;
        if (minPane > 0) {
            for (const Rect& r : outRects) {
                const int span = linearH ? r.w() : r.h();
                if (span < crampedBelow) { allNarrow = true; break; }
            }
        }
        if (allNarrow) {
            {
                const int topH = FirstSize(content.h(), g, minPane, minPane, 0.5f);
                const Rect top{content.l, content.t, content.r, content.t + topH};
                const Rect bottom{content.l, content.t + topH + g, content.r, content.b};
                const int shearedW = FirstSize(content.w(), g, minPane, minPane, 0.5f);
                const Rect topLeft{content.l, top.t, content.l + shearedW, top.b};
                const Rect topRight{content.l + shearedW + g, top.t, content.r, top.b};
                const Rect bottomLeft{content.l, bottom.t, content.l + shearedW, bottom.b};
                const Rect bottomRight{content.l + shearedW + g, bottom.t, content.r, bottom.b};

                outTabs = Tabs();
                outRects.clear();
                outRects.push_back(topLeft);
                outRects.push_back(topRight);
                outRects.push_back(bottomLeft);
                outRects.push_back(bottomRight);
                // No draggable dividers on the reflowed grid: its lines are not tree nodes,
                // so resizing stays off until the panes fit their linear layout again.
                outDividers.clear();
                if (outReflowed) *outReflowed = true;
                return;
            }
        }
    }
}

int Layout::FindRect(int target, Rect content, int gap, int minPane, Rect& out) const {
    if (nodes_.empty()) return -1;
    const int g = gap < 0 ? 0 : gap;
    int idx = 0;
    Rect rc = content;
    for (int guard = 0; guard < 64; ++guard) {
        if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return -1;
        const Node& n = nodes_[idx];
        if (n.leaf) return -1;
        if (idx == target) {
            out = rc;
            return 0;
        }
        Rect first;
        Rect second;
        ChildRects(n, rc, g, minPane, first, second);
        if (target == n.a) {
            idx = n.a;
            rc = first;
        } else if (target == n.b) {
            idx = n.b;
            rc = second;
        } else {
            return -1;
        }
    }
    return -1;
}

bool Layout::DragDivider(int nodeIdx, int pointerCoord, Rect content, int gap, int minPane) {
    if (nodeIdx < 0 || nodeIdx >= static_cast<int>(nodes_.size())) return false;
    if (nodes_[nodeIdx].leaf) return false;
    Rect rc;
    if (FindRect(nodeIdx, content, gap, minPane, rc) != 0) return false;

    const Node& n = nodes_[nodeIdx];
    const int g = gap < 0 ? 0 : gap;
    const double span = n.horizontal ? static_cast<double>(rc.w() - g) : static_cast<double>(rc.h() - g);
    if (span <= 0.0) return false;
    const double start = n.horizontal ? static_cast<double>(rc.l) : static_cast<double>(rc.t);
    double ratio = (static_cast<double>(pointerCoord) - start) / span;

    // Each side keeps room for every pane it contains (a side that holds a sub-split needs one
    // minimum pane per leaf plus the gaps between them), so dragging one divider never squeezes a
    // neighbouring pane below the minimum size.
    const bool axisHoriz = n.horizontal;
    const double minA = static_cast<double>(MinExtent(n.a, axisHoriz, g, minPane));
    const double minB = static_cast<double>(MinExtent(n.b, axisHoriz, g, minPane));
    double lo = minA / span;
    double hi = 1.0 - minB / span;
    if (lo <= hi) {
        if (lo < 0.10) lo = 0.10;
        if (hi > 0.90) hi = 0.90;
    } else {
        // The layout is too small for every pane at the minimum size: fall back to keeping one
        // minimum pane on each side (nested panes are necessarily cramped at this size).
        const double minSize = minPane > 0 ? static_cast<double>(minPane) : 0.0;
        if (span >= 2.0 * minSize) {
            lo = minSize / span;
            hi = 1.0 - lo;
        } else {
            lo = 0.25;
            hi = 0.75;
        }
    }
    if (ratio < lo) ratio = lo;
    if (ratio > hi) ratio = hi;

    const float rounded = static_cast<float>(static_cast<int>(ratio * 1000.0 + 0.5)) / 1000.0f;
    if (rounded == n.ratio) return false;
    nodes_[nodeIdx].ratio = rounded;
    preset_ = -1;   // custom proportions now: no longer the equal preset that was applied
    return true;
}

bool Layout::ApplyPreset(int preset) {
    const int count = PaneCount();
    if (count <= 1) return true;
    int allowed = 0;
    if (count == 2) allowed = 2;
    else if (count == 3) allowed = 4;
    else if (count == 4) allowed = 3;
    if (preset < 0 || preset >= allowed) return false;

    const std::vector<int> tabs = Tabs();
    nodes_.clear();

    if (count == 2) {
        const int root = AddInternalPlaceholder(preset == 0, 0.5f);
        const int l0 = NewLeaf(tabs[0]);
        const int l1 = NewLeaf(tabs[1]);
        SetChildren(root, l0, l1);
    } else if (count == 3) {
        if (preset == 0 || preset == 1) {
            const bool horiz = (preset == 0);
            const int root = AddInternalPlaceholder(horiz, 1.0f / 3.0f);
            const int l0 = NewLeaf(tabs[0]);
            const int mid = AddInternalPlaceholder(horiz, 0.5f);
            const int l1 = NewLeaf(tabs[1]);
            const int l2 = NewLeaf(tabs[2]);
            SetChildren(mid, l1, l2);
            SetChildren(root, l0, mid);
        } else if (preset == 2) {
            const int root = AddInternalPlaceholder(true, 0.5f);
            const int l0 = NewLeaf(tabs[0]);
            const int mid = AddInternalPlaceholder(false, 0.5f);
            const int l1 = NewLeaf(tabs[1]);
            const int l2 = NewLeaf(tabs[2]);
            SetChildren(mid, l1, l2);
            SetChildren(root, l0, mid);
        } else {
            const int root = AddInternalPlaceholder(false, 0.5f);
            const int l0 = NewLeaf(tabs[0]);
            const int mid = AddInternalPlaceholder(true, 0.5f);
            const int l1 = NewLeaf(tabs[1]);
            const int l2 = NewLeaf(tabs[2]);
            SetChildren(mid, l1, l2);
            SetChildren(root, l0, mid);
        }
    } else {
        if (preset == 0) {
            const int root = AddInternalPlaceholder(false, 0.5f);
            const int left = AddInternalPlaceholder(true, 0.5f);
            const int l0 = NewLeaf(tabs[0]);
            const int l1 = NewLeaf(tabs[1]);
            const int right = AddInternalPlaceholder(true, 0.5f);
            const int l2 = NewLeaf(tabs[2]);
            const int l3 = NewLeaf(tabs[3]);
            SetChildren(left, l0, l1);
            SetChildren(right, l2, l3);
            SetChildren(root, left, right);
        } else {
            const bool horiz = (preset == 1);
            const int root = AddInternalPlaceholder(horiz, 0.25f);
            const int l0 = NewLeaf(tabs[0]);
            const int n1 = AddInternalPlaceholder(horiz, 1.0f / 3.0f);
            const int l1 = NewLeaf(tabs[1]);
            const int n2 = AddInternalPlaceholder(horiz, 0.5f);
            const int l2 = NewLeaf(tabs[2]);
            const int l3 = NewLeaf(tabs[3]);
            SetChildren(n2, l2, l3);
            SetChildren(n1, l1, n2);
            SetChildren(root, l0, n1);
        }
    }

    preset_ = preset;
    return true;
}

int Layout::Preset() const {
    return preset_;
}

void Layout::SerializeRec(int idx, std::wstring& out) const {
    if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return;
    const Node& n = nodes_[idx];
    if (n.leaf) {
        out += L'L';
        out += std::to_wstring(n.tabId);
        return;
    }
    out += n.horizontal ? L'H' : L'V';
    int hundredths = static_cast<int>(n.ratio * 100.0f + 0.5f);
    if (hundredths < 0) hundredths = 0;
    if (hundredths > 100) hundredths = 100;
    out += static_cast<wchar_t>(L'0' + (hundredths / 100) % 10);
    out += L'.';
    out += static_cast<wchar_t>(L'0' + (hundredths / 10) % 10);
    out += static_cast<wchar_t>(L'0' + (hundredths % 10));
    out += L'(';
    SerializeRec(n.a, out);
    out += L'|';
    SerializeRec(n.b, out);
    out += L')';
}

std::wstring Layout::Serialize() const {
    std::wstring out;
    if (!nodes_.empty()) SerializeRec(0, out);
    return out;
}

bool Layout::ParseUInt(const std::wstring& s, std::size_t& pos, long long& value) {
    if (pos >= s.size() || s[pos] < L'0' || s[pos] > L'9') return false;
    value = 0;
    while (pos < s.size() && s[pos] >= L'0' && s[pos] <= L'9') {
        const int digit = static_cast<int>(s[pos] - L'0');
        if (value > (4000000000LL - digit) / 10) return false;
        value = value * 10 + digit;
        ++pos;
    }
    return true;
}

bool Layout::ParseRatio(const std::wstring& s, std::size_t& pos, float& value) {
    long long whole = 0;
    if (!ParseUInt(s, pos, whole)) return false;
    if (whole > 1000) return false;
    if (pos >= s.size() || s[pos] != L'.') return false;
    ++pos;
    if (pos >= s.size() || s[pos] < L'0' || s[pos] > L'9') return false;

    double frac = 0.0;
    double scale = 1.0;
    bool saturated = false;
    while (pos < s.size() && s[pos] >= L'0' && s[pos] <= L'9') {
        const int digit = static_cast<int>(s[pos] - L'0');
        if (!saturated) {
            frac = frac * 10.0 + static_cast<double>(digit);
            scale *= 10.0;
            if (scale > 1.0e12) saturated = true;
        }
        ++pos;
    }
    const double v = static_cast<double>(whole) + frac / scale;
    if (v < 0.05 || v > 0.95) return false;
    value = static_cast<float>(v);
    return true;
}

bool Layout::ParseNode(const std::wstring& s, std::size_t& pos, int depth, std::vector<Node>& nodes,
                       int& leafCount, int& outIdx) {
    if (depth > 4 || pos >= s.size()) return false;
    const wchar_t c = s[pos];
    if (c == L'L') {
        ++pos;
        long long id = 0;
        if (!ParseUInt(s, pos, id)) return false;
        if (id <= 0 || id > 2147483647LL) return false;
        if (++leafCount > 4) return false;
        for (const Node& existing : nodes) {
            if (existing.leaf && existing.tabId == static_cast<int>(id)) return false;
        }
        Node n;
        n.leaf = true;
        n.tabId = static_cast<int>(id);
        nodes.push_back(n);
        outIdx = static_cast<int>(nodes.size()) - 1;
        return true;
    }
    if (c != L'H' && c != L'V') return false;

    ++pos;
    float ratio = 0.5f;
    if (!ParseRatio(s, pos, ratio)) return false;
    if (pos >= s.size() || s[pos] != L'(') return false;
    ++pos;

    const int myIdx = static_cast<int>(nodes.size());
    Node n;
    n.leaf = false;
    n.horizontal = (c == L'H');
    n.ratio = ratio;
    n.tabId = 0;
    n.a = -1;
    n.b = -1;
    nodes.push_back(n);

    int a = -1;
    int b = -1;
    if (!ParseNode(s, pos, depth + 1, nodes, leafCount, a)) return false;
    if (pos >= s.size() || s[pos] != L'|') return false;
    ++pos;
    if (!ParseNode(s, pos, depth + 1, nodes, leafCount, b)) return false;
    if (pos >= s.size() || s[pos] != L')') return false;
    ++pos;

    nodes[myIdx].a = a;
    nodes[myIdx].b = b;
    outIdx = myIdx;
    return true;
}

bool Layout::Deserialize(const std::wstring& s, Layout& out) {
    if (s.empty()) return false;
    std::vector<Node> parsed;
    std::size_t pos = 0;
    int leafCount = 0;
    int rootIdx = -1;
    if (!ParseNode(s, pos, 0, parsed, leafCount, rootIdx)) return false;
    if (pos != s.size()) return false;
    if (rootIdx != 0 || leafCount < 1 || leafCount > 4) return false;

    Layout tmp;
    tmp.nodes_ = std::move(parsed);
    tmp.preset_ = -1;
    out = std::move(tmp);
    return true;
}

int Layout::MaxDepthRec(int idx, int depth) const {
    if (idx < 0 || idx >= static_cast<int>(nodes_.size())) return depth;
    const Node& n = nodes_[idx];
    if (n.leaf) return depth;
    return std::max(MaxDepthRec(n.a, depth + 1), MaxDepthRec(n.b, depth + 1));
}

int Layout::MaxDepth() const {
    if (nodes_.empty()) return 0;
    return MaxDepthRec(0, 0);
}

} // namespace lbsplit
