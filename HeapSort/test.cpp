#include "HeapSort.h"
#include <random>
#include <chrono>

template <typename T>
bool check(const std::vector<T>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] < a[i - 1]) {
            return false;
        }
    }
    return true; 
}

// 使用std::sort_heap
template<typename T>
void sortheap(std::vector<T>& v) {
    std::make_heap(v.begin(), v.end());
    std::sort_heap(v.begin(), v.end());
}

template <typename T>
std::vector<T> RandomSequence(int n, int min_val, int max_val) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dis(min_val, max_val);

    std::vector<T> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = dis(gen);
    }
    return sequence;
}

template <typename T>
std::vector<T> OrderedSequence(int n) {
    std::vector<T> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = i;
    }
    return sequence;
}

template <typename T>
std::vector<T> ReverseSequence(int n) {
    std::vector<T> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = n - i - 1;
    }
    return sequence;
}

template <typename T>
std::vector<T> RepetitiveSequence(int n) {
    std::vector<T> sequence(n);
    for (int i = 0; i < n; ++i) {
        sequence[i] = i % 1000;
    }
    return sequence;
}

template <typename T>
void testSort(const std::vector<T>& original, const std::string& testName) {
    std::vector<T> vec = original; // 复制一份原始序列
    
    auto start = std::chrono::high_resolution_clock::now();
    HeapSort(vec);  // 使用自定义的 HeapSort
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << testName << " (HeapSort) took: " << duration << "ms" << std::endl;
    
    // 检查排序结果
    if (check(vec)) {
        std::cout << testName << " passed!" << std::endl;
    } else {
        std::cout << testName << " failed!" << std::endl;
    }
    
    // 对比 std::sort_heap
    std::vector<T> vec2 = original;
    start = std::chrono::high_resolution_clock::now();
    sortheap(vec2);  // 使用sort_heap
    end = std::chrono::high_resolution_clock::now();
    
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << testName << " (std::sort_heap) took: " << duration << "ms" << std::endl;
}

int main() {
    const size_t size = 1000000;  // 每个测试序列的长度
    
    // 测试随机序列
    std::cout << "Testing Random Sequence:" << std::endl;
    auto randomSequence = RandomSequence<int>(size, 0, 2000000000);
    testSort(randomSequence, "Random Sequence");
    
    // 测试升序序列
    std::cout << "\nTesting Ordered Sequence:" << std::endl;
    auto orderedSequence = OrderedSequence<int>(size);
    testSort(orderedSequence, "Ordered Sequence");
    
    // 测试逆序序列
    std::cout << "\nTesting Reverse Sequence:" << std::endl;
    auto reverseSequence = ReverseSequence<int>(size);
    testSort(reverseSequence, "Reverse Sequence");
    
    // 测试部分重复序列
    std::cout << "\nTesting Repetitive Sequence:" << std::endl;
    auto repetitiveSequence = RepetitiveSequence<int>(size);
    testSort(repetitiveSequence, "Repetitive Sequence");

    return 0;
}