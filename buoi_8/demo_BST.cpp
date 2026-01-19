#include <iostream>
#include <stack>
using namespace std;

struct Node {
    int data;
    Node* pLeft;
    Node* pRight;
};

Node* initNode(int value){
    Node* p = new Node;
    p->data = value;
    p->pLeft = NULL;
    p->pRight = NULL;
    return p;
}


struct Tree {
    Node* pRoot;
    int size;
};

void initTree(Tree& t){
    t.pRoot = NULL;
    t.size = 0;
}

// Sửa hàm add để lưu đúng cha cần gắn node con vào
void add(Tree& t, int value){
    Node* p = initNode(value);
    if (t.pRoot == NULL){ // trường hợp cây rỗng
        t.pRoot = p;
        t.size++;
        return;
    } else {
        Node* pGoto = t.pRoot;
        Node* pLoca = NULL;

        // tìm node cha thích hợp
        while(pGoto != NULL){
            pLoca = pGoto; // phải lưu lại node cha trước khi di chuyển xuống con
            if(p->data < pGoto->data){
                pGoto = pGoto->pLeft;
            } else if (p->data > pGoto->data) {
                pGoto = pGoto->pRight;
            } else {
                // đã tồn tại, không thêm node trùng
                delete p;
                return;
            }
        }

        // gắn node p vào vị trí đúng của cây nhị phân tìm kiếm
        if(p->data < pLoca->data){
            pLoca->pLeft = p;
        } else if (p->data > pLoca->data) {
            pLoca->pRight = p;
        }
        t.size++;
    }
}

void add(Tree& t, Node* p){
    if(t.pRoot == NULL){
        t.pRoot = p;
        t.size++;
        return;
    }

    Node* pGoto = t.pRoot;
    Node* pLoca = NULL;

    while(pGoto != NULL){
        pLoca = pGoto;
        if(p->data < pGoto->data){
            pGoto = pGoto->pLeft;
        } else if (p->data > pGoto->data) {
            pGoto = pGoto->pRight;
        } else {
            // đã tồn tại node giá trị này
            return;
        }
    }

    if(p->data < pLoca->data){
        pLoca->pLeft = p;
    } else if (p->data > pLoca->data) {
        pLoca->pRight = p;
    }
    t.size++;
}

void printTree(Tree t){
    stack<Node*> s;
    Node* p = t.pRoot;

    while (p!= NULL || !s.empty()) {
        while (p!= NULL) {
            s.push(p);
            p = p->pLeft;
        }
        p = s.top();
        cout << p->data << " ";
        s.pop();
        p = p->pRight;
    }
}
bool timGiaTri(Tree t, int value){
    Node* p = t.pRoot;
    while (p!= NULL) {
        if(p->data == value){
            return true;
        } else if (value < p->data) {
            p = p->pLeft;
        } else {
            p = p->pRight;
        }
    }
    return false;
}

int tong(Tree t){
    int tong = 0;

    stack<Node*> s;
    Node* p = t.pRoot;

    while (p!= NULL || !s.empty()) {
        while (p!= NULL) {
            s.push(p);
            p = p->pLeft;
        }
        p = s.top();
        tong += p->data;
        s.pop();
        p = p->pRight;
    }
    return tong;
}
int main(){
    Tree t;
    initTree(t);
    Node* p = initNode(50);

    add(t, p);
    add(t, 73);
    add(t, 66);
    add(t, 15);
    add(t, 88);
    add(t, 39);
    add(t, 72);
    add(t, 28);
    add(t, 96);
    add(t, 33);
    add(t, 81);

    printTree(t);

    
    cout << "Tim gia tri " << 53 << endl;
    cout << "Ket qua la: "<< (timGiaTri(t,53) ? "co" : "khong co") << endl;

    cout << "Tim gia tri " << 63 << endl;
    cout << "Ket qua la: "<< (timGiaTri(t,63) ? "co" : "khong co") << endl;

    cout << "Tim gia tri " << 50 << endl;
    cout << "Ket qua la: "<< (timGiaTri(t,50) ? "co" : "khong co") << endl;

    cout << "Tong cac gia tri trong cay la: " << tong(t) << endl;
    return 0 ;
}
