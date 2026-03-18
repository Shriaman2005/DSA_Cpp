#include <climits>
#include <iostream>
#include <vector>
using namespace std;

class Node{
    public:
    int data;
    Node* left;
    Node* right;

    Node(int val)
    {
        data = val;
        left = right = NULL; 
    }
};

class info{
    public:
    int mn,mx,sz;

    info(int mi,int ma, int size){
        mn = mi;
        mx = ma;
        sz = size;
    }
};

info helper(Node* root)
{
    if(root==NULL) return info(INT_MAX,INT_MIN,0);
    info left = helper(root->left);
    info right = helper(root->right);

    if(root->data > left.mx && root->data <right.mn)
    {
        int currmin = min(root->data, left.mn);
        int currmax = max(root->data, right.mx);
        int currsz = left.sz + right.sz +1;

        return info(currmin, currmax, currsz);
    }

    return info(INT_MIN,INT_MAX,max(left.sz,right.sz));
}

int largestbst(Node* root){
    info in = helper(root);
    return in.sz;

}

Node* rightmostInleftsubtree(Node* root)
{
    Node* ans;

    while(root!= NULL)
    {
        ans = root;
        root = root->right;
    }

    return ans;
}

Node* leftmostInrightsubtree(Node* root)
{
    Node* ans;

    while(root!= NULL)
    {
        ans = root;
        root = root->left;
    }

    return ans;
}

vector<int> getpredsucc(Node* root, int key)
{
    Node* curr = root;
    Node* pred = NULL;
    Node* succ = NULL;

    while(curr!=NULL)
    {
        if(key<root->data)
        {
            succ = curr;
            curr = curr->left;
        }
        else if(key > curr->data)
        {
            pred = curr;
            curr = curr->right;
        }
        else
        {
            if(curr->left!=NULL)
            {
               pred = rightmostInleftsubtree(curr->left);
            }
            if(curr->right != NULL)
            {
                succ = leftmostInrightsubtree(curr->right);
            }
            break;
        }
    }
    return {pred->data,succ->data};
}

int main()
{
    Node* root = new Node(10);
    root->left = new Node(5);
    root->right = new Node(15);
    root->left->left = new Node(1);
    root->left->right = new Node(8);
    root->right->right= new Node(7);

    cout<< largestbst(root)<<endl;

    int key = 7;
    vector<int> ans = getpredsucc(root,key);
    cout<< "predecessor: "<< ans[0] << endl;
    cout << "successor: " << ans[1] << endl;
    return 0;
}
