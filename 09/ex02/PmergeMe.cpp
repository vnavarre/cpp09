#include "PmergeMe.hpp"

PmergeMe::PmergeMe(const std::vector<int>& input)
    : _vec(input), _deq(input.begin(), input.end()) {}

void PmergeMe::sort()
{
    std::cout << "First: [...] ";
   for (size_t i = _vec.size() - 4; i < _vec.size(); ++i)
        std::cout << _vec[i] << " ";
    auto startVec = std::chrono::high_resolution_clock::now();
    fordJohnsonSort(_vec);
    auto endVec = std::chrono::high_resolution_clock::now();

    auto startDeq = std::chrono::high_resolution_clock::now();
    fordJohnsonSort(_deq);
    auto endDeq = std::chrono::high_resolution_clock::now();
    std::cout << std::endl;
    std::cout << "Sorted: [...] ";
    for (size_t i = _vec.size() - 4; i < _vec.size(); ++i)
        std::cout << _vec[i] << " ";
    std::cout << "\nTime to process a range of " << _vec.size() << " elements with std::vector : "
              << std::chrono::duration<double, std::micro>(endVec - startVec).count() << " us\n";

    std::cout << "Time to process a range of " << _deq.size() << " elements with std::deque  : "
              << std::chrono::duration<double, std::micro>(endDeq - startDeq).count() << " us\n";
}

void PmergeMe::fordJohnsonSort(std::vector<int>& container)
{
    mergeInsertionSort(container);
}

void PmergeMe::fordJohnsonSort(std::deque<int>& container)
{
    mergeInsertionSort(container);
}

template<typename T>
void PmergeMe::mergeInsertionSort(T& container)
{
    if (container.size() <= 1)
        return;

    T mainChain;
    T pending;

    typename T::iterator it = container.begin();
    while (std::distance(it, container.end()) >= 2) {
        int first = *it++;
        int second = *it++;

        if (first > second) {
            mainChain.push_back(first);
            pending.push_back(second);
        } else {
            mainChain.push_back(second);
            pending.push_back(first);
        }
    }

    if (it != container.end()) {
        pending.push_back(*it);
    }
    mergeInsertionSort(mainChain);

    insertRemaining(mainChain, pending);

    container = mainChain;
}

template<typename T>
void PmergeMe::insertRemaining(T& sorted, const T& pending)
{
    std::vector<int> indices = generateJacobstahl(pending.size());
    std::set<size_t> inserted;

    for (size_t i = 0; i < indices.size(); ++i) {
        if (indices[i] < pending.size() && inserted.insert(indices[i]).second) {
            int val = pending[indices[i]];
            typename T::iterator pos = std::lower_bound(sorted.begin(), sorted.end(), val);
            sorted.insert(pos, val);
        }
    }

    for (size_t i = 0; i < pending.size(); ++i) {
        if (inserted.find(i) == inserted.end()) {
            int val = pending[i];
            typename T::iterator pos = std::lower_bound(sorted.begin(), sorted.end(), val);
            sorted.insert(pos, val);
        }
    }
}

std::vector<int> PmergeMe::generateJacobstahl(size_t size) const
{
    std::vector<int> sequence;

    if (size == 0) return sequence;
    sequence.push_back(0);
    if (size == 1) return sequence;
    sequence.push_back(1);

    int j1 = 1;
    int j2 = 0;

    while (true) {
        int j = j1 + 2 * j2;
        if (static_cast<size_t>(j) >= size)
            break;
        sequence.push_back(j);
        j2 = j1;
        j1 = j;
    }

    return sequence;
}