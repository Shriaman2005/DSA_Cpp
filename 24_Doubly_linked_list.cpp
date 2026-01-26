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