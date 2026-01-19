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
    Diem* p = &a;

    cout << "Toa do diem: (" << p->x << ", " << p->y << ")" << endl;
    inDiem(*p);


    return 0;
}
