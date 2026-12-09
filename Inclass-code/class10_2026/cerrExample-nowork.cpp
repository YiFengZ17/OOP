#include <iostream>
#include <thread> // for std::this_thread::sleep_for
#include <chrono> // for std::chrono::seconds
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cout << "This is a cout message (standard output).";
    //cerr << "This is a cerr message (standard error).";
    cout.flush(); 
    this_thread::sleep_for(chrono::seconds(2)); 
    cout << "Another cout message (standard output)." << endl; 
    cerr << "Another cerr message (standard error)." << endl; 

    return 0;
}
