#include <sstream>
#include <iostream>
#include <string>

int main() {
    std::ostringstream oss; // Creates an output string stream
    oss << "Hello, World!"; // Writing to the stream

    std::string str = oss.str(); // Fetches the string from the output stream

    std::istringstream iss(str); // Creates an input string stream using the string
    std::string word;
    while (iss >> word) { // Reads word by word from the input stream
        std::cout << word << std::endl; // Printing each word
    }
    
    std::cout.put('a');

    return 0;
}
