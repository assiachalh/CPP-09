#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <limits>
#include <cmath>
#include <cstdlib>

class BitcoinExchange
{
private:
    std::map<std::string, double> database;

public:
    BitcoinExchange();
    ~BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);

    void loadDatabase();
    void processInput(const std::string& filename);
    bool checkDateFormat(const std::string& date) const;
    bool checkValueFormat(const std::string& value) const;
    double getBitcoinValue(const std::string& date) const;
};

#endif