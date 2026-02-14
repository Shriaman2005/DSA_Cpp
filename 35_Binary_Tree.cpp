#include <iostream>
#include <vector>
#include <queue>
#include <map>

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

static int idx = -1;

Node* buildTree(vector<int> preorder)
{
    idx++;
    if(preorder[idx] ==-1) return NULL;

    Node* root = new Node(preorder[idx]);
    root->left = buildTree(preorder);
    root->right = buildTree(preorder);

    return root;
}

void print_preorder(Node* root)
{
    if(root ==NULL) return;

    cout << root->data << " ";
    print_preorder(root->left);
    print_preorder(root->right);
}

void print_inorder(Node* root)
{
    if(root ==NULL) return;

    print_inorder(root->left);
    cout << root->data << " ";
    print_inorder(root->right);
    
}

void print_postorder(Node* root)
{
    if(root==NULL) return;
    
    print_postorder(root->left);
    print_postorder(root->right);
    cout<< root->data <<" ";
}

void print_levelorder(Node* root)
{
    queue<Node*> q;

    q.push(root);
    q.push(NULL);

    while(q.size()>0)
    {
        Node* curr = q.front();
        q.pop();

        if(curr == NULL)
        {
            if(!q.empty())
            {
                cout<<endl;
                q.push(NULL);
                continue;
            }
            else{
                break;
            } 
        }

        cout<< curr->data<< " ";

        if(curr->left != NULL)
        {
            q.push(curr->left);
        }
        if(curr->right != NULL)
        {
            q.push( curr->right);
        }
    }
    cout << endl;
}

int height(Node* root)
{   
    if(root == NULL) return 0;

    int a = height(root->left);
    int b = height(root->right);

    return max(a,b) +1;

}

int count_Nodes(Node* root)
{
    if(root==NULL) return 0;

    int a = count_Nodes(root->left);
    int b = count_Nodes(root->right);

    return a+b+1;
}

int Sum_Nodes(Node* root)
{
    if(root==NULL) return 0;
    
    int a = Sum_Nodes(root->left);
    int b = Sum_Nodes(root->right);
    int sum = a+b;

    return a+b+root->data;
}

void print_topView(Node* root)
{
    queue<pair<Node*,int>> q;
    map<int,int> m; //<horizontal_distance, node data>
    q.push({root,0});

    while(q.size()>0)
    {
        Node* curr=q.front().first;
        int currHorizontalDist = q.front().second;
        q.pop();

        if(m.find(currHorizontalDist)==m.end())
        {
            m[currHorizontalDist] = curr->data;
        }
        if(curr->left != NULL)
        {
            q.push({curr->left,currHorizontalDist-1});
        }

        if(curr->right != NULL)
        {
            q.push({curr->right,currHorizontalDist+1});
        }
    }

    for(auto it:m)
    {
        cout<<it.second<<" ";
    }
    cout<< endl;
}

void kthLevel(Node* root, int k)
{
    if(root==NULL) return;
    if(k==1)
    {   
        cout<< root->data<<" ";
        return;
    }
    kthLevel(root->left,k-1);
    kthLevel(root->right,k-1);
}

int Sum_Tree(Node* root)
{
    if(root == NULL) return 0;
    int leftsum = Sum_Tree(root->left);
    int rightsum = Sum_Tree(root->right);
    
    root->data += leftsum+rightsum;
    return root->data;
}

int main()
{
    vector<int> preorder = {1,2,-1,-1,3,4,-1,-1,5,-1,-1};
    
    Node* root = buildTree(preorder);
    
    cout<<endl;
    cout<<"Preorder Traversal"<<endl;
    print_preorder(root);
    cout<<endl;
    cout<<"Inorder Traversal"<<endl;
    print_inorder(root);
    cout<<endl;
    cout<<"Post Traversal"<<endl;
    print_postorder(root);
    cout<< endl;
    cout<<"Level Order Traversal"<<endl;
    print_levelorder(root);
    cout<< endl;
    
    cout<< "Height of Binary Tree is: "<<height(root)<<endl;
    cout<< "Number of Nodes in BT are: "<<count_Nodes(root)<<endl;
    cout<< "The Sum of All Nodes are: "<<Sum_Nodes(root)<<endl;
    
    cout<< "Top View: ";
    print_topView(root);
    cout<< "Kth Level: ";
    kthLevel(root,3);
    cout<<endl;
    print_preorder(root);
    Sum_Tree(root);
    cout<<endl;
    print_preorder(root);
    cout<<endl;
    return 0; 
}
