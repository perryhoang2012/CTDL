#include <iostream>
using namespace std;

int main() {
   int x = 10;

   cout << "x = " << x << endl;
   cout << "Dia chi cua x = " << &x << endl;
   cout << "Gia tri cua x = " << *&x << endl;
   return 0;
}
