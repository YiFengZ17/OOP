#include <iostream>
#include <limits>

int main() {
    const int SIZE = 30;
    char buffer[SIZE];
    int number;

    std::cout << "---------1----------"<< std::endl;
    // Using get to read a line without consuming the delimiter
    std::cout << "Enter a line of text:\n";
    std::cin.get(buffer, SIZE);
    std::cout << "Read " << std::cin.gcount()<< " characters" << std::endl;
    std::cout << "You entered: " << buffer << std::endl;

    std::cout << "---------2----------"<< std::endl;
    // Using getline to read the next line and consume the delimiter
    std::cout << "Enter another line of text:\n";
    //std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore the rest of the first line
    std::cin.getline(buffer, SIZE);
    std::cout << "Read " << std::cin.gcount()<< " characters" << std::endl;
    std::cout << "You entered: " << buffer << std::endl;

    std::cout << "---------3----------"<< std::endl;
    // Using get to read a line without consuming the delimiter
    std::cout << "Enter a line of text:\n";
    std::cin.get(buffer, SIZE);
    std::cout << "Read " << std::cin.gcount()<< " characters" << std::endl;
    std::cout << "You entered: " << buffer << std::endl;
    
    return 0;
}
