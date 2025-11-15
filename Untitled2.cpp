#include "Basic_long_rid.h"
#include <iostream>
using namespace std;

int main() {
    Basic_long_rid a;  
    Basic_long_rid b;  
    
    cout << "¬ведите первое число: ";
    cin >> a;
    
    cout << "¬ведите второе число: ";
    cin >> b;
    
    Basic_long_rid c = a + b;
    cout << "—умма: " << c << endl;
    
    return 0;
}
