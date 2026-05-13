#include "PmergeMe.hpp"

int main(int ac, char **av)
{
    if (ac < 2)
        std::cerr << "Error" << std::endl;
    PmergeMe pm;
    try
    {
        for (int i = 1; i < ac; i++)
        {
            pm.parseInput(av[i]);
        }
        pm.printVec();
        pm.makePairs();
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}