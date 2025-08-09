#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <vector>
#include <deque>
#include <string>
#include <sstream>
#include <ctime>
#include <algorithm>

class PmergeMe {
public:
    PmergeMe();
    ~PmergeMe();
    PmergeMe(const PmergeMe &other);
    PmergeMe &operator=(const PmergeMe &other);

    void sortWithVector(const std::vector<int>& input);
    void sortWithDeque(const std::vector<int>& input);
    void displayResults(const std::vector<int>& input);

private:
    std::vector<int> sortedVector;
    std::deque<int> sortedDeque;
    double vectorTime;
    double dequeTime;

    void fordJohnsonSortVector(std::vector<int>& arr);
    void mergeInsertVector(std::vector<int>& arr, int n);
    void insertionSortVector(std::vector<int>& arr, int n);

    void fordJohnsonSortDeque(std::deque<int>& arr);
    void mergeInsertDeque(std::deque<int>& arr, int n);
    void insertionSortDeque(std::deque<int>& arr, int n);

    void printError(const std::string& message);
    double getCurrentTime();
};

#endif
