#include "RPN.hpp"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Error" << std::endl;
        return 1;
    }
    else if (std::string(argv[1]).empty())
    {
        std::cerr << "Error" << std::endl;
        return 1;
    }
    else
    {
        RPN rpn;
        try
        {
            int result = rpn.evaluate(argv[1]);
            std::cout << result << std::endl;
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error"<< std::endl;
            return 1;
        }
    }
    return 0;
}