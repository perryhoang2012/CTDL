#include <iostream>
using namespace std;

struct Diem {
    float x;
    float y;
};

void inDiem(Diem d) {
    cout << "Toa do diem: (" << d.x << ", " << d.y << ")" << endl;
}
void inDiem2(Diem* d) {
    cout << "Toa do diem: (" << d->x << ", " << d->y << ")" << endl;
}

int main() {


    Diem a = {10, 20};
    Diem* p = new Diem;
    p->x = 10;
    p->y = 20;

    inDiem2(p);

    new int(8);

    return 0;
}
