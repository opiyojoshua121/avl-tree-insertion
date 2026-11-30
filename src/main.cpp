#include "AVLTree.h"
#include <iostream>
#include <vector>

int main() {
    AVLTree tree;
    tree.setVerbose(false);

    // Initial keys from the question
    std::vector<int> keys = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    for (int k : keys) tree.insert(k);

    std::cout << "=== Tree before inserting 44 ===\n";
    tree.printTree();
    std::cout << "Balanced: " << std::boolalpha << tree.isBalanced() << "\n\n";

    // Now insert 44 with the rotation trace turned on
    tree.setVerbose(true);
    tree.insert(44);

    std::cout << "\n=== Tree after inserting 44 ===\n";
    tree.printTree();
    std::cout << "In-order : ";
    tree.printInorder();
    std::cout << "Balanced : " << tree.isBalanced() << "\n";
    return 0;
}
