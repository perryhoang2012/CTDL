#include <cstddef>
#include <iostream>
using namespace std;

// step 1: define node
struct Node {
    int data;
    Node* pNext;
};

//step 2:
Node* initNode(int value){
   Node* p = new Node;
   p->data = value;
   p->pNext = NULL;

   return p;
};

//step 3: define stack
struct Stack {
    Node* pTop;
};

//step 4: init stack
void initStack(Stack& s) {
   s.pTop = NULL;
};

void pushStack(Stack& s, Node* p){
    if(s.pTop != NULL){
        p->pNext = s.pTop;
    } 
    s.pTop = p;
};

void printStack(Stack s){
    cout << "Stack s = pTop << ";
    for(Node* p = s.pTop; p != NULL;p = p->pNext){
        cout << p->data << "  ";
    }
    cout << ">>" << endl;
}

void podStack(Stack&s){
    if(s.pTop == NULL){
        return; 
    }
    Node* p = s.pTop; // đặt 1 biến tạm để lưu lại thằng top
    s.pTop = p->pNext; // gán thằng top bằng thằng gần top nhất hiện tại
    delete p; //thu hồi thằng top muốn xoá

}


int main(){
    Stack s;
    initStack(s); // đang rỗng chưa có gì cả
    int val = 100;
    while (val != 0) {
        pushStack(s, initNode(val % 2));
        val = val / 2;
    }
    printStack(s);
    return 0;
};