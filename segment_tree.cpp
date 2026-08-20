#include <iostream>
#include <vector>
using namespace std;

// ==========================================
// 萬用 Segment Tree 類別 (區間和 + 單點修改)
// ==========================================
class SegmentTree {
private:
    int n;
    vector<int> tree; // 大小開 4 * N  

    // 建樹: 目前區間 [l, r]，樹節點索引為 treeIdx  
    void build(int l, int r, const vector<int>& arr, int treeIdx) {
        if (l == r) {
            tree[treeIdx] = arr[l]; // 葉子節點  
            return;
        }
        int mid = (l + r) / 2;
        build(l, mid, arr, 2 * treeIdx);         // 建立左子樹  
        build(mid + 1, r, arr, 2 * treeIdx + 1); // 建立右子樹  
        
        // Merge (Pull): 父節點 = 左子樹 + 右子樹  
        tree[treeIdx] = tree[2 * treeIdx] + tree[2 * treeIdx + 1];  
    }

    // 區間查詢: 目前區間 [l, r]，欲查詢區間 [ql, qr]  
    int query(int l, int r, int ql, int qr, int treeIdx) const {
        // 情況 1: 完全不重疊 -> 回傳 0  
        if (ql > r || qr < l) return 0;  

        // 情況 2: 完全覆蓋 -> 直接回傳當前預存的值  
        if (ql <= l && r <= qr) return tree[treeIdx];  

        // 情況 3: 部分重疊 -> 對半遞迴  
        int mid = (l + r) / 2;
        return query(l, mid, ql, qr, 2 * treeIdx) + 
               query(mid + 1, r, ql, qr, 2 * treeIdx + 1);  
    }

    // 單點修改: 將 idx 位置的值修改為 val  
    void update(int l, int r, int idx, int val, int treeIdx) {
        if (l == r) {
            tree[treeIdx] = val; // 找到目標 Leaf  
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid) {
            update(l, mid, idx, val, 2 * treeIdx);     // 往左找  
        } else {
            update(mid + 1, r, idx, val, 2 * treeIdx + 1); // 往右找  
        }
        
        // 回溯更新父節點  
        tree[treeIdx] = tree[2 * treeIdx] + tree[2 * treeIdx + 1];  
    }

public:
    // 建構子 1: 給定初始陣列進行建樹  
    SegmentTree(const vector<int>& arr) {
        n = arr.size();
        tree.resize(4 * n, 0); // 開 4N 大小  
        build(0, n - 1, arr, 1); // 從 root (索引 1) 開始建樹  
    }

    // 建構子 2: 只給定大小 N，預設全填 0  
    SegmentTree(int size) : n(size) {
        tree.resize(4 * n, 0);
    }

    // 對外暴露的乾淨介面  
    int querySum(int ql, int qr) const {
        return query(0, n - 1, ql, qr, 1);  
    }

    void updateValue(int idx, int val) {
        update(0, n - 1, idx, val, 1);  
    }
};

// ==========================================
// Main 測試單獨的 Segment Tree
// ==========================================
int main() {
      vector<int> arr = {1, 1, 0, 1, 0}; // 模擬 marker 陣列
    SegmentTree segTree(arr);

      cout << "初始區間 [0, 2] 的和: " << segTree.querySum(0, 2) << "\n"; // 輸出 2[cite: 3]
      cout << "初始區間 [0, 4] 的和: " << segTree.querySum(0, 4) << "\n"; // 輸出 3[cite: 3]

      cout << "\n--- 修改位置 0 為 0，修改位置 2 為 1 ---\n";
    segTree.updateValue(0, 0);
    segTree.updateValue(2, 1);

      cout << "修改後區間 [1, 3] 的和: " << segTree.querySum(1, 3) << "\n"; // 輸出 3[cite: 3]

    return 0;
}