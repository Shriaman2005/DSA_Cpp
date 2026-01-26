#include <iostream>
using namespace std;

class Node
{
    public:
    int data;
    Node* next;
    Node(int val)
    {
        data = val;
        next = NULL;
    }
};

class circularList
{
    Node* head;
    Node* tail;
    public:
    circularList()
    {
        head = tail = NULL;
    }

    void  insertAtHead(int val)
    {
        Node* newNode = new Node(val);
        if(head == NULL)
        {
            head = tail = newNode;
            tail->next = head;
        }
        else
        {
            newNode->next = head;
            head = newNode;
            tail->next = head;
        }
    }

    void insertAtTail(int val)
    {
        Node* newNode = new Node(val);
        if(head ==NULL)
        {
            head = tail = newNode;
            tail->next = head;
        }
        else
        {
            tail->next = newNode;
            newNode->next = head;
            tail = newNode; 
        }
    }
    void deleteAtHead()
    {
        if(head == NULL) return;
        else if(head == tail)
        {
            delete head;
            head = tail = NULL;
        }
        else
        {
            Node* temp = head;
            head = head->next;
            tail->next=head;
            temp->next = NULL;
            delete temp; 
        }
    }

    void deleteAtTail()
    {
        if(tail ==NULL) return;
        else if(head == tail)
        {
            delete tail;
            head = tail = NULL;
        }
        else
        {
            Node* temp = tail;
            Node* prev = head;
            while(prev->next!=tail)
            {
                prev = prev->next;
            }
            tail = prev ;
            tail->next = head;
            temp->next = NULL;
            delete temp;
        }
    }

    void printCll()
    {
        if(head == NULL)return;
        cout<< head->data<< " -> ";
        Node* temp = head->next;

        while (temp!=head)
        {
            cout<< temp->data<<" -> ";
            temp = temp->next;
        }
        cout<< temp->data<<" (loop started here)"<<endl;
    }
};



int main( )
{
    circularList cll;
    
    cll.insertAtHead(1);
    cll.insertAtHead(2);
    cll.insertAtHead(3);
    cll.insertAtHead(4);
    cll.insertAtHead(5);
    cll.insertAtHead(6);
    cll.insertAtTail(7);
    cll.deleteAtHead();
    cll.deleteAtTail(); 
    cll.printCll();
    return 0;
}