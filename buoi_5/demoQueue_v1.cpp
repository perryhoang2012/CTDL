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



//step 3: define queue
struct Queue {
    Node* pFront; // address of the first node
    Node* pRear; // address of the last node
};

//step 4: initialize list
void initQueue(Queue& q){
    q.pFront = NULL;
    q.pRear = NULL;
}

void enQueue(Queue&q, Node*p){
    if (q.pRear == NULL && q.pFront == NULL){
        q.pRear = p;
        q.pFront = p;
    } else {
        q.pRear->pNext = p;
        q.pRear = p;
    }

};

void deQueue(Queue&q){
    if (q.pRear == NULL && q.pFront == NULL){
       return;
    }
    Node*p = q.pFront;
    q.pFront = q.pFront -> pNext;
    delete p;

};

void printListFor(Queue&q){
    cout << "pFront -> pRear" << endl;
   for(Node*p = q.pFront; p != NULL; p = p->pNext){
    cout << p->data << " ";
   };

};

void printListWhile(Queue&q){
    Node*p = q.pFront; // start
    while (p != NULL){
        cout << p->data << endl;
        p = p->pNext; // move to next node
    }
};


void initData(Queue &q)
{
    enQueue(q, initNode(22));
    enQueue(q, initNode(79));
    enQueue(q, initNode(39));
    enQueue(q, initNode(36));
    enQueue(q, initNode(16));
    enQueue(q, initNode(66));
    enQueue(q, initNode(-50));
    deQueue(q);
}


int main()
{
    Queue q;
    initQueue(q);
    // initData(q);

    // printListFor(q);

    while(true){
        cout << "1. Enqueue" << endl;
        cout << "2. Dequeue" << endl;
        cout << "3. Exit" << endl;
        printListFor(q);
        cout << endl;
        cout << "--------------------------------" << endl;
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;
        switch(choice){
            case 1:
                int value;
                cout << "Enter value: ";
                cin >> value;
                enQueue(q, initNode(value));
                break;
        case 2:
            deQueue(q);
            break;
        case 3:
            return 0;
        default:
            cout << "Invalid choice" << endl;
            break;
        }
    }

    return 0;
}