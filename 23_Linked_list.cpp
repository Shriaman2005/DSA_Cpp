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

class List{
    Node* head;
    Node* tail;

    public:
    List()
    {
        head = tail = NULL; 
    }

    void push_front (int val)
    {
        Node* newNode = new Node(val);
        if(head == NULL)
        {
            head = tail = newNode;
            return;
        }
        else 
        {
            newNode->next = head;
            head = newNode;
        }
    }
    void push_back(int val)
    {
        Node* newNode = new Node(val);
        if (head == NULL)
        {
            head = tail = newNode;
        }
        else 
        {
            tail->next = newNode;
            tail = newNode;
        }
        
    }

    void pop_front()
    {
        if(head ==NULL)
        {
            cout<< "LL is empty";
            return;
        }
        Node* temp = head;
        head = head-> next;
        temp->next=NULL;
        delete temp; 
    }

    void pop_back()
    {
        if (head == NULL)
        {
            cout<< "LL is empty";
            return;
        }
        Node* temp = head;
        while(temp->next!=tail)
        {
            temp=temp->next;
        }
        temp->next=NULL;
        
        delete tail;
        tail = temp;
    }

    void insert(int val, int pos)
    {
        if(pos<0)
        {
            cout<< "Invalid position";
            return;
        } 
        if(pos == 0)
        {
            push_front(val);
            return;
        }
        Node* temp = head;
        for(int i=0;i<pos-1;i++)
        {
            if(temp== NULL) cout<< "invalid pos\n";
            temp = temp-> next;
        }
        Node* newNode = new Node(val);
        newNode->next = temp->next;
        temp->next = newNode; 
    }
    int search(int tar)
    {
        int idx=0;
        Node* temp =head;
        while(temp!= NULL)
        {
            if(temp->data == tar)
            {
                return idx; 
            }
            temp = temp->next;
            idx++;
        }
    }

    void printLL()
    {
        Node* temp = head;
        while (temp != NULL)
        {
            cout<< temp-> data<<"-> ";
            temp = temp-> next;
        }
        cout<< "NULL"<<endl;
    }
};
/*
```cpp
// Linked List Reverse Function (Iterative - 3 Pointer Approach)

ListNode* reverser(ListNode* head)
{
    // prev initially NULL hoga (kyunki reversed list ka last NULL pe point karega)
    ListNode* prev = NULL;

    // curr initially head pe hoga (jahan se traversal start karna hai)
    ListNode* curr = head;

    // next pointer temporary storage ke liye (connection lose na ho)
    ListNode* next = NULL;

    // jab tak pura list traverse nahi hota
    while(curr != NULL)
    {
        // step 1: next node save karo
        next = curr->next;

        // step 2: current node ka link reverse karo
        // pehle jo aage point kar raha tha, ab peeche karega
        curr->next = prev;

        // step 3: prev ko aage badhao
        // prev ab current ban jayega
        prev = curr;

        // step 4: curr ko next pe move karo
        curr = next;
    }

    // loop ke baad prev new head ban jata hai
    return prev;
}
```

*/
int main()
{
    List ll;

    ll.push_front(1);
    ll.push_front(2);
    ll.push_front(3);
    // ll.push_back(4);
    ll.insert(5,2);
    ll.printLL();
    cout<<ll.search(1);
    return 0;
}


