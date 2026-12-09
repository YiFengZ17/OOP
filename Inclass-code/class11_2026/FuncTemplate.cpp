#include <iostream>
using namespace std;

//Using Macro is OK but not a good idea since it is a direct replacement.
//#define SWAP(a, b) { auto _temp = a; a = b; b = _temp; }

template < class T>
void Swap( T& x, T& y ){
    T temp = x;
    x = y;
    y = temp;
	cout << "Swap(T, T)" << endl;
}


void Swap( float x, float y ){
    float temp = x;
    x = y;
    y = temp;
	cout << "Swap(float, float)" << endl;
}


int main()
{
	int i = 3; int j = 4;
	Swap(i, j);  //instantiate int swap
	

	double k = 4.5; double m = 3.7;
	Swap(k, m);  // instantiate double swap

	cout << "--------------" << endl;
	Swap(i, k);  // Wrong if only Swap( T& x, T& y ) exist

	float f1 = 0.5f; float f2 = 1.0f;
	Swap(f1, f2);

	std::string s("Hello");
	std::string t("World");
	Swap(s, t);  // instantiate std::string swap
	cout << s << t << endl;
	
	return 0;
}


