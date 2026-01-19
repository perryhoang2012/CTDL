#include <iostream>
using namespace std;

// step 1: define node
struct Node {
    int data;
    Node* pNext;
};

// step 2: init node
Node* initNode(int value) {
    Node* p = new Node;
    p->data = value;
    p->pNext = nullptr;
    return p;
}

// step 3: define stack
struct Stack {
    Node* pTop;
};

// step 4: init stack
void initStack(Stack& s) {
    s.pTop = nullptr;
}

bool isEmpty(const Stack& s) {
    return s.pTop == nullptr;
}

void pushStack(Stack& s, Node* p) {
    if (s.pTop != nullptr) {
        p->pNext = s.pTop;
    }
    s.pTop = p;
}

bool popStack(Stack& s) {
    if (s.pTop == nullptr) {
        return false;
    }
    Node* p = s.pTop;      // lưu node top
    s.pTop = p->pNext;     // cập nhật top
    delete p;              // xoá node cũ
    return true;
}

void clearStack(Stack& s) {
    while (!isEmpty(s)) {
        popStack(s);
    }
}

void printStack(const Stack& s) {
    cout << "pTop << ";
    for (Node* p = s.pTop; p != nullptr; p = p->pNext) {
        cout << p->data << "  ";
    }
    cout << ">>" << endl;
}

// hàm di chuyển 1 đĩa từ from sang to, có kiểm tra luật
bool moveDisk(Stack& from, Stack& to) {
    if (isEmpty(from)) {
        cout << "Cot nguon dang rong, khong di chuyen duoc!\n";
        return false;
    }

    int disk = from.pTop->data;

    // nếu cột đích không rỗng thì kiểm tra luật
    if (!isEmpty(to) && disk > to.pTop->data) {
        cout << "Khong the dat dia to (" << disk << ") len dia nho (" << to.pTop->data << ")!\n";
        return false;
    }

    // di chuyển: tạo node mới trên stack đích, xoá node ở stack nguồn
    pushStack(to, initNode(disk));
    popStack(from);
    return true;
}

int main() {
    Stack s;   // A
    Stack s2;  // B
    Stack s3;  // C

    initStack(s);
    initStack(s2);
    initStack(s3);

    int dem = 0;

    while (true) {
        cout << "--- Tower of Hanoi ---" << endl;
        cout << "\t0. Init" << endl;
        cout << "\t1. A -> B" << endl;
        cout << "\t2. B -> A" << endl;
        cout << "\t3. B -> C" << endl;
        cout << "\t4. C -> B" << endl;
        cout << "\t5. C -> A" << endl;
        cout << "\t6. A -> C" << endl;
        cout << "\t7. Clear all..." << endl;
        cout << "\t8. Exit" << endl;
        cout << "=========================" << endl;
        cout << "A Tower" << endl;
        printStack(s);
        cout << "------------------------" << endl;
        cout << "B Tower" << endl;
        printStack(s2);
        cout << "------------------------" << endl;
        cout << "C Tower" << endl;
        printStack(s3);
        cout << "------------------------" << endl;
        cout << "So lan di chuyen: " << dem << endl;
        cout << "------------------------" << endl;
        cout << "Please input: ";

        int choice;
        cin >> choice;

        switch (choice) {
        case 0: {
            clearStack(s);
            clearStack(s2);
            clearStack(s3);

            int soDia;
            cout << "Enter the number of disks: ";
            cin >> soDia;
            while (soDia >= 1) {
                pushStack(s, initNode(soDia));
                soDia--;
            }
            dem = 0;
            break;
        }
        case 1: { // A -> B
            if (moveDisk(s, s2)) dem++;
            break;
        }
        case 2: { // B -> A
            if (moveDisk(s2, s)) dem++;
            break;
        }
        case 3: { // B -> C
            if (moveDisk(s2, s3)) dem++;
            break;
        }
        case 4: { // C -> B
            if (moveDisk(s3, s2)) dem++;
            break;
        }
        case 5: { // C -> A
            if (moveDisk(s3, s)) dem++;
            break;
        }
        case 6: { // A -> C
            if (moveDisk(s, s3)) dem++;
            break;
        }
        case 7: {
            clearStack(s);
            clearStack(s2);
            clearStack(s3);
            initStack(s);
            initStack(s2);
            initStack(s3);
            dem = 0;
            break;
        }
        case 8:
            clearStack(s);
            clearStack(s2);
            clearStack(s3);
            return 0;
        default:
            cout << "Invalid choice" << endl;
            break;
        }
    }

    return 0;
}
