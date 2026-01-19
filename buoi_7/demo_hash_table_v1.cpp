#include <cstddef>
#include <cstdlib>
#include <iostream>
using namespace std;

//step 1
struct Node {
    int data;
    Node* pNext;
};

//ste 2: khởi tạo node để lưu giá trị cần lưu

Node* initNode(int value){
    Node* p = new Node;
    p->data = value;
    p->pNext = NULL;

    return p;
};

struct Bucket {
    Node* pHead;
    Node* pTail;
};

void initBucket(Bucket& b){
    b.pHead = NULL;
    b.pTail = NULL;
}

// dinh nghia HashTable
const int SIZE = 5;
struct HashTable {
    Bucket bk[SIZE];
};

// STEP 6 khoi tạo HashTable
void initHashtable(HashTable& h){
    for(int i = 0; i < SIZE; i++){
        initBucket(h.bk[i]);
    }
}

int hashFunc(int value){
    return abs(value) % SIZE;
}

void addNodeBk(Bucket& b, Node* p){
    if (b.pHead == NULL && b.pTail == NULL){
        b.pHead = p;
        b.pTail = p;
    } else {
        b.pTail->pNext = p;
        b.pTail = p;
    }

}

void addHashtable(HashTable&h , int value){
    int key = hashFunc(value); // b1 : xác định vị trí của bucket
    addNodeBk(h.bk[key], initNode(value)); // thêm node vào trong bucket
}

void printBK(Bucket bk){
    for(Node* p =bk.pHead; p != NULL; p = p->pNext){
        cout << p->data << " ";
    }
    cout << endl;
}

void printHashtable(HashTable h){
    cout << "Hash table. size: " << SIZE << endl;
    for(int i = 0; i < SIZE; i++){
        cout << "Bucket: " << i << "       ";
        printBK(h.bk[i]);
    }
}

bool timeGT(HashTable h, int value){
    // b 1 xác định vị trí

    int i = hashFunc(value);

    // buoc 2 tap trung tìm trên bang băm
    for(Node* p = h.bk[i].pHead; p != NULL; p = p->pNext ){
        if(p->data == value){
            return true;
        }
    }
    return false;
}

int main(){

    HashTable h;
    initHashtable(h);

    //50 73 35 36 64 28 90 21 53 13

    addHashtable(h, 50);
    addHashtable(h, 73);
    addHashtable(h, 35);
    addHashtable(h, 36);
    addHashtable(h, 64);
    addHashtable(h, 28); 
    addHashtable(h, 90);
    addHashtable(h, 21);
    addHashtable(h, 53);
    addHashtable(h, 13);


    printHashtable(h);

    cout << "Tim gia tri " << 53 << endl;
    cout << "Ket qua la: "<< timeGT(h,53) << endl;


    cout << "Tim gia tri " << 63 << endl;
    cout << "Ket qua la: "<< timeGT(h,63) << endl;


    return 0;

}