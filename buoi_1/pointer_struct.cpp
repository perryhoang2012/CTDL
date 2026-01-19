#include <iostream>
using namespace std;

struct Diem {
    float x;
    float y;
};

void inDiem(Diem d) {
    cout << "Toa do diem: (" << d.x << ", " << d.y << ")" << endl;
}

int main() {


    Diem a = {10, 20};
    Diem b;
    b.x = 30;
    b.y = 40;

    inDiem(a);
    inDiem(b);

    return 0;
}
