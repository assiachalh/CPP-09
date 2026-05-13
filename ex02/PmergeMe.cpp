#include "PmergeMe.hpp"
#include <limits.h>
#include <stdexcept>

PmergeMe::PmergeMe() {}
PmergeMe::PmergeMe(const PmergeMe &other) : vec(other.vec), deq(other.deq)
{
}
PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        vec = other.vec;
        deq = other.deq;
    }
    return *this;
}
PmergeMe::~PmergeMe()
{
}
void PmergeMe::parseInput(const std::string &str)
{
    if (str.empty() || str == "+")
        throw std::runtime_error("Error");

    for (size_t i = 0; i < str.length(); i++)
    {
        if (i == 0 && str[i] == '+')
            continue;
        if (!std::isdigit(static_cast<unsigned char>(str[i])))
            throw std::runtime_error("Error: not digit");
    }
    long number = std::atol(str.c_str());
    if (number > INT_MAX || number < 0)
        throw std::runtime_error("Error: negative number or overflow");
    for (size_t j = 0; j < vec.size(); j++)
    {
        if (vec[j] == number)
            throw std::runtime_error("Error: duplicate");
    }
    vec.push_back(number);
    deq.push_back(number);
}

void PmergeMe::printVec()
{
    std::vector<int>::iterator it;
    for (it = vec.begin(); it != vec.end(); it++)
        std::cout << *it << " ";
    std::cout << std::endl;
}

void PmergeMe::makePairs()
{
    std::vector<std::pair<int, int> > pairs;

    for (size_t i = 0; i + 1 < vec.size(); i += 2)
    {
        std::pair<int, int> pair;

        pair.first = vec[i];
        pair.second = vec[i + 1];
        if (pair.first > pair.second)
        {
            int swaped = pair.first;
            pair.first = pair.second;
            pair.second = swaped;
        }
        pairs.push_back(pair);
        std::cout << "(" << pair.first << "," << pair.second << ") ";
    }
    std::cout << std::endl;
    if (vec.size() % 2 != 0)
    {
        int straggler = vec.back();
        std::cout << straggler << std::endl;
    }
    // extrat a's and b's
    std::vector<int> a;
    std::vector<int> b;
    for (size_t i = 0; i < pairs.size(); i++)
    {
        b.push_back(pairs[i].first);
        a.push_back(pairs[i].second);
    }
    std::cout << "losers b : ";
    for (size_t i = 0; i < b.size(); i++)
        std::cout << b[i] << " ";
    std::cout << std::endl;
    std::cout << "winners a : ";
    for (size_t i = 0; i < a.size(); i++)
        std::cout << a[i] << " ";
    std::cout << std::endl;
    // std::vector<int> sorted_a = fordJohnson(a);
    std::cout << "non_par : ";
    if (vec.size() % 2 != 0)
    {
        int non_par = vec.back();
        std::cout << non_par;
    }
    std::cout << std::endl;
}
// recursive sorting deyal a's
// recursion down
std::vector<int> PmergeMe::fordJohnson(std::vector<int> arr)
{
    // step 1: pairs (b , a) -> b < a
    std::vector<std::pair<int, int> > pairs;
    std::vector<int> winners;
    std::vector<int> losers;

    if (arr.size() <= 1)
        return arr;
    // make pair
    for (size_t i = 0; i + 1 < arr.size(); i += 2)
    {
        std::pair<int, int> pair;
        pair.first = arr[i];
        pair.second = arr[i + 1];
        if (pair.first > pair.second)
            std::swap(pair.first, pair.second);
        pairs.push_back(pair);
    }
    // handle odd
    int straggler = -1;
    bool has_straggler = false;
    if (arr.size() % 2 != 0)
    {
        straggler = arr.back();
        has_straggler = true;
    }
    // Step 2: Extract winners (a-s)
    for (size_t i = 0; i < pairs.size(); i++)
    {
        winners.push_back(pairs[i].second);
        losers.push_back(pairs[i].first);
    }
    // sorted winners
    std::vector<int> stored_winners = fordJohnson(winners);
    // main chain b1 + winners
    std::vector<int> mainChain;
    mainChain.push_back(pairs[0].first);
    for (size_t i = 0; i < stored_winners.size(); i++)
        mainChain.push_back(stored_winners[i]);
    // pend b2 + b's
    std::vector<int> pend;
    for (size_t i = 1; i < losers.size(); i++)
        pend.push_back(losers[i]);
    //add even number
    if (has_straggler)
        pend.push_back(straggler);
    //insert pend
    for (size_t i = 0; i < pend.size(); i++)
        binaryInsert(mainChain, pend[i]);
    // insert straggler
    if (has_straggler)
        binaryInsert(mainChain, straggler);
    return mainChain;
}
//binary insertion of pend into mainChain using binary serach
void PmergeMe::binaryInsert(std::vector<int> &mainChain, int value)
{
    size_t left = 0;
    size_t right = mainChain.size();

    for (size_t  i = 0; mainChain.size(); i++)
    {
        size_t mid = left + (right - left) / 2;
        if (left > right)
            left = mid + 1;
        else
            right = mid;
        mainChain.insert(mainChain.begin() + left , value); 
    }
}