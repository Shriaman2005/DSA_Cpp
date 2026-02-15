class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        
        // Queue me pair store karenge:
        // {node pointer, uska virtual index}
        queue<pair<TreeNode*, unsigned long long>> q;
        
        // Root ko index 0 assign karte hain
        q.push({root, 0});
        
        int maxwidth = 0;

        /*
        DRY RUN EXAMPLE TREE:

                1
               / \
              2   3
             /     \
            4       7

        Index rule:
        left  = 2*i + 1
        right = 2*i + 2
        */

        while(q.size() > 0){
            
            int currlevelsize = q.size();
            
            // Level ke first aur last index nikaal lo
            unsigned long long stidx = q.front().second;
            unsigned long long endidx = q.back().second;

            // Width calculate karte hain
            maxwidth = max(maxwidth, (int)(endidx - stidx + 1));

            /*
            DRY RUN STEPS:

            LEVEL 1:
            Queue: (1,0)
            start = 0, end = 0
            width = 1
            maxwidth = 1

            Push children:
            (2,1), (3,2)

            ----------------------------------

            LEVEL 2:
            Queue: (2,1), (3,2)
            start = 1, end = 2
            width = 2
            maxwidth = 2

            Push children:
            (4,3), (7,6)
            (notice index 5 missing but virtual gap count hoga)

            ----------------------------------

            LEVEL 3:
            Queue: (4,3), (7,6)
            start = 3, end = 6
            width = 6 - 3 + 1 = 4
            maxwidth = 4

            No children → loop end
            */

            for(int i = 0; i < currlevelsize; i++)
            {
                auto curr = q.front();
                q.pop();

                // Left child ka virtual index
                if(curr.first->left){
                    q.push({curr.first->left, curr.second * 2 + 1});
                }

                // Right child ka virtual index
                if(curr.first->right){
                    q.push({curr.first->right, curr.second * 2 + 2});
                }
            }
        }

        return maxwidth; // Final answer = 4 (is example ke liye)
    }
};
