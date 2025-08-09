#include "PmergeMe.hpp"

PmergeMe::PmergeMe() : vectorTime(0), dequeTime(0) {}

PmergeMe::~PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) 
    : sortedVector(other.sortedVector), sortedDeque(other.sortedDeque),
      vectorTime(other.vectorTime), dequeTime(other.dequeTime) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other) {
    if (this != &other) {
        sortedVector = other.sortedVector;
        sortedDeque = other.sortedDeque;
        vectorTime = other.vectorTime;
        dequeTime = other.dequeTime;
    }
    return *this;
}

void PmergeMe::sortWithVector(const std::vector<int>& input) {
    sortedVector = input;
    double startTime = getCurrentTime();
    fordJohnsonSortVector(sortedVector);
    double endTime = getCurrentTime();
    vectorTime = endTime - startTime;
}

void PmergeMe::sortWithDeque(const std::vector<int>& input) {
    sortedDeque.assign(input.begin(), input.end());
    double startTime = getCurrentTime();
    fordJohnsonSortDeque(sortedDeque);
    double endTime = getCurrentTime();
    dequeTime = endTime - startTime;
}

void PmergeMe::fordJohnsonSortVector(std::vector<int>& arr) {
    int n = arr.size();
    if (n <= 1)
        return;
    if (n <= 20) {
        insertionSortVector(arr, n);
        return;
    }
    mergeInsertVector(arr, n);
}

void PmergeMe::mergeInsertVector(std::vector<int>& arr, int n) {
    if (n <= 20) {
        insertionSortVector(arr, n);
        return;
    }
    
    std::vector<std::pair<int, int> > pairs;
    int i;
    for (i = 0; i < n - 1; i += 2) {
        if (arr[i] > arr[i + 1]) {
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
        } else {
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
        }
    }
    
    int oddElement = -1;
    bool hasOdd = false;
    if (i == n - 1) {
        oddElement = arr[i];
        hasOdd = true;
    }
    
    std::sort(pairs.begin(), pairs.end(), 
              std::greater<std::pair<int, int> >());
    
    std::vector<int> result;
    
    for (size_t j = 0; j < pairs.size(); ++j) {
        result.push_back(pairs[j].second);
    }
    for (size_t j = 0; j < pairs.size(); ++j) {
        std::vector<int>::iterator pos = std::lower_bound(result.begin(), result.end(), pairs[j].first);
        result.insert(pos, pairs[j].first);
    }
    if (hasOdd) {
        std::vector<int>::iterator pos = std::lower_bound(result.begin(), result.end(), oddElement);
        result.insert(pos, oddElement);
    }
    arr = result;
}

void PmergeMe::insertionSortVector(std::vector<int>& arr, int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void PmergeMe::fordJohnsonSortDeque(std::deque<int>& arr) {
    int n = arr.size();
    if (n <= 1)
        return;
    if (n <= 20) {
        insertionSortDeque(arr, n);
        return;
    }
    
    mergeInsertDeque(arr, n);
}

void PmergeMe::mergeInsertDeque(std::deque<int>& arr, int n) {
    if (n <= 20) {
        insertionSortDeque(arr, n);
        return;
    }
    
    std::deque<std::pair<int, int> > pairs;
    int i;
    for (i = 0; i < n - 1; i += 2) {
        if (arr[i] > arr[i + 1]) {
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
        } else {
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
        }
    }
    
    int oddElement = -1;
    bool hasOdd = false;
    if (i == n - 1) {
        oddElement = arr[i];
        hasOdd = true;
    }
    
    std::sort(pairs.begin(), pairs.end(), 
              std::greater<std::pair<int, int> >());
    
    std::deque<int> result;
    
    for (size_t j = 0; j < pairs.size(); ++j) {
        result.push_back(pairs[j].second);
    }
    for (size_t j = 0; j < pairs.size(); ++j) {
        std::deque<int>::iterator pos = std::lower_bound(result.begin(), result.end(), pairs[j].first);
        result.insert(pos, pairs[j].first);
    }
    if (hasOdd) {
        std::deque<int>::iterator pos = std::lower_bound(result.begin(), result.end(), oddElement);
        result.insert(pos, oddElement);
    }
    arr = result;
}

void PmergeMe::insertionSortDeque(std::deque<int>& arr, int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void PmergeMe::displayResults(const std::vector<int>& input) {
    std::cout << "Before: ";
    for (size_t i = 0; i < input.size() && i < 5; ++i) {
        std::cout << input[i] << " ";
    }
    if (input.size() > 5) {
        std::cout << "[...]";
    }
    std::cout << std::endl;
    
    std::cout << "After: ";
    for (size_t i = 0; i < sortedVector.size() && i < 5; ++i) {
        std::cout << sortedVector[i] << " ";
    }
    if (sortedVector.size() > 5) {
        std::cout << "[...]";
    }
    std::cout << std::endl;
    
    std::cout << "Time to process a range of " << input.size() 
              << " elements with std::vector : " << vectorTime << " us" << std::endl;
    std::cout << "Time to process a range of " << input.size() 
              << " elements with std::deque : " << dequeTime << " us" << std::endl;
}

double PmergeMe::getCurrentTime() {
    return static_cast<double>(clock()) / CLOCKS_PER_SEC * 1000000; // microseconds
}

void PmergeMe::printError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
}
