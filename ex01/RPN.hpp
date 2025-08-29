#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <cstdlib>
#include <iomanip>

class RPN {
private:
    std::stack<double> _numbers;

    bool isOperator(const std::string& token) const;
    bool isValidNumber(const std::string& token) const;
    double performOperation(double a, double b, char op) const;
    void processToken(const std::string& token);

public:
    RPN();
    ~RPN();
    RPN(const RPN& other);
    RPN& operator=(const RPN& other);
    
    double calculate(const std::string& expression);
    void reset();
};

#endif
