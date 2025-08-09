#include "RPN.hpp"

RPN::RPN() {}

RPN::~RPN() {}

RPN::RPN(const RPN &other) : numbers(other.numbers) {}

RPN &RPN::operator=(const RPN &other) {
    if (this != &other)
        numbers = other.numbers;
    return *this;
}

int RPN::calculate(const std::string& expression) {
    std::istringstream iss(expression);
    std::string token;
    
    while (!numbers.empty())
        numbers.pop();
    while (iss >> token) {
        if (isNumber(token)) {
            int num = token[0] - '0';
            numbers.push(num);
        }
        else if (isOperator(token)) {
            if (numbers.size() < 2) {
                printError("Not enough operands for operation");
                return -1;
            }
            
            int b = numbers.top(); numbers.pop();
            int a = numbers.top(); numbers.pop();
            
            int result = performOperation(a, b, token);
            numbers.push(result);
        }
        else {
            printError("Invalid token: " + token);
            return -1;
        }
    }
    if (numbers.size() != 1) {
        printError("Invalid expression");
        return -1;
    }
    return numbers.top();
}

bool RPN::isOperator(const std::string& token) {
    return (token == "+" || token == "-" || token == "*" || token == "/");
}

bool RPN::isNumber(const std::string& token) {
    if (token.length() != 1)
        return false;
    return (token[0] >= '0' && token[0] <= '9');
}

int RPN::performOperation(int a, int b, const std::string& op) {
    if (op == "+")
        return a + b;
    else if (op == "-")
        return a - b;
    else if (op == "*")
        return a * b;
    else if (op == "/") {
        if (b == 0) {
            printError("Division by zero");
            return 0;
        }
        return a / b;
    }
    return 0;
}

void RPN::printError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
}
