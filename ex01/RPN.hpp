#ifndef RPN_HPP
#define RPN_HPP


#include <iostream>
#include <stack>
#include <string>
#include <stdexcept>


class RPN
{
private:
    std::stack<int> st;
public:
    RPN();
    RPN(const RPN& other);
    RPN& operator=(const RPN& other);
    ~RPN();
    int evaluate(const std::string& expression);
};

#endif