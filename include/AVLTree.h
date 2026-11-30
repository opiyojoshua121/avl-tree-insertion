#ifndef AVL_TREE_H
#define AVL_TREE_H

struct Node {
    int key;
    int height;          // height of a leaf = 1
    Node* left;
    Node* right;
    explicit Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
public:
    AVLTree() : root(nullptr), verbose(true) {}
    ~AVLTree() { destroy(root); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(int key);                 // insert + rebalance
    void setVerbose(bool v) { verbose = v; }

    void printInorder() const;            // sorted keys
    void printTree() const;               // sideways picture of the tree
    bool isBalanced() const;              // verifies the AVL property

private:
    Node* root;
    bool verbose;

    static int  height(const Node* n);
    static int  balanceFactor(const Node* n);   // height(left) - height(right)
    static void updateHeight(Node* n);

    // rotations (each returns the new root of the subtree)
    Node* rotateRight(Node* y);
    Node* rotateLeft(Node* x);

    Node* insert(Node* node, int key);          // recursive BST insert + fix-up
    Node* rebalance(Node* node);                // detects and corrects imbalance

    void destroy(Node* n);
    void inorder(const Node* n) const;
    void print(const Node* n, int depth) const;
    bool checkBalanced(const Node* n) const;
};

#endif
