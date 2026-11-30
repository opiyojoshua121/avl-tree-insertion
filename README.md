# AVL Tree Insertion (C++)

Inserts keys into an AVL tree, detects imbalance after each insertion,
and corrects it with LL, RR, LR or RL rotations.

Task keys: `40, 30, 50, 20, 60, 35, 45, 46, 41, 70`, then insert `44`.

## Build and run
    make run

## Structure
    include/AVLTree.h   class and node definition
    src/AVLTree.cpp     insertion, balance factor, rotations
    src/main.cpp        driver for the task above
    docs/flowchart.md   flow diagram (Mermaid, renders on GitHub)
