class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {

        // Ye Morris Traversal hai.
        // Intuition:
        // Normally inorder (Left -> Root -> Right) recursion ya stack se karte hain.
        // Yaha hum extra space use nahi kar rahe (O(1) space).
        // Trick: Har node ke inorder predecessor (IP) ko temporarily current node se link kar dete hain.

        vector<int> ans;          // final inorder store karega
        TreeNode* curr = root;    // current node pointer
        
        while(curr != NULL)
        {
            // Case 1: agar left child nahi hai
            // Matlab directly visit kar sakte hain (Left already done)
            if(curr->left == NULL)
            {
                ans.push_back(curr->val);   // visit root
                curr = curr->right;         // move to right subtree
            }
            else
            {
                // Case 2: left subtree exist karta hai
                // Inorder Predecessor (IP) find karo
                // IP = left subtree ka sabse right wala node
                TreeNode* IP = curr->left;

                while(IP->right != NULL && IP->right != curr)
                {
                    IP = IP->right;
                }

                // Agar IP ka right NULL hai
                // Matlab first time yaha aaye hain
                if(IP->right == NULL)
                {
                    // Temporary thread create kar do
                    IP->right = curr;

                    // Ab left subtree explore karo
                    curr = curr->left;
                }
                else
                {
                    // Agar IP->right == curr
                    // Matlab left subtree already traverse ho chuka hai

                    // Thread hata do (tree restore)
                    IP->right = NULL;

                    // Ab current node visit karo
                    ans.push_back(curr->val);

                    // Right subtree pe move karo
                    curr = curr->right;  
                }
            }
        }
        
        return ans;
    }
};
