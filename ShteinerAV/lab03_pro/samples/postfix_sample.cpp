#include <iostream>
#include "stack.h"
#include "postfix_form.h"
#include <locale>

int main() {
    while (true){
        try {
            std::cout << "Enter the expression: ";
            std::string input;
            std::getline(std::cin, input);

            TPostfixExpression expr(input);

            std::vector<Token*> my_operands;
            expr.SetOperandValue(my_operands);
            double result = expr.Calculate(my_operands);

            std::cout << "\nPostfix form: " << expr.GetPostfix() << "\n";
            std::cout << "Resault: " << result << "\n";

        }
        catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}