class Solution {
public:

    // Ye function inorder array me val ka index find karta hai
    // Range sirf left se right tak search karte hain
    int search(vector<int>& inorder,int left, int right, int val)
    {
        for(int i=left;i<=right;i++)
        {
            if(inorder[i]==val)
            {
                return i;   // mil gaya index
            }
        }
        return -1;  // theoretically kabhi nahi aayega agar input valid hai
    }

    /*
        helper function tree build karta hai

        preorder -> root, left, right
        inorder  -> left, root, right

        preidx -> current root ka index preorder me
        left, right -> inorder ke current subtree ki boundary
    */
    TreeNode* helper(vector<int>& preorder, vector<int>& inorder,int& preidx, int left, int right)
    {
        // base case: agar range invalid ho gayi
        // matlab subtree exist nahi karta
        if(left>right) return NULL;

        // preorder ka current element hamesha root hota hai
        TreeNode* root = new TreeNode(preorder[preidx]);

        // inorder me root ka index find karo
        int inidx = search(inorder, left,right,preorder[preidx]);

        // preorder index ko aage badha do
        // next call me next root milega
        preidx++;

        // inorder me root ke left wale elements -> left subtree
        root->left = helper(preorder,inorder,preidx,left,inidx-1);

        // inorder me root ke right wale elements -> right subtree
        root->right = helper(preorder,inorder,preidx,inidx+1,right);

        return root;
    }

    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        int preidx =0;   // start from first element of preorder
        return helper(preorder,inorder,preidx,0,inorder.size()-1);      
    }
};


/*
====================== DRY RUN ======================

Example:
preorder = [3,9,20,15,7]
inorder  = [9,3,15,20,7]

Step 1:
preidx = 0
root = 3   (preorder[0])
inorder me 3 ka index = 1

Left subtree range (inorder): 0 to 0  -> [9]
Right subtree range: 2 to 4 -> [15,20,7]

--------------------------------------------------

Step 2 (Left subtree of 3):
preidx = 1
root = 9
inorder me 9 ka index = 0

Left range: 0 to -1 -> NULL
Right range: 1 to 0 -> NULL

So 9 leaf node ban gaya

--------------------------------------------------

Step 3 (Right subtree of 3):
preidx = 2
root = 20
inorder me 20 ka index = 3

Left range: 2 to 2  -> [15]
Right range: 4 to 4 -> [7]

--------------------------------------------------

Step 4 (Left of 20):
preidx = 3
root = 15
leaf node

Step 5 (Right of 20):
preidx = 4
root = 7
leaf node

--------------------------------------------------

Final Tree:

        3
       / \
      9   20
         /  \
        15   7

======================================================
*/
