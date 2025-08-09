#include "BitcoinExchange.hpp"
#include <fstream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    BitcoinExchange exchange;
    
    std::ifstream test_data("data.csv");
    if (!test_data.is_open()) {
        std::cerr << "Error: could not open data.csv file." << std::endl;
        return 1;
    }
    test_data.close();
    
    exchange.read_data("data.csv");
    exchange.read_input(argv[1]);

    return 0;
}
