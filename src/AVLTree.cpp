#include "AVLTree.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>

int AVLTree::height(const Node* n) { return n ? n->height : 0; }

int AVLTree::balanceFactor(const Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

void AVLTree::updateHeight(Node* n) {
    n->height = 1 + std::max(height(n->left), height(n->right));
}

/*  Right rotation (fixes Left-Left):
 *        y                x
 *       / \              / \
 *      x   C    --->    A   y
 *     / \                  / \
 *    A   B                B   C
 */
Node* AVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    Node* B = x->right;
    x->right = y;
    y->left = B;
    updateHeight(y);      // y is now lower, update it first
    updateHeight(x);
    if (verbose) std::cout << "    rotate RIGHT at " << y->key << "\n";
    return x;
}

/*  Left rotation (fixes Right-Right):
 *      x                    y
 *     / \                  / \
 *    A   y      --->      x   C
 *       / \              / \
 *      B   C            A   B
 */
Node* AVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    Node* B = y->left;
    y->left = x;
    x->right = B;
    updateHeight(x);
    updateHeight(y);
    if (verbose) std::cout << "    rotate LEFT  at " << x->key << "\n";
    return y;
}

Node* AVLTree::rebalance(Node* node) {
    updateHeight(node);
    int bf = balanceFactor(node);

    if (bf > 1) {                                   // left heavy
        if (balanceFactor(node->left) >= 0) {       // Left-Left
            if (verbose) std::cout << "  imbalance at " << node->key << " (LL case)\n";
        } else {                                    // Left-Right
            if (verbose) std::cout << "  imbalance at " << node->key << " (LR case)\n";
            node->left = rotateLeft(node->left);
        }
        return rotateRight(node);
    }

    if (bf < -1) {                                  // right heavy
        if (balanceFactor(node->right) <= 0) {      // Right-Right
            if (verbose) std::cout << "  imbalance at " << node->key << " (RR case)\n";
        } else {                                    // Right-Left
            if (verbose) std::cout << "  imbalance at " << node->key << " (RL case)\n";
            node->right = rotateRight(node->right);
        }
        return rotateLeft(node);
    }
    return node;                                    // already balanced
}

Node* AVLTree::insert(Node* node, int key) {
    if (!node) return new Node(key);

    if (key < node->key)       node->left  = insert(node->left, key);
    else if (key > node->key)  node->right = insert(node->right, key);
    else                       return node;         // duplicates ignored

    return rebalance(node);                         // runs on every ancestor
}

void AVLTree::insert(int key) {
    if (verbose) std::cout << "Insert " << key << "\n";
    root = insert(root, key);
}

void AVLTree::destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

void AVLTree::inorder(const Node* n) const {
    if (!n) return;
    inorder(n->left);
    std::cout << n->key << ' ';
    inorder(n->right);
}
void AVLTree::printInorder() const { inorder(root); std::cout << "\n"; }

void AVLTree::print(const Node* n, int depth) const {
    if (!n) return;
    print(n->right, depth + 1);
    std::cout << std::string(depth * 6, ' ') << n->key
              << " (h=" << n->height << ", bf=" << balanceFactor(n) << ")\n";
    print(n->left, depth + 1);
}
void AVLTree::printTree() const { print(root, 0); }

bool AVLTree::checkBalanced(const Node* n) const {
    if (!n) return true;
    return std::abs(balanceFactor(n)) <= 1 &&
           checkBalanced(n->left) && checkBalanced(n->right);
}
bool AVLTree::isBalanced() const { return checkBalanced(root); }
