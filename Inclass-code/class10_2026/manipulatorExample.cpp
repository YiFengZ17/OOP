#include <iostream>
#include <iomanip>
using namespace std;

ostream& tab(ostream& out) { 
    return out << '\t'; 
} 

int main() {
    cout << setprecision(2) << 1230.243 << endl;
    cout << setw(20) << "OK!";

    cout << endl << "Hello" << tab << "World!" << endl;
    return 0;
}
