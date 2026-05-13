#include "BitcoinExchange.hpp"

void BitcoinExchange::loadDatabase()
{
    std::string line;
    std::string date;
    std::string valueStr;

    std::ifstream file("data.csv");
    if (!file.is_open())
    {
        std::cerr << "Error: not open file \"data.csv\"" << std::endl;
        return;
    }
    std::getline(file, line);
    while (std::getline(file, line))
    {
        std::istringstream ss(line);
        if (std::getline(ss, date, ',') && std::getline(ss, valueStr))
        {
            char *end;
            double value = std::strtod(valueStr.c_str(), &end);
            if (end == valueStr.c_str() || *end != '\0')
            {
                std::cerr << "Error: invalid value in file \"data.csv\"" << std::endl;
                continue;
            }
            database[date] = value;
        }
    }
    file.close();
}

BitcoinExchange::BitcoinExchange()
{
    loadDatabase();
}

BitcoinExchange::~BitcoinExchange()
{
}
BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
    database = other.database;
}
BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
        database = other.database;
    return *this;
}

static std::string trim(const std::string &str)
{
    size_t start = str.find_first_not_of(" \t\n\r");
    size_t end = str.find_last_not_of(" \t\n\r");

    if (start == std::string::npos)
        return "";
    return str.substr(start, end - start + 1);
}
static bool isLeapYear(int year)
{
    if (year % 400 == 0)
        return true;
    if (year % 100 == 0)
        return false;
    if (year % 4 == 0)
        return true;
    return false;
}

static int getDaysInMonth(int month, int year)
{
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year))
        return 29;
    return daysInMonth[month - 1];
}

void BitcoinExchange::processInput(const std::string &filename)
{
    std::string line;
    std::string date;
    std::string valueStr;

    std::ifstream file(filename.c_str());
    if (!file.is_open())
    {
        std::cerr << "Error: not open file \"input.txt\"" << std::endl;
        return;
    }
    std::getline(file, line);
    while (std::getline(file, line))
    {
        std::istringstream ss(line);
        if (std::getline(ss, date, '|') && std::getline(ss, valueStr))
        {
            date = trim(date);
            valueStr = trim(valueStr);
            if (!checkDateFormat(date))
            {
                std::cerr << "Error: bad input => " << date << std::endl;
                continue;
            }
            if (!checkValueFormat(valueStr))
                continue;
            double value = std::strtod(valueStr.c_str(), NULL);
            double bitcoinValue = getBitcoinValue(date);
            if (bitcoinValue >= 0)
                std::cout << date << " => " << value << " = " << value * bitcoinValue << std::endl;
            else
                std::cerr << "Error: date is before database start" << std::endl;
        }
        else
            std::cerr << "Error: bad input => " << line << std::endl;
    }
    file.close();
}

bool BitcoinExchange::checkDateFormat(const std::string &date) const
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    std::string yearStr = date.substr(0, 4);
    std::string monthStr = date.substr(5, 2);
    std::string dayStr = date.substr(8, 2);

    for (size_t i = 0; i < 4; i++)
        if (!std::isdigit(yearStr[i]))
            return false;
    for (size_t i = 0; i < 2; i++)
        if (!std::isdigit(monthStr[i]))
            return false;
    for (size_t i = 0; i < 2; i++)
        if (!std::isdigit(dayStr[i]))
            return false;
    int year = std::atoi(yearStr.c_str());
    int month = std::atoi(monthStr.c_str());
    int day = std::atoi(dayStr.c_str());

    if (year < 2009 || year > 2022)
        return false;
    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > getDaysInMonth(month, year))
        return false;
    return true;
}

bool BitcoinExchange::checkValueFormat(const std::string &value) const
{
    if (value.empty())
    {
        std::cerr << "Error: bad input" << std::endl;
        return false;
    }
    char *end;
    double va = std::strtod(value.c_str(), &end);

    if (end == value.c_str() || *end != '\0')
    {
        std::cerr << "Error: bad input" << std::endl;
        return false;
    }
    if (va < 0)
    {
        std::cerr << "Error: not a positive number" << std::endl;
        return false;
    }
    if (va > 1000)
    {
        std::cerr << "Error: too large a number" << std::endl;
        return false;
    }
    return true;
}

double BitcoinExchange::getBitcoinValue(const std::string &date) const
{
    if (database.empty())
        return -1;
    // lower_bound return key >= data 
    std::map<std::string, double>::const_iterator it = database.lower_bound(date);
    if (it == database.end())
    {
        --it;
        return it->second;
    }
    if (it->first == date)
        return it->second;
    if (it == database.begin())
        return -1;
    --it;
    return it->second;
}