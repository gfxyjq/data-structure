#include "List.h"
#include <iostream>
#include <string>

// 为了简化输出，我们定义一个辅助函数来打印链表的内容
template<typename T>
void printList(const List<T>& list) 
{
    for (const auto& item : list) 
    {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

int main() {
    // 测试默认构造函数
    List<int> list1;

    // 测试列表初始化构造函数
    List<int> list2 = {1, 2, 3, 4, 5};

    // 测试拷贝构造函数
    List<int> list3(list2);

    // 测试移动构造函数
    List<int> list4(std::move(list2));

    // 测试赋值运算符
    list1 = list3;

    // 测试迭代器
    for (auto it = list1.begin(); it != list1.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    // 测试大小和空检查
    std::cout << "Size of list1: " << list1.size() << std::endl;
    std::cout << "list1 empty: " << (list1.empty() ? "true" : "false") << std::endl;

    // 测试元素访问
    std::cout << "Front of list1: " << list1.front() << std::endl;
    std::cout << "Back of list1: " << list1.back() << std::endl;

    // 测试插入操作
    list1.push_front(10);
    list1.push_back(20);
    auto it = list1.begin();
    ++it;
    list1.insert(it, 15);

    // 打印链表内容
    std::cout << "List after insertions: ";
    printList(list1);

    // 测试删除操作
    list1.pop_front();
    list1.pop_back();
    list1.erase(++list1.begin()); // Erase the element '3'

    // 打印链表内容
    std::cout << "List after deletions: ";
    printList(list1);

    // 测试迭代器的自增和自减
    it = list1.begin();
    std::cout << "Iterator increment: " << *(++it) << std::endl;
    std::cout << "Iterator decrement: " << *(--it) << std::endl;

    // 测试链表的赋值和移动赋值
    List<std::string> listStrings;
    listStrings.push_back("Hello");
    listStrings.push_back("World");
    List<std::string> listStringsCopy = listStrings; // 测试拷贝赋值
    List<std::string> listStringsMove(std::move(listStrings)); // 测试移动赋值

    // 打印字符串链表内容
    std::cout << "List of strings (copy): ";
    printList(listStringsCopy);
    std::cout << "List of strings (move): ";
    printList(listStringsMove);

     // 测试清空操作
    list1.clear();
    std::cout << "List after clear: ";
    printList(list1);

    return 0;
}