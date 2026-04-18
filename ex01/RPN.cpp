#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN &other) : st(other.st) {}

RPN &RPN::operator=(const RPN &other)
{
    if (this != &other)
    {
        st = other.st;
    }
    return *this;
}

int RPN::evaluate(const std::string &expression)
{
    for (size_t i = 0; i < expression.length(); ++i)
    {
        char token = expression[i];
        if (std::isspace(static_cast<unsigned char>(token)))
            continue;
        if (std::isdigit(static_cast<unsigned char>(token)))
        {
            st.push(token - '0');
        }
        else if (token == '+' || token == '-' || token == '*' || token == '/')
        {
            if (st.size() < 2)
                throw std::runtime_error("Error");

            int b = st.top();
            st.pop();
            int a = st.top();
            st.pop();
            int result;
            switch (token)
            {
            case '+':
                result = a + b;
                break;
            case '-':
                result = a - b;
                break;
            case '*':
                result = a * b;
                break;
            case '/':
                if (b == 0)
                    throw std::runtime_error("Error");
                result = a / b;
                break;
            }
            st.push(result);
        }
        else
        {
            throw std::runtime_error("Error");
        }
    }
    if (st.size() != 1)
        throw std::runtime_error("Error");
    int final_result = st.top();
    st.pop();
    return final_result;
}
RPN::~RPN() {}
