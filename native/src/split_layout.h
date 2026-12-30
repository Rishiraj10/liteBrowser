#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace lbsplit {

struct Rect {
    int l = 0, t = 0, r = 0, b = 0;
    int w() const { return r - l; }
    int h() const { return b - t; }
};

struct Divider {
    int node = -1;
    Rect rc;
    bool horizontal = true;
};

class Layout {
public:
    Layout();
    void Clear();
    bool Empty() const;
    int PaneCount() const;
    bool HasTab(int tabId) const;
    std::vector<int> Tabs() const;
    int FirstTab() const;

    void SetSingle(int tabId);
    int InsertAt(int newTab, int targetTab, int edge);
    bool RemoveTab(int tabId);
    bool SwapTabs(int tabA, int tabB);
    bool ReplaceTab(int oldTab, int newTab);

    void Compute(Rect content, int gap, int minPane, std::vector<int>& outTabs, std::vector<Rect>& outRects,
                 std::vector<Divider>& outDividers, bool* outReflowed = nullptr) const;
    bool DragDivider(int nodeIdx, int pointerCoord, Rect content, int gap, int minPane);

    bool ApplyPreset(int preset);
    int Preset() const;

    std::wstring Serialize() const;
    static bool Deserialize(const std::wstring& s, Layout& out);

    // Height of the tree in edges: 0 for an empty layout or a single leaf,
    // 1 for two panes, 2 for a three-leaf comb, 3 for four leaves.
    int MaxDepth() const;

private:
    struct Node {
        bool leaf = true;
        bool horizontal = true;
        float ratio = 0.5f;
        int tabId = 0;
        int a = -1, b = -1;
    };

    std::vector<Node> nodes_;   // index 0 = root; dead slots may remain after collapses
    int preset_ = -1;

    int NewLeaf(int tabId);
    int AddInternalPlaceholder(bool horizontal, float ratio);
    void SetChildren(int parent, int a, int b);
    int FindLeafRec(int idx, int tabId) const;
    int FindLeaf(int tabId) const;
    bool FindParentRec(int idx, int target, int& parent, bool& isA) const;
    bool CollapseLeaf(int leafIdx);
    void CollectTabsRec(int idx, std::vector<int>& out) const;
    int FindRect(int target, Rect content, int gap, int minPane, Rect& out) const;
    void CollectRectsRec(int idx, Rect rc, int gap, int minPane, std::vector<int>& outTabs,
                         std::vector<Rect>& outRects, std::vector<Divider>& outDividers) const;
    bool IsLinear4(bool* horizontalOut = nullptr) const;
    void CollectInternalRec(int idx, std::vector<int>& out) const;
    int MaxDepthRec(int idx, int depth) const;

    // Smallest extent a subtree needs along one axis to keep every leaf at least minPane big:
    // children along the axis add up (plus gaps), children across the axis share the same space.
    int MinExtent(int idx, bool horizontalAxis, int gap, int minPane) const;
    static int FirstSize(int total, int gap, int minFirst, int minSecond, float ratio);
    void ChildRects(const Node& n, Rect rc, int gap, int minPane, Rect& first, Rect& second) const;
    static void DividerRect(bool horizontalNode, Rect parent, const Rect& first, const Rect& second, Rect& out);

    void SerializeRec(int idx, std::wstring& out) const;
    static bool ParseUInt(const std::wstring& s, std::size_t& pos, long long& value);
    static bool ParseRatio(const std::wstring& s, std::size_t& pos, float& value);
    static bool ParseNode(const std::wstring& s, std::size_t& pos, int depth, std::vector<Node>& nodes,
                          int& leafCount, int& outIdx);
};

} // namespace lbsplit
