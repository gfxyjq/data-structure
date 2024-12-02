#ifndef HEAPSORT_H
#define HEAPSORT_H

#include <iostream>
#include <vector>
#include <algorithm>

template <typename T>
void HeapSort(std::vector<T>& a){
    std::make_heap(a.begin(), a.end());     //构建出最大堆
    for(int i = a.size() - 1; i > 0; --i){
        std::pop_heap(a.begin(), a.begin() + i + 1);    //从堆中依次取出最大元素并置于最后一位
    }
}

#endif
