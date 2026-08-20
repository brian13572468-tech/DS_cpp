#include <iostream>
#include <vector>
#include <string>

template<typename T> class Tree;

// 1. 純二元樹節點定義：只有左手與右手
template<typename T>
class TreeNode {
    template<typename U> friend class Tree;

public:
    TreeNode(const T& value) : value(value), left(nullptr), right(nullptr) {}

    T value;
    TreeNode<T> *left;  // 左子節點指標
    TreeNode<T> *right; // 右子節點指標
};

// 2. 二元樹類別：包含三序走訪與前序還原演算法
template<typename T>
class Tree {
public:
    Tree() : root(nullptr) {}
    ~Tree() { clear(root); }

    // 遞迴記憶體清理：乾淨的二元樹釋放邏輯
    void clear(TreeNode<T> *node) {
        if (!node) return;
        clear(node->left);  // 先去釋放左邊
        clear(node->right); // 再去釋放右邊
        delete node;        // 最後釋放自己
    }

    // --- 核心二元樹三序走訪 ---

    // A. 前序走訪 (Root -> Left -> Right)
    void printPreorder() const {
        std::cout << "Preorder:  [ ";
        preorder(root);
        std::cout << "]" << std::endl;
    }

    // B. 中序走訪 (Left -> Root -> Right)
    void printInorder() const {
        std::cout << "Inorder:   [ ";
        inorder(root);
        std::cout << "]" << std::endl;
    }

    // C. 後序走訪 (Left -> Right -> Root)
    void printPostorder() const {
        std::cout << "Postorder: [ ";
        postorder(root);
        std::cout << "]" << std::endl;
    }

    // --- 前序字串清單還原成二元運算樹 ---
    void buildFromPreorder(const std::vector<std::string> &preorder_list) {
        int index = 0;
        root = preorderToTreeHelper(preorder_list, index);
    }

private:
    // 前序走訪輔助函式 (V -> L -> R)
    void preorder(TreeNode<T> *node) const {
        if (!node) return;
        std::cout << node->value << " "; // V: 訪問根節點
        preorder(node->left);            // L: 深入左子樹
        preorder(node->right);           // R: 深入右子樹
    }

    // 中序走訪輔助函式 (L -> V -> R)
    void inorder(TreeNode<T> *node) const {
        if (!node) return;
        inorder(node->left);             // L: 深入左子樹
        std::cout << node->value << " "; // V: 訪問根節點
        inorder(node->right);            // R: 深入右子樹
    }

    // 後序走訪輔助函式 (L -> R -> V)
    void postorder(TreeNode<T> *node) const {
        if (!node) return;
        postorder(node->left);           // L: 深入左子樹
        postorder(node->right);          // R: 深入右子樹
        std::cout << node->value << " "; // V: 訪問根節點
    }

    // 檢查是否為數學運算子
    bool isOperator(const std::string &s) const {
        return (s == "+" || s == "-" || s == "*" || s == "/");
    }

    // 講義中的前序建樹演算法（純二元樹指標版）
    TreeNode<std::string>* preorderToTreeHelper(const std::vector<std::string> &preorder_list, int &index) {
        if (index >= preorder_list.size()) return nullptr;
        
        TreeNode<std::string> *node = nullptr;
        
        if (isOperator(preorder_list[index])) {
            // 讀到運算子（如 +, *），代表需要左右兩個小孩，建立節點並繼續往下一層遞迴
            node = new TreeNode<std::string>(preorder_list[index++]);
            node->left = preorderToTreeHelper(preorder_list, index);
            node->right = preorderToTreeHelper(preorder_list, index);
        } else {
            // 讀到數字（運算元），代表抵達樹的最底層（葉子節點），建立節點後直接回傳
            node = new TreeNode<std::string>(preorder_list[index++]);
        }
        return node;
    }

private:
    TreeNode<T> *root;
};

int main() {
    // 建立一個代表數學算式 (5 * 4) + 3 的前序字串清單
    std::vector<std::string> preorder_input = {"+", "*", "5", "4", "3"};

    std::cout << "--- Input Preorder Sequence ---" << std::endl;
    std::cout << "Sequence: [ ";
    for (const auto &token : preorder_input) std::cout << token << " ";
    std::cout << "]" << std::endl << std::endl;

    // 建立純二元樹，並用前序清單建樹
    Tree<std::string> expr_tree;
    expr_tree.buildFromPreorder(preorder_input);

    std::cout << "--- Reconstructed Binary Tree Traversals ---" << std::endl;
    expr_tree.printPreorder();  // 輸出: + * 5 4 3 (Prefix 算式)
    expr_tree.printInorder();   // 輸出: 5 * 4 + 3 (人類習慣的 Infix 算式)
    expr_tree.printPostorder(); // 輸出: 5 4 * 3 + (電腦底層最愛的 Postfix 算式)

    return 0;
}