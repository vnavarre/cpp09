#pragma once

#include <vector>
#include <deque>
#include <iostream>
#include <chrono>
#include <set>

class PmergeMe {
public:
    PmergeMe(const std::vector<int>& input);
    void sort();

private:
    std::vector<int> _vec;
    std::deque<int> _deq;

    void fordJohnsonSort(std::vector<int>& container);
    void fordJohnsonSort(std::deque<int>& container);

    template<typename T>
    void mergeInsertionSort(T& container);

    template<typename T>
    void insertRemaining(T& sorted, const T& pending);

    std::vector<int> generateJacobstahl(size_t size) const;
};