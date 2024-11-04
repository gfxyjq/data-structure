#include <iostream>
#include "BinarySearchTree.h" 

void testRemove() {
    BinarySearchTree<int> bst;

    // 测试插入功能
    bst.insert(50);
    bst.insert(30);
    bst.insert(70);
    bst.insert(20);
    bst.insert(40);
    bst.insert(60);
    bst.insert(80);

    // 打印初始树结构
    std::cout << "Initial Tree:" << std::endl;
    bst.printTree();

    // 测试删除没有子节点的节点（叶子节点）
    std::cout << "Removing leaf node 20..." << std::endl;
    bst.remove(20);
    bst.printTree();

    // 测试删除有一个子节点的节点
    std::cout << "Removing node with one child 30..." << std::endl;
    bst.remove(30);
    bst.printTree();

    // 测试删除有两个子节点的节点
    std::cout << "Removing node with two children 50..." << std::endl;
    bst.remove(50);
    bst.printTree();

    // 测试删除最大节点
    std::cout << "Removing maximum element 80..." << std::endl;
    bst.remove(80);
    bst.printTree();

    // 测试删除最小节点
    std::cout << "Removing minimum element 40..." << std::endl;
    bst.remove(40);
    bst.printTree();

    // 测试删除不存在的元素
    std::cout << "Attempting to remove non-existent element 100..." << std::endl;
    bst.remove(100);  // 这应该不会改变树的结构
    bst.printTree();

    // 测试清空树
    std::cout << "Removing all remaining elements..." << std::endl;
    bst.makeEmpty();
    bst.printTree();
}

int main() {
    testRemove();
    return 0;
}