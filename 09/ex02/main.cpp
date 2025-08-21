#include "PmergeMe.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: ./PmergeMe <positive integers>" << std::endl;
        return 1;
    }

    try {
        std::vector<int> input;
        for (int i = 1; i < argc; ++i) {
            int val = std::stoi(argv[i]);
            if (val < 0)
                throw std::invalid_argument("Negative number");
            input.push_back(val);
        }

        PmergeMe sorter(input);
        sorter.sort();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}