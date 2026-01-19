#include <__config>
#include <cstddef>
#include <iostream>
using namespace std;

// step 1: create a struct Node
struct Node {
    int data;
    Node*pNext; // address of the next node
};

// step 2: cap phat dong cho node de luu tru gia tri can luu tru
Node* initNode(int value){
    Node*p = new Node;
    p->data = value;
    p->pNext = NULL;
    return p;
};



//step 3: define list
struct List {
    Node* pHead; // address of the first node
    Node* pTail; // address of the last node
};

//step 4: initialize list
void initList(List& l){
    l.pHead = NULL;
    l.pTail = NULL;
}

void addHead(List&l, Node*p){
    if (l.pHead == NULL && l.pTail == NULL){
        l.pHead = p;
        l.pTail = p;
    } else {
        p->pNext = l.pHead;
        l.pHead = p;
    }
};

void addTail(List&l, Node*p){
    if (l.pTail == NULL && l.pHead == NULL){
        l.pTail = p;
        l.pHead = p;
    } else {
        l.pTail->pNext = p;
        l.pTail = p;
    }

};

void printListFor(List&l){
   for(Node*p = l.pHead; p != NULL; p = p->pNext){
    cout << p->data << endl;
   };
};

void printListWhile(List&l){
    Node*p = l.pHead; // start
    while (p != NULL){
        cout << p->data << endl;
        p = p->pNext; // move to next node
    }
};

bool timGiaTri(List&l, int value){
    for(Node*p = l.pHead; p != NULL; p = p->pNext){
        if (p->data == value){
            return true;
        }
    }
    return false;
};

// p [data, p->next]

int* timDiaChiNode(List&l, int value){
    for(Node*p = l.pHead; p != NULL; p = p->pNext){
        if (p->data == value){
            return &(p->data);
        }
    }
    return NULL;
};

Node* timNodeTruocNodeCuoi(List&l){
   for(Node*p = l.pHead; p != NULL; p = p->pNext){
    if (p->pNext == l.pTail){
        return p;
    }
   }
   return NULL;
};

int main() {

   Node*p1 = initNode(10);
   Node*p2 = initNode(79);
   Node*p3 = initNode(39);
   Node*p4 = initNode(36);
   Node*p5 = initNode(16);

   List l;
   initList(l);

   addHead(l, p1);
   addHead(l, p2);
   addTail(l, p3);
   addTail(l, p4);
   addTail(l, p5);

   addTail(l, initNode(66));
   addHead(l, initNode(22));


   cout << "Print List While: " << endl;
   printListWhile(l);

   cout << "Print List For: " << endl;
   printListFor(l);

   int target = 44;
   cout << "Gia tri " << target << " " << (timGiaTri(l, target) ? "co" : "khong co") << " trong list" << endl;
   cout << "Dia chi cua node " << target << ": " << timDiaChiNode(l, target) << endl;

   cout << "Node truoc node cuoi: " << timNodeTruocNodeCuoi(l)->data << endl;


    return 0;
}
