#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <map>

class BitcoinExchange {
public:
    BitcoinExchange();
    ~BitcoinExchange();
    BitcoinExchange(const BitcoinExchange &other);
    BitcoinExchange &operator=(const BitcoinExchange &other);

    void read_data(const std::string& filename);
    void read_input(const std::string& filename);
    void parse_data(const std::string& data);
    void parse_input(const std::string& input);
    bool is_valid_date(const std::string& date);
    void print_error(const std::string& error_message);

private:
    std::map<std::string, float> data_map;
};

#endif