#ifndef PMERGEME_HPP
#define PMERGEME_HPP


#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <string>
#include <utility>
#include <cctype>
#include <cstdlib>
#include <climits>

typedef struct pair
{
    int a;
    int b;
}t_pair;

class PmergeMe
{
    private:
    std::vector<int> vec;
    std::deque<int> deq;
    std::vector<int> fordJohnson(std::vector<int> arr);

    public:
    PmergeMe();
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);
    ~PmergeMe();
    void sortVec(std::vector<int> &vec);
    void printVec();
    void sortDeq(std::deque<int> &deq);
    void makePairs();
    void parseInput(const std::string &str);
    void binaryInsert(std::vector<int> &mainChain, int value);
};



#endif