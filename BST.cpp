#include <iostream>
#include <functional> // For std::reference_wrapper
#include <stdexcept>  // For std::runtime_error

// 1. Base Structure: TreeNode Definition
template<typename T>
struct TreeNode {
    // Grant Tree class access to private/struct members if needed
    // (Though struct members are public by default, keeping teacher's friend declaration)
    template<typename U> friend class Tree;

    TreeNode(const T& value) : value(value), left(nullptr), right(nullptr) {}

    T value;
    TreeNode<T> *left;
    TreeNode<T> *right;
};

// 2. Tree Class (Binary Search Tree)
template<typename T>
class Tree {
public:
    Tree() : root(nullptr) {}

    // Destructor: Safely free all nodes using a recursive helper
    ~Tree() {
        clear(root);
    }

    // Disable copy to prevent shallow copy issues with dynamic memory
    Tree(const Tree &other) = delete;
    Tree &operator=(const Tree &other) = delete;

    // Get Maximum Value: O(h) where h is tree height
    const T &getMax() const {
        if (!root) throw std::runtime_error("Tree is empty");
        TreeNode<T> *now = root;
        while (now->right) now = now->right; // Keep turning right
        return now->value;
    }

    // Get Minimum Value: O(h)
    const T &getMin() const {
        if (!root) throw std::runtime_error("Tree is empty");
        TreeNode<T> *now = root;
        while (now->left) now = now->left; // Keep turning left
        return now->value;
    }

    // Find a value in the tree: O(h)
    bool find(const T &value) {
        TreeNode<T> *now = root;
        while (now) {
            if (value < now->value) {
                now = now->left;
            } else if (value > now->value) {
                now = now->right;
            } else {
                return true; // Value found
            }
        }
        return false; // Value not found
    }

    // Insertion using std::reference_wrapper: O(h)
    void insert(const T &value) {
        std::reference_wrapper<TreeNode<T>*> now = root;
        while (now.get()) {
            if (value < now.get()->value) {
                now = now.get()->left;
            } else if (value > now.get()->value) {
                now = now.get()->right;
            } else {
                return; // Value already exists
            }
        }
        // Insert new node directly into the reference wrapper
        now.get() = new TreeNode<T>(value);
    }

    // Deletion using Double Pointer (Pointer to Pointer): O(h)
    void deleteNode(const T &value) {
        if (!root) return; // Base case: empty tree
        TreeNode<T> **now = &root;
        while (*now) {
            if (value < (*now)->value) {
                now = &(*now)->left;
            } else if (value > (*now)->value) {
                now = &(*now)->right;
            } else {
                // Node found
                TreeNode<T> *toDelete = *now;
                
                if (!toDelete->left && !toDelete->right) {
                    *now = nullptr; // Case 1: Leaf node
                } else if (!toDelete->left) {
                    *now = toDelete->right; // Case 2: Only right child
                } else if (!toDelete->right) {
                    *now = toDelete->left;  // Case 3: Only left child
                } else {
                    // Case 4: Node with two children (Teacher's code completed here)
                    // Strategy: Find the successor (minimum node in the right subtree)
                    TreeNode<T> **successor = &toDelete->right;
                    while ((*successor)->left) {
                        successor = &(*successor)->left;
                    }
                    // Replace toDelete's value with successor's value
                    toDelete->value = (*successor)->value;
                    // Re-assign toDelete to the successor node so it gets deleted instead
                    toDelete = *successor;
                    *successor = toDelete->right; // Bypass the successor node
                }
                delete toDelete; // Delete the actual memory
                return;
            }
        }
    }

    // Public wrapper for inorder traversal print
    void printInorder() const {
        std::cout << "Inorder Traversal: [ ";
        inorder(root);
        std::cout << "]" << std::endl;
    }

private:
    // Recursive helper to delete nodes in post-order
    void clear(TreeNode<T> *node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

    // Recursive helper for inorder traversal (prints sorted elements)
    void inorder(TreeNode<T> *node) const {
        if (!node) return;
        inorder(node->left);
        std::cout << node->value << " ";
        inorder(node->right);
    }

private:
    TreeNode<T> *root;
};

int main() {
    Tree<int> bst;
    std::cout << "--- Initial Empty Tree ---" << std::endl;
    
    // Test Insertion
    std::cout << "--- Inserting 50, 30, 70, 20, 40, 60, 80 ---" << std::endl;
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);
    // BST inorder traversal should print elements in a perfectly sorted ascending order
    bst.printInorder(); 
    std::cout << "Max Value: " << bst.getMax() << std::endl;
    std::cout << "Min Value: " << bst.getMin() << std::endl << std::endl;

    // Test Find
    int target = 40;
    std::cout << "--- Searching for value " << target << " ---" << std::endl;
    std::cout << "Is " << target << " found? " << (bst.find(target) ? "YES" : "NO") << std::endl << std::endl;

    // Test Deletion Case 1: Leaf node (20)
    std::cout << "--- Deleting Leaf Node (20) ---" << std::endl;
    bst.deleteNode(20);
    bst.printInorder();

    // Test Deletion Case 2: Node with one child (30 now only has 40)
    std::cout << "--- Deleting Node with One Child (30) ---" << std::endl;
    bst.deleteNode(30);
    bst.printInorder();

    // Test Deletion Case 3: Node with two children (Root node 50)
    std::cout << "--- Deleting Root Node with Two Children (50) ---" << std::endl;
    bst.deleteNode(50);
    bst.printInorder();

    return 0;
}