#include <iostream>
#include <vector>
using namespace std;

class Node
{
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

Node* insert(Node* root, int val)
{
    if(root==NULL) return new Node(val);
    if(root->data>val) root->left = insert(root->left,val);
    else root->right = insert(root->right,val);
    return root;
};

Node* buildBST(vector<int>& arr)
{
    Node* root = NULL;
    for(int it: arr) root = insert(root,it);
    return root;
};

void inorder(Node* root)
{
    if(root==NULL) return;
    inorder(root->left);
    cout<<root->data<<" ";
    inorder(root->right);
}

bool search(Node* root,int val)
{
    if(root==NULL) return false;
    if(root->data==val) return true;
    if(root->data>val) return search(root->left,val);
    else if(root->data<val) return search(root->right,val);
    else return false;
}
Node* InorderSuccessor(Node* root)// It is the leftmost node in the right subtree
{
    while(root!=NULL && root->left !=NULL)
    {
        root = root->left;
    }
    return root;
}
Node* DeleteNode(Node* root, int val)
{
    if(root==NULL) return NULL;
    if(root->data>val) root->left = DeleteNode(root->left,val);
    else if(root->data<val) root->right = DeleteNode(root->right,val);
    else 
    {// ager val == root aaye 
        if(root->left==NULL)// single child right
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if(root->right==NULL)// single child left
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        else// 2 children
        {
            Node* IS = InorderSuccessor(root->right);
            root->data = IS->data;
            root->right = DeleteNode(root->right,val);
        }

    }
    return root;
}

int main()
{
    vector<int> arr = {9,7,4,5,8,6,3,0,3,2,1};
    Node* root = buildBST(arr);
    inorder(root);
    cout<<endl;
    cout<<search(root,56);
    cout<<endl;
    DeleteNode(root,6);
    inorder(root);
    cout<<endl;
    return 0;
}