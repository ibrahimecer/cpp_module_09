#include "RPN.hpp"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Error" << std::endl;
        return 1;
    }

    try {
        RPN calculator;
        double result = calculator.calculate(argv[1]);


        if (result == static_cast<int>(result)) {

            std::cout << static_cast<int>(result) << std::endl;
        } else {
        
            std::cout << std::fixed << std::setprecision(2) << result << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
