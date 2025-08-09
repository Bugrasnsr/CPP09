#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::~BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : data_map(other.data_map) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other) {
    if (this != &other)
        data_map = other.data_map;
    return *this;
}

void BitcoinExchange::read_data(const std::string& filename) {
    std::ifstream data_file;
    data_file.open(filename.c_str());
    if (!data_file.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }
    std::string line;
    bool first_line = true;
    while (std::getline(data_file, line)) {
        if (first_line) {
            first_line = false;
            continue;
        }
        parse_data(line);
    }
    data_file.close();
}

void BitcoinExchange::read_input(const std::string& filename) {
    std::ifstream input_file;
    input_file.open(filename.c_str());
    if (!input_file.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }
    std::string line;
    bool first_line = true;
    while (std::getline(input_file, line)) {
        if (first_line) {
            first_line = false;
            continue;
        }
        parse_input(line);
    }
    input_file.close();
}

void BitcoinExchange::parse_data(const std::string& data) {
    size_t comma_pos = data.find(',');
    if (comma_pos == std::string::npos)
        return;
    std::string date = data.substr(0, comma_pos);
    std::string value_str = data.substr(comma_pos + 1);
    
    float value;
    std::istringstream ss(value_str);
    if (!(ss >> value))
        return;
    if (!is_valid_date(date))
        return;
    data_map[date] = value;
}

void BitcoinExchange::parse_input(const std::string& input) {
    size_t pipe_pos = input.find(" | ");
    if (pipe_pos == std::string::npos) {
        print_error("bad input => " + input);
        return;
    }
    
    std::string date = input.substr(0, pipe_pos);
    std::string value_str = input.substr(pipe_pos + 3);
    
    size_t end = value_str.find_last_not_of(" \t\r\n");
    if (end != std::string::npos) {
        value_str = value_str.substr(0, end + 1);
    } else {
        value_str.clear();
    }
    
    if (!is_valid_date(date)) {
        print_error("bad input => " + date);
        return;
    }
    
    std::istringstream ss(value_str);
    float value;
    std::string remaining;
    
    if (!(ss >> value) || (ss >> remaining)) {
        print_error("bad input => " + value_str);
        return;
    }
    
    if (value < 0) {
        print_error("not a positive number.");
        return;
    }
    
    if (value > 1000) {
        print_error("too large a number.");
        return;
    }
    
    std::map<std::string, float>::iterator it = data_map.find(date);
    float btc_price = -1;
    
    if (it != data_map.end()) {
        btc_price = it->second;
    } else {
        std::map<std::string, float>::iterator closest = data_map.end();
        for (std::map<std::string, float>::iterator iter = data_map.begin(); iter != data_map.end(); ++iter) {
            if (iter->first <= date) {
                closest = iter;
            } else {
                break;
            }
        }
        
        if (closest != data_map.end()) {
            btc_price = closest->second;
        }
    }
    
    if (btc_price >= 0) {
        std::cout << date << " => " << value << " = " << (value * btc_price) << std::endl;
    } else {
        print_error("bad input => " + date);
    }
}

bool BitcoinExchange::is_valid_date(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    
    for (size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7)
            continue;
        if (date[i] < '0' || date[i] > '9') {
            return false;
        }
    }
    
    std::string year_str = date.substr(0, 4);
    std::string month_str = date.substr(5, 2);
    std::string day_str = date.substr(8, 2);
    
    std::istringstream year_ss(year_str);
    std::istringstream month_ss(month_str);
    std::istringstream day_ss(day_str);
    
    int year, month, day;
    if (!(year_ss >> year) || !(month_ss >> month) || !(day_ss >> day)) {
        return false;
    }
    
    if (year < 1000 || year > 9999)
        return false;
    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > 31)
        return false;
    
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
        days_in_month[1] = 29;
    }
    
    if (day > days_in_month[month - 1])
        return false;
    return true;
}

void BitcoinExchange::print_error(const std::string& error_message) {
    std::cerr << "Error: " << error_message << std::endl;
}
