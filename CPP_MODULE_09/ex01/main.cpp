#include "RPN.hpp"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Error: Invalid number of arguments" << std::endl;
        std::cerr << "Usage: " << argv[0] << " \"expression\"" << std::endl;
        return 1;
    }
    
    std::string expression = argv[1];
    
    if (expression.find('(') != std::string::npos || 
        expression.find(')') != std::string::npos) {
        std::cerr << "Error" << std::endl;
        return 1;
    }
    
    RPN calculator;
    int result = calculator.calculate(expression);
    
    if (result == -1)
        return 1;
    std::cout << result << std::endl;
    return 0;
}
