#include "PmergeMe.hpp"

bool isValidPositiveInteger(const std::string& str) {
    if (str.empty())
        return false;
    for (size_t i = 0; i < str.length(); ++i) {
        if (str[i] < '0' || str[i] > '9') {
            return false;
        }
    }
    if (str == "0")
        return false;
    return true;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Error: No arguments provided" << std::endl;
        std::cerr << "Usage: " << argv[0] << " [positive integers...]" << std::endl;
        return 1;
    }
    
    std::vector<int> numbers;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (!isValidPositiveInteger(arg)) {
            std::cerr << "Error" << std::endl;
            return 1;
        }
        
        std::istringstream iss(arg);
        int num;
        if (!(iss >> num) || num <= 0) {
            std::cerr << "Error" << std::endl;
            return 1;
        }
        
        numbers.push_back(num);
    }
    
    if (numbers.empty()) {
        std::cerr << "Error: No valid numbers provided" << std::endl;
        return 1;
    }
    PmergeMe sorter;
    sorter.sortWithVector(numbers);
    sorter.sortWithDeque(numbers);
    sorter.displayResults(numbers);
    return 0;
}
