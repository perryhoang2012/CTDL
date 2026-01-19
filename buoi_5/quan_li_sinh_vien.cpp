#include <iostream>
#include <string>
using namespace std;



struct SinhVien {
    int maSV;
    string hoTen;
    float diemTB;
    string xepLoai;

};



// step 1: define Struce Node
struct Node {
    Node* pPrev;
    SinhVien data;
    Node* pNext;
};

//step 2: cấp phát vùng nhớ để lưu giá trị cần lưu
Node* initNode(SinhVien value) {
    Node*p = new Node;
    p->data = value;
    p->pPrev = nullptr;
    p->pNext = nullptr;
    return p;

};
//step 3: định nghĩa cấu trúc List

struct List {
   Node* pHead;
   Node* pTail;
};

SinhVien* initSinhVien(SinhVien value){
    SinhVien*p = new SinhVien;
    p->maSV = value.maSV;
    p->hoTen = value.hoTen;
    p->diemTB = value.diemTB;
    p->xepLoai = value.xepLoai;
    return p;
}



// step 4: init list

void initList(List& list){
    list.pHead = nullptr;
    list.pTail = nullptr;
}



void addHead(List& list, Node* p) {

    if (list.pHead == nullptr && list.pTail == nullptr) {
        list.pHead = p;
        list.pTail = p;
    } else {
        p->pNext = list.pHead;
        list.pHead ->pPrev = p;
        list.pHead = p;
    }

};

void addTail(List& list, Node* p){
    if (list.pHead == nullptr && list.pTail == nullptr) {
        list.pHead = p;
        list.pTail = p;
    } else {
        p->pPrev = list.pTail;
        list.pTail -> pNext = p;
        list.pTail = p;
    }
}

void initDataListSv(List& list){
    addHead(list, initNode(initSinhVien({123, "Hoang Van Huynh", 9.1f, ""})));
    addHead(list, initNode(initSinhVien({124, "Nguyen Van A", 8.5f, ""})));
    addHead(list, initNode(initSinhVien({125, "Tran Van B", 7.8f, ""})));
    addHead(list, initNode(initSinhVien({126, "Le Van C", 6.9f, ""})));
    addHead(list, initNode(initSinhVien({127, "Pham Van D", 5.7f, ""})));
    addHead(list, initNode(initSinhVien({128, "Do Van E", 4.8f, ""})));
    addHead(list, initNode(initSinhVien({129, "Nguyen Van F", 3.5f, ""})));
    addHead(list, initNode(initSinhVien({130, "Tran Van G", 2.9f, ""})));
}

// void printListByForpHeadTopTail(const List& list) {
//     cout << "pHead -> pTail" << endl;
//     for(Node* p = list.pHead; p != nullptr; p = p->pNext){
//         cout << p->data << endl;
//     }
// }

// void printListByForpTailTopHead(List list) {
//     cout << "pTail -> pHead" << endl;
//     for(Node* p = list.pTail; p != nullptr; p = p->pPrev) {
//         cout << p->data << endl;

//     }
// }

int main(){

   List dssv;
   initList(dssv);



    return 0;
}