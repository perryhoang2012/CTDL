#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <ostream>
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

// dinh nghia HashTable
const int SIZE = 5;
struct HashTable {
    struct Bucket {
        Node* pHead;
        Node* pTail;
       
    };
    Bucket bk[SIZE];
    int size;
   
};

// STEP 6 khoi tạo HashTable
void initHashtable(HashTable& h, int size){
    for(int i = 0; i < size; i++){
       h.bk[i].pHead = NULL;
       h.bk[i].pTail = NULL;
    }
    h.size = size;
}

int hashFunc(HashTable h, int value){
    return abs(value) % h.size;
}


void addHashtable(HashTable&h , int value){
    int key = hashFunc(h,value);
    Node* p =  initNode(value);
    if(h.bk[key].pHead == NULL && h.bk[key].pTail == NULL){
        h.bk[key].pHead = p;
        h.bk[key].pTail = p;
    } else {
        h.bk[key].pTail->pNext = p;
        h.bk[key].pTail = p;
    }
}


void printHashtable(HashTable h){
    cout << "Hash table. size: " << SIZE << endl;
    for(int i = 0; i < SIZE; i++){
        cout << "Index: " << i << "       ";
        for(Node* p =h.bk[i].pHead; p != NULL; p = p->pNext){
            cout << p->data << " ";
        }
        cout << endl;
    }
}

bool timeGT(HashTable h, int value){
    // b 1 xác định vị trí

    int i = hashFunc(h,value);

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
    initHashtable(h, 7);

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

};