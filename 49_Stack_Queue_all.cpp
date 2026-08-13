#include <bits/stdc++.h>
using namespace std;

/* ============================================================
   1. STACK USING ARRAY
   ============================================================ */
class StackArray {
    int *arr;
    int capacity;
    int top;

public:
    StackArray(int size) {
        arr = new int[size];
        capacity = size;
        top = -1;   // stack khali hai initially
    }

    void push(int x) {
        if (top == capacity - 1) {
            cout << "Stack Overflow\n";
            return;
        }
        arr[++top] = x;   // pehle top increment, fir value daalo
    }

    void pop() {
        if (top == -1) {
            cout << "Stack Underflow\n";
            return;
        }
        top--;   // bas index ghata do, value waisi hi padi rehti hai
    }

    int peek() {
        if (top == -1) {
            cout << "Stack is empty\n";
            return -1;
        }
        return arr[top];
    }

    bool isEmpty() { return top == -1; }
    int size() { return top + 1; }

    ~StackArray() { delete[] arr; }
};


/* ============================================================
   2. QUEUE USING ARRAY (Circular Queue)
   ============================================================ */
class QueueArray {
    int *arr;
    int capacity;
    int front;
    int rear;
    int count;

public:
    QueueArray(int size) {
        arr = new int[size];
        capacity = size;
        front = 0;
        rear = -1;
        count = 0;
    }

    void enqueue(int x) {
        if (count == capacity) {
            cout << "Queue Overflow\n";
            return;
        }
        rear = (rear + 1) % capacity;   // circular wraparound ke liye mod
        arr[rear] = x;
        count++;
    }

    void dequeue() {
        if (count == 0) {
            cout << "Queue Underflow\n";
            return;
        }
        front = (front + 1) % capacity;   // front ko aage badhao
        count--;
    }

    int frontElement() {
        if (count == 0) {
            cout << "Queue is empty\n";
            return -1;
        }
        return arr[front];
    }

    bool isEmpty() { return count == 0; }
    int size() { return count; }

    ~QueueArray() { delete[] arr; }
};


/* ============================================================
   Node struct - dono linked list wale implementations ke liye
   ============================================================ */
class Node {
public:
    int data;
    Node* next;
    Node(int val) {
        data = val;
        next = NULL;
    }
};


/* ============================================================
   3. STACK USING LINKED LIST
   ============================================================ */
class StackLL {
    Node* top;   // head hi top ka kaam karega -> O(1) push/pop
    int count;

public:
    StackLL() {
        top = NULL;
        count = 0;
    }

    void push(int x) {
        Node* newNode = new Node(x);
        newNode->next = top;   // naya node purane top ko point karega
        top = newNode;         // naya node hi top ban gaya
        count++;
    }

    void pop() {
        if (top == NULL) {
            cout << "Stack Underflow\n";
            return;
        }
        Node* temp = top;
        top = top->next;
        delete temp;
        count--;
    }

    int peek() {
        if (top == NULL) {
            cout << "Stack is empty\n";
            return -1;
        }
        return top->data;
    }

    bool isEmpty() { return top == NULL; }
    int size() { return count; }

    ~StackLL() {
        while (top != NULL) pop();
    }
};


/* ============================================================
   4. QUEUE USING LINKED LIST
   ============================================================ */
class QueueLL {
    Node* front;   // sabse pehla element
    Node* rear;    // sabse aakhri element
    int count;

public:
    QueueLL() {
        front = NULL;
        rear = NULL;
        count = 0;
    }

    void enqueue(int x) {
        Node* newNode = new Node(x);

        if (rear == NULL) {   // pehla element hai
            front = rear = newNode;
            count++;
            return;
        }

        rear->next = newNode;
        rear = newNode;
        count++;
    }

    void dequeue() {
        if (front == NULL) {
            cout << "Queue Underflow\n";
            return;
        }

        Node* temp = front;
        front = front->next;

        if (front == NULL) rear = NULL;   // list khali ho gayi to rear bhi NULL

        delete temp;
        count--;
    }

    int frontElement() {
        if (front == NULL) {
            cout << "Queue is empty\n";
            return -1;
        }
        return front->data;
    }

    bool isEmpty() { return front == NULL; }
    int size() { return count; }

    ~QueueLL() {
        while (front != NULL) dequeue();
    }
};


/* ============================================================
   MAIN - sabka demo ek saath
   ============================================================ */
int main() {

    cout << "===== Stack using Array =====\n";
    StackArray sa(5);
    sa.push(10); sa.push(20); sa.push(30);
    cout << "Top: " << sa.peek() << endl;
    sa.pop();
    cout << "Top after pop: " << sa.peek() << endl;
    cout << "Size: " << sa.size() << endl << endl;

    cout << "===== Queue using Array =====\n";
    QueueArray qa(5);
    qa.enqueue(10); qa.enqueue(20); qa.enqueue(30);
    cout << "Front: " << qa.frontElement() << endl;
    qa.dequeue();
    cout << "Front after dequeue: " << qa.frontElement() << endl;
    cout << "Size: " << qa.size() << endl << endl;

    cout << "===== Stack using Linked List =====\n";
    StackLL sl;
    sl.push(10); sl.push(20); sl.push(30);
    cout << "Top: " << sl.peek() << endl;
    sl.pop();
    cout << "Top after pop: " << sl.peek() << endl;
    cout << "Size: " << sl.size() << endl << endl;

    cout << "===== Queue using Linked List =====\n";
    QueueLL ql;
    ql.enqueue(10); ql.enqueue(20); ql.enqueue(30);
    cout << "Front: " << ql.frontElement() << endl;
    ql.dequeue();
    cout << "Front after dequeue: " << ql.frontElement() << endl;
    cout << "Size: " << ql.size() << endl;

    return 0;
}
