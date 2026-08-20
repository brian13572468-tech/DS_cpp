#include <iostream>
#include <algorithm>
#include <vector>

// ==========================================
// 1. AVL Tree 節點結構定義 (TreeNode)
// ==========================================
template<typename T> 
struct TreeNode {
    T _data;
    int _height; // 儲存該子樹的高度
    TreeNode<T> *left;
    TreeNode<T> *right;

    // 建構子：初始高度為 1
    TreeNode(const T& data) 
        : _data(data), _height(1), left(nullptr), right(nullptr) {}

    // 更新當前節點的高度 (Height = max(左高, 右高) + 1)
    void updateHeight() {
        int leftHeight = left ? left->_height : 0;
        int rightHeight = right ? right->_height : 0;
        _height = std::max(leftHeight, rightHeight) + 1;
    }

    // 計算平衡因子 (Balance Factor = 左高 - 右高)
    int balanceFactor() {
        int leftHeight = left ? left->_height : 0;
        int rightHeight = right ? right->_height : 0;
        return leftHeight - rightHeight;
    }
};

// ==========================================
// 2. AVL Tree 類別定義 (AVLTree)
// ==========================================
template<typename T> 
class AVLTree {
public:
    AVLTree() : _root(nullptr) {}
    ~AVLTree() { clear(_root); }

    // 外部調用介面
    void insert(const T &data) {
        _root = insertRec(_root, data);
    }

    void deleteNode(const T &data) {
        _root = deleteRec(_root, data);
    }

    // 中序走訪：印出排序好的結果
    void printInorder() const {
        inorderRec(_root);
        std::cout << "\n";
    }

private:
    TreeNode<T> *_root;

    // --------------------------------------
    // 旋轉操作 (Rotations)
    // --------------------------------------
    
    // 左旋轉 (Left Rotation - RR Case)
    TreeNode<T> *rotateLeft(TreeNode<T> *node) {
        TreeNode<T> *newRoot = node->right;
        node->right = newRoot->left; // 過戶左子樹
        newRoot->left = node;

        // 更新高度 (先更新被降下去的 node，再更新提上來的 newRoot)
        node->updateHeight();
        newRoot->updateHeight();

        return newRoot; // 回傳這棵子樹的新 Root
    }

    // 右旋轉 (Right Rotation - LL Case)
    TreeNode<T> *rotateRight(TreeNode<T> *node) {
        TreeNode<T> *newRoot = node->left;
        node->left = newRoot->right; // 過戶右子樹
        newRoot->right = node;

        // 更新高度
        node->updateHeight();
        newRoot->updateHeight();

        return newRoot; // 回傳這棵子樹的新 Root
    }

    // --------------------------------------
    // 自動重新平衡 (Rebalance)
    // --------------------------------------
    TreeNode<T> *rebalance(TreeNode<T> *node) {
        if (!node) return nullptr;

        // 1. LL Case: 左邊太重 (>1) 且左子樹也是左邊重/平衡 (>=0)
        if (node->balanceFactor() > 1 && node->left && node->left->balanceFactor() >= 0) {
            return rotateRight(node);
        }

        // 2. RR Case: 右邊太重 (<-1) 且右子樹也是右邊重/平衡 (<=0)
        if (node->balanceFactor() < -1 && node->right && node->right->balanceFactor() <= 0) {
            return rotateLeft(node);
        }

        // 3. LR Case: 左邊太重 (>1) 但左子樹是右邊重 (<0)
        if (node->balanceFactor() > 1 && node->left && node->left->balanceFactor() < 0) {
            node->left = rotateLeft(node->left); // 先對左子樹做左旋
            return rotateRight(node);            // 再對自己做右旋
        }

        // 4. RL Case: 右邊太重 (<-1) 但右子樹是左邊重 (>0)
        if (node->balanceFactor() < -1 && node->right && node->right->balanceFactor() > 0) {
            node->right = rotateRight(node->right); // 先對右子樹做右旋
            return rotateLeft(node);                // 再對自己做左旋
        }

        return node; // 平衡狀態，直接回傳
    }

    // --------------------------------------
    // 遞迴插入 (Insert)
    // --------------------------------------
    TreeNode<T> *insertRec(TreeNode<T> *node, const T &d) {
        if (!node) {
            return new TreeNode<T>(d);
        }

        if (d < node->_data) {
            node->left = insertRec(node->left, d);
        } else if (d > node->_data) {
            node->right = insertRec(node->right, d);
        } else {
            return node; // 重複元素，不做動作
        }

        // 1. 向上更新高度
        node->updateHeight();

        // 2. 進行平衡調整
        return rebalance(node);
    }

    // --------------------------------------
    // 遞迴刪除 (Delete)
    // --------------------------------------
    TreeNode<T> *deleteRec(TreeNode<T> *node, const T &d) {
        if (!node) return nullptr;

        // 1. 尋找目標節點
        if (d < node->_data) {
            node->left = deleteRec(node->left, d);
        } else if (d > node->_data) {
            node->right = deleteRec(node->right, d);
        } else {
            // 找到目標節點！分為三種情況刪除
            if (!node->left && !node->right) {
                // Case 1: 葉子節點
                delete node;
                return nullptr;
            } else if (!node->left) {
                // Case 2: 只有右子節點
                TreeNode<T> *temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                // Case 2: 只有左子節點
                TreeNode<T> *temp = node->left;
                delete node;
                return temp;
            } else {
                // Case 3: 有兩個子節點 (找左子樹的最大值替代)
                TreeNode<T> *maxNode = node->left;
                while (maxNode->right) {
                    maxNode = maxNode->right;
                }
                node->_data = maxNode->_data; // 替換數值
                node->left = deleteRec(node->left, maxNode->_data); // 刪除底層重複的節點
            }
        }

        // 2. 向上更新高度
        node->updateHeight();

        // 3. 進行平衡調整
        return rebalance(node);
    }

    // --------------------------------------
    // 輔助函式 (Clear & Print)
    // --------------------------------------
    void clear(TreeNode<T> *node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

    void inorderRec(TreeNode<T> *node) const {
        if (!node) return;
        inorderRec(node->left);
        std::cout << node->_data << "(H:" << node->_height << ", BF:" << node->balanceFactor() << ") ";
        inorderRec(node->right);
    }
};

// ==========================================
// 3. Main 測試範例
// ==========================================
int main() {
    AVLTree<int> tree;

    std::cout << "--- 依次插入: 12, 5, 16, 4, 6, 14, 18, 17, 20 ---\n";
    std::vector<int> nums = {12, 5, 16, 4, 6, 14, 18, 17, 20};
    for (int x : nums) {
        tree.insert(x);
    }

    std::cout << "目前樹的中序走訪結果 (數值, 高度, 平衡因子):\n";
    tree.printInorder();

    std::cout << "\n--- 測試刪除講義範例: Delete 16 ---\n";
    tree.deleteNode(16);

    std::cout << "刪除 16 並且自動重平衡後的走訪結果:\n";
    tree.printInorder();

    return 0;
}