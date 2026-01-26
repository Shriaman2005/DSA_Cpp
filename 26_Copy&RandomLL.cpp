//Leetcode 138

/* 
Definition for a Node.
Har node me 3 cheezein hoti hain:
1. val     -> node ka data
2. next    -> next node ka address
3. random  -> list ke kisi bhi node ka address (ya NULL)
*/
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};

class Solution {
public:
    Node* copyRandomList(Node* head) {

        // 🧠 Edge case:
        // Agar original linked list hi empty hai
        // to uski copy bhi empty hogi
        if (head == NULL) {
            return NULL;
        }

        /*
        unordered_map ka use:
        key   -> original node ka address
        value -> us original node ki copy ka address

        Iska kaam:
        jab random pointer set karna ho,
        tab quickly original node se uski copy mil jaye
        */
        unordered_map<Node*, Node*> m;

        // 🔹 Step 1: First node ki copy banana
        Node* newhead = new Node(head->val);

        // oldTemp -> original list ko traverse karega
        // newTemp -> copied list ko traverse karega
        Node* oldTemp = head->next;
        Node* newTemp = newhead;

        // original head aur new head ka mapping store
        m[head] = newhead;

        /*
        🔁 Step 2: Sirf NEXT pointers ke saath
        poori linked list ki copy banana

        Is loop me:
        - new nodes create ho rahe hain
        - next pointers set ho rahe hain
        - random pointers abhi ignore kiye ja rahe hain
        */
        while (oldTemp != NULL) {

            // original node ke data se new node create
            Node* copyNode = new Node(oldTemp->val);

            // mapping store:
            // original node -> copied node
            m[oldTemp] = copyNode;

            // copied list ka next set
            newTemp->next = copyNode;

            // dono pointers aage badhao
            oldTemp = oldTemp->next;
            newTemp = newTemp->next;
        }

        /*
        Ab tak situation:
        - poori list copy ho chuki hai (next pointers ke saath)
        - unordered_map me har original node ka copy available hai
        - random pointers abhi NULL hain
        */

        // 🔁 Step 3: Random pointers set karna
        oldTemp = head;
        newTemp = newhead;

        while (oldTemp != NULL) {

            /*
            original node ka random:
            oldTemp->random

            us random node ki copy:
            m[oldTemp->random]

            isi ko new node ke random me set kar do
            */
            newTemp->random = m[oldTemp->random];

            // dono pointers aage
            oldTemp = oldTemp->next;
            newTemp = newTemp->next;
        }

        // 🔚 Finally copied list ka head return
        return newhead;
    }
};
