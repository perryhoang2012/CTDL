#include <iostream>
using namespace std;

struct Ps {
    int tu;
    int mau;
};

void inPS(Ps* ps) {
    if (ps != nullptr) {
        cout << ps->tu << "/" << ps->mau << endl;
    }
}

Ps cong(Ps* a, Ps* b) {
    Ps ketQua;
    ketQua.tu = a->tu * b->mau + b->tu * a->mau;
    ketQua.mau = a->mau * b->mau;
    return ketQua;
}

Ps nhan(Ps* a, Ps* b) {
    Ps ketQua;
    ketQua.tu = a->tu * b->tu;
    ketQua.mau = a->mau * b->mau;
    return ketQua;
}

int main() {
    Ps* a = new Ps;
    a->tu = 5; a->mau = 4;
    Ps* b = new Ps;
    b->tu = 2; b->mau = 2;
    Ps* c = new Ps;
    c->tu = 5; c->mau = 2;
    Ps* d = new Ps;
    d->tu = 2; d->mau = 5;


    cout << "Phan so a: " << endl;
    inPS(a);
    cout << "Phan so b: " << endl;
    inPS(b);
    cout << "Phan so c: " << endl;
    inPS(c);
    cout << "Phan so d: " << endl;
    inPS(d);


    *c = cong(a, b);
    cout << "a + b = " << endl;
    inPS(c);

    *d = nhan(a, b);
    cout << "a * b = " << endl;
    inPS(d);


    delete a;
    delete b;
    delete c;
    delete d;

    return 0;
}
