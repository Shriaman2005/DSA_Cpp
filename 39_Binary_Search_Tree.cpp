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
};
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
};

void make_inorder(Node*root,vector<int>& arr)
{
    if(root==NULL) return;
    make_inorder(root->left,arr);
    arr.push_back(root->data);
    make_inorder(root->right,arr);
}

Node* buildBSTfromSorted(vector<int> arr,int st, int end)
{
    if(st>end) return NULL;
    int mid = st+(end-st)/2;

    Node* root = new Node(arr[mid]);
    root->left = buildBSTfromSorted(arr,st,mid-1);
    root->right = buildBSTfromSorted(arr,mid+1,end);
    return root;
};

Node* Merge2BST(Node* root1,Node* root2)
{
    vector<int> arr1,arr2;
    make_inorder(root1,arr1);
    make_inorder(root2,arr2);

    vector<int> temp;

    int i=0,j=0;
    while(i<arr1.size() && j<arr2.size())
    {
        if(arr1[i]<arr2[j]) temp.push_back(arr1[i++]);
        else temp.push_back(arr2[j++]);
    }

    while(i<arr1.size()) temp.push_back(arr1[i++]);
    while(j<arr2.size()) temp.push_back(arr2[j++]);

    return buildBSTfromSorted(temp,0,temp.size()-1);

};

int main()
{
    // vector<int> arr = {9,7,4,5,8,6,3,0,3,2,1};
    vector<int> arr1 = {2,3,4,9,4,7};
    vector<int> arr2 = {6,80,1,6,10,2};

    // Node* root = buildBST(arr);
    Node* root1 = buildBST(arr1);
    Node* root2 = buildBST(arr2);

    Node* root3 = Merge2BST(root1,root2);
    inorder(root3);

    
    cout<<endl;
    // inorder(root);
    // cout<<endl;
    // cout<<search(root,56);
    // cout<<endl;
    // DeleteNode(root,6);
    // inorder(root);
    // cout<<endl;
    return 0;
}