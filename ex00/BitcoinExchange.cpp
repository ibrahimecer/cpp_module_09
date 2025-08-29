#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::~BitcoinExchange() {}

std::string BitcoinExchange::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}


BitcoinExchange::BitcoinExchange(const BitcoinExchange& other): _database(other._database) {}


BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
    if (this != &other) {
        _database = other._database;
    }
    return *this;
}

bool BitcoinExchange::isValidDate(const std::string& date) {
    if (date.length() != 10) return false;
    if (date[4] != '-' || date[7] != '-') return false;

    std::string yearStr = date.substr(0, 4);
    std::string monthStr = date.substr(5, 2);
    std::string dayStr = date.substr(8, 2);


    for (size_t i = 0; i < yearStr.length(); i++) {
        if (!std::isdigit(yearStr[i])) return false;
    }
    for (size_t i = 0; i < monthStr.length(); i++) {
        if (!std::isdigit(monthStr[i])) return false;
    }
    for (size_t i = 0; i < dayStr.length(); i++) {
        if (!std::isdigit(dayStr[i])) return false;
    }

    int year = std::atoi(yearStr.c_str());
    int month = std::atoi(monthStr.c_str());
    int day = std::atoi(dayStr.c_str());

    if (year < 2009 || year > 2024) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;


    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30)
        return false;
    if (month == 2 && day > 29) return false;

    return true;
}

bool BitcoinExchange::isValidValue(double value) {
    return (value >= 0 && value <= 1000);
}

bool BitcoinExchange::loadDatabase(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open database file." << std::endl;
        return false;
    }

    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        size_t commaPos = line.find(',');
        if (commaPos == std::string::npos) continue;

        std::string date = trim(line.substr(0, commaPos));
        std::string valueStr = trim(line.substr(commaPos + 1));

        double value = std::atof(valueStr.c_str());
        _database[date] = value;
    }

    file.close();
    return true;
}

double BitcoinExchange::findClosestRate(const std::string& date) {

    std::map<std::string, double>::iterator it = _database.find(date);
    if (it != _database.end()) {
        return it->second;
    }


    std::map<std::string, double>::iterator lower = _database.lower_bound(date);
    if (lower != _database.begin()) {
        --lower;
        return lower->second;
    }

    return 0.0;
}

void BitcoinExchange::processFile(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;

    if (std::getline(file, line)) {
        if (line.find("date") != std::string::npos && line.find("value") != std::string::npos) {

        } else {
            file.seekg(0);
        }
    }

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        size_t pipePos = line.find(" | ");
        if (pipePos == std::string::npos) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        std::string date = trim(line.substr(0, pipePos));
        std::string valueStr = trim(line.substr(pipePos + 3));


        if (!isValidDate(date)) {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }


        char* endptr;
        double value = std::strtod(valueStr.c_str(), &endptr);

        if (*endptr != '\0') {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        if (value < 0) {
            std::cerr << "Error: not a positive number." << std::endl;
            continue;
        }

        if (value > 1000) {
            std::cerr << "Error: too large a number." << std::endl;
            continue;
        }


        double rate = findClosestRate(date);
        if (rate >= 0) {
            double result = value * rate;
            std::cout << date << " => " << value << " = " << result << std::endl;
        } else {
            std::cerr << "Error: no exchange rate found for date " << date << std::endl;
        }
    }

    file.close();
}
