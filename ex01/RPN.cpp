#include "RPN.hpp"

RPN::RPN() {}

RPN::~RPN() {}

RPN::RPN(const RPN& other): _numbers(other._numbers) {}

RPN& RPN::operator=(const RPN& other) {
    if (this != &other)
    {
        _numbers = other._numbers;
    }
    return *this;
}

bool RPN::isOperator(const std::string& token) const {
    return (token == "+" || token == "-" || token == "*" || token == "/");
}

bool RPN::isValidNumber(const std::string& token) const {
    if (token.length() != 1) return false;
    return (token[0] >= '0' && token[0] <= '9');
}

double RPN::performOperation(double a, double b, char op) const {
    switch (op) {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            if (b == 0.0) {
                throw std::runtime_error("Error: Division by zero");
            }
            return a / b;
        default:
            throw std::runtime_error("Error: Invalid operator");
    }
}

void RPN::processToken(const std::string& token) {
    if (isValidNumber(token)) {
        double number = static_cast<double>(token[0] - '0');
        _numbers.push(number);
    }
    else if (isOperator(token)) {
        if (_numbers.size() < 2) {
            throw std::runtime_error("Error: Insufficient operands");
        }

        double b = _numbers.top();
        _numbers.pop();
        double a = _numbers.top();
        _numbers.pop();

        double result = performOperation(a, b, token[0]);
        _numbers.push(result);
    }
    else {
        throw std::runtime_error("Error: Invalid token '" + token + "'");
    }
}

double RPN::calculate(const std::string& expression) {
    if (expression.empty()) {
        throw std::runtime_error("Error: Empty expression");
    }

    std::istringstream iss(expression);
    std::string token;

    while (iss >> token) {
        processToken(token);
    }

    if (_numbers.size() != 1) {
        throw std::runtime_error("Error: Invalid expression");
    }

    return _numbers.top();
}

void RPN::reset() {
    while (!_numbers.empty()) {
        _numbers.pop();
    }
}
