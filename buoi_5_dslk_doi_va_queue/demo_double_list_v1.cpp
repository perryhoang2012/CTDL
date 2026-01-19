#include <__config>
#include <iostream>
using namespace std;



// step 1: define Struce Node
struct Node {
    Node* pPrev;
    int data;
    Node* pNext;
};

//step 2: cấp phát vùng nhớ để lưu giá trị cần lưu
Node* initNode(int value) {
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
        p->pNext = list.pHead; // gán p next bằng cái thằng đầu tiên vừa thay thế
        list.pHead ->pPrev = p; //list.pHead để lấy ra địa chỉ của thằng đang dứng đầu và sau đó dùng -> để gán lại pPre bằng thằng cần thêm vào
        list.pHead = p; // set lại pHead bằng thằng cần đưa vào đầu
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

void printListByForpHeadTopTail(List list) {
    cout << "pHead -> pTail" << endl;
    for(Node* p = list.pHead; p != nullptr; p = p->pNext){
        cout << p->data << endl;
    }
}

void printListByForpTailTopHead(List list) {
    cout << "pTail -> pHead" << endl;
    for(Node* p = list.pTail; p != nullptr; p = p->pPrev) {
        cout << p->data << endl;

    }
}


int main(){
    List list;
    initList(list); // empty list

    Node* p1 = initNode(10);
    addHead(list, p1);

    Node* p2 = initNode(79);
    addHead(list, p2);


    addTail(list, initNode(39));

    printListByForpHeadTopTail(list);
    printListByForpTailTopHead(list);


    return 0;
}

