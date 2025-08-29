#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <cstdlib>
#include <cctype>

class BitcoinExchange {
private:
    std::map<std::string, double> _database;

    bool isValidDate(const std::string& date);
    bool isValidValue(double value);
    std::string trim(const std::string& str);
    double findClosestRate(const std::string& date);

public:
    BitcoinExchange();
    ~BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);

    bool loadDatabase(const std::string& filename);
    void processFile(const std::string& filename);
};

#endif
