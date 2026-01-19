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

int timGTNN(List l)
{
    if (l.pHead == nullptr)
    {
        return 0; // hoặc throw exception nếu list rỗng
    }
    int Min = l.pHead->data;
    for (Node *p = l.pHead->pNext; p != nullptr; p = p->pNext)
    {
        if (p->data < Min)
        {
            Min = p->data;
        }
    }

    return Min;
}

int timGTLN(List l)
{
    if (l.pHead == nullptr)
    {
        return 0;
    }
    int Max = l.pHead->data;
    for (Node *p = l.pHead->pNext; p != nullptr; p = p->pNext)
    {
        if (p->data > Max)
        {
            Max = p->data;
        }
    }

    return Max;
}


int timGTNNVaGTLN(List l, int &Min)
{
    if (l.pHead == nullptr)
    {
        Min = 0;
        return 0;
    }
    int Max = l.pHead->data;
    Min = l.pHead->data;
    for (Node *p = l.pHead->pNext; p != nullptr; p = p->pNext)
    {
        if (p->data > Max)
        {
            Max = p->data;
        }
        if (p->data < Min)
        {
            Min = p->data;
        }
    }

    return Max;
}

void timGiaTriDuong(List l, List &l2)
{
    for (Node *p = l.pHead; p != nullptr; p = p->pNext)
    {
        if (p->data > 0)
        {
            addTail(l2, initNode(p->data));
        }
    }
}

void initData(List &l)
{
    addTail(l, initNode(22));
    addTail(l, initNode(79));
    addTail(l, initNode(39));
    addTail(l, initNode(36));
    addTail(l, initNode(16));
    addTail(l, initNode(66));
    addTail(l, initNode(-50));
}


void xoaNodeDau(List &l)
{
    if (l.pHead == nullptr)
    {
        return;
    }
    Node *p = l.pHead;
    l.pHead = l.pHead->pNext;
    delete p;
    if (l.pHead == nullptr)
    {
        l.pTail = nullptr;
    }
}


void xoaNodeCuoi(List &l)
{
    if (l.pHead == nullptr)
    {
        return;
    }
    if (l.pHead == l.pTail)
    {
        delete l.pHead;
        l.pHead = nullptr;
        l.pTail = nullptr;
        return;
    }
    Node *p = l.pHead;
    while (p->pNext != l.pTail)
    {
        p = p->pNext;
    }
    delete l.pTail;
    l.pTail = p;
    l.pTail->pNext = nullptr;
}



int main()
{
    List l;
    initList(l);
    initData(l);

    cout << "\nTest:3. In list l" << endl;
    printListFor(l);
    cout << "\n";
    cout << "\nTest:4. Ham tim gia tri nho nhat" << endl;
    cout << "\t + Gia tri nho nhat la (-50): " << timGTNN(l) << endl;
    cout << "\nTest:5. Ham tim gia tri lon nhat" << endl;
    cout << "\t + Gia tri lon nhat la (79): " << timGTLN(l) << endl;
    cout << "\nTest:6. Ham tim gia tri nho nhat va lon nhat" << endl;
    int Max, Min;
    Max = timGTNNVaGTLN(l, Min);
    cout << "\t + Gia tri Max la (79): " << Max << endl;
    cout << "\t + Gia tri Min la (-50): " << Min << endl;

    cout << "\nTest:7. Ham tim cac gia tri duong" << endl;
    List l2;
    initList(l2);
    timGiaTriDuong(l, l2);
    printListFor(l2);
    cout << "\n";
    cout << "\nTest:8. Ham xoa node dau tien" << endl;
    xoaNodeDau(l);
    printListFor(l);
    cout << "\n";
    cout << "\nTest:9. Ham xoa node cuoi" << endl;
    xoaNodeCuoi(l);
    printListFor(l);
    cout << "\n";

    return 0;
}