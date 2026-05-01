#include <iostream>
using namespace std;

class Node
{
    public:
    int data;
    Node* next;
    Node* pre;

    Node(int val)
    {
        data = val;
        next = pre = NULL;
    }
};

class DoublyList
{
   
        Node* head;
        Node* tail;
        public:
        DoublyList()
        {
            head =tail =NULL;
        }
    
        void push_front(int val)
        {
            Node* newNode = new Node(val);
        
            if(head == NULL)
            {
                head= tail= newNode;
            }
            else
            {
                newNode->next = head;
                head->pre = newNode;
                head = newNode;
            }
        }

        void push_back(int val)
        {
            Node* newNode = new Node(val);
            if(head == NULL)
            {
                head = tail = newNode;
            }
            else
            {
                tail->next = newNode;
                newNode->pre = tail;
                tail = newNode;
            }
        }

        void pop_front()
        {
            if(head == NULL)
            {
                cout<<"List is Empty"<<endl;
            }
            else
            {
                Node* temp = head;
                head = head->next;
                if(head!= NULL) head->pre = NULL;
                temp->next = NULL;
                delete temp;
            }
        }

        void pop_back()
        {
            if(head == NULL)
            {
                cout<<"List is Empty\n";
            }
            else
            {
                Node* temp = tail;
                tail = tail->pre;
                if(tail!=NULL) tail->next = NULL;
                temp->pre = NULL;
                delete temp;
            }
        }

        void printdll()
        {
            Node* temp = head;
            while(temp!=NULL)
            {
                cout<<temp->data<<" <=> ";
                temp = temp->next;
            }
            cout<<"NULL";
        }
        
};

int main()
{
    DoublyList dll;
    dll.push_back(1);
    dll.push_back(2);
    dll.push_back(3);
    dll.push_front(3);
    dll.pop_front();
    dll.pop_back();
    dll.printdll();
    return 0;
}

/*
Fast & Slow Pointer Technique (Tortoise-Hare)
🎯 Use case: Find middle of linked list

ListNode* findMiddle(ListNode* head)
{
    // dono pointers head se start karte hain
    ListNode* slow = head;
    ListNode* fast = head;

    // jab tak fast 2 steps move kar sakta hai
    while(fast != NULL && fast->next != NULL)
    {
        slow = slow->next;          // 1 step
        fast = fast->next->next;    // 2 steps
    }

    // jab fast end pe pahuchta hai,
    // slow middle pe hota hai
    return slow;
}

### 🧠 Intuition (short)

* Fast 2x speed se chalta hai
* Jab fast end tak pahuchta hai → slow half distance cover karta hai
* ⇒ slow middle pe land karta hai

### ⚠️ Important Notes

* Even length list me **second middle** return hota hai
* Condition `fast && fast->next` is critical (2-step safety)

### 🔥 Other Important Uses of Fast–Slow Technique

1. **Cycle Detection (Floyd’s Algorithm)**

   * Agar fast == slow kabhi bhi → cycle exists

2. **Find Start of Cycle**

   * Ek pointer head pe, ek meeting point pe
   * Dono 1 step chalenge → start of cycle milta hai

3. **Check Palindrome Linked List**

   * Middle find karo → second half reverse → compare

4. **Find Length of Cycle**

   * Meeting ke baad loop count karo

5. **Split Linked List into Two Halves**

   * Slow middle deta hai → usse break karke 2 lists

### 🎯 Key Line to Remember
fast = fast->next->next;
slow = slow->next;

👉 Speed difference = position difference → problem solve
*/