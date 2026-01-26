// leetcode 31
class Solution {
public:
    void nextPermutation(vector<int>& nums) {

        int n = nums.size();
        int pv = -1;   // pivot index (jaha se permutation badlegi)

        // STEP 1:
        // Right se left jaake pehla index dhundo jaha
        // nums[i] < nums[i+1]
        // Ye wahi jagah hai jaha next permutation possible hoti hai
        for (int i = n - 2; i >= 0; i--)
        {
            if (nums[i + 1] > nums[i])
            {
                pv = i;
                break;
            }
        }

        // Agar pivot nahi mila, matlab array last permutation hai
        // (pure descending order)
        // Next permutation = first permutation (reverse whole array)
        if (pv == -1)
        {
            reverse(nums.begin(), nums.end());
            return;
        }

        // STEP 2:
        // Right side se pivot se just bada element dhundo
        // Taaki next lexicographical permutation ban sake
        for (int i = n - 1; i > pv; i--)
        {
            if (nums[pv] < nums[i])
            {
                swap(nums[i], nums[pv]);
                break;
            }
        }

        // STEP 3:
        // Pivot ke baad ka part reverse kar do
        // Kyunki hume smallest possible arrangement chahiye
        int i = pv + 1, j = n - 1;
        while (i <= j)
        {
            swap(nums[i++], nums[j--]);
        }
    }
};

/*
    DRY RUN: Next Permutation (LeetCode 31)

    Example (6-digit number):
    nums = [1, 4, 6, 5, 3, 2]

    STEP 1: Pivot find karna
    ------------------------
    Right se left check karte hain:

    index:  0  1  2  3  4  5
    nums : [1, 4, 6, 5, 3, 2]

    Compare:
    nums[4] (3) < nums[5] (2) ❌
    nums[3] (5) < nums[4] (3) ❌
    nums[2] (6) < nums[3] (5) ❌
    nums[1] (4) < nums[2] (6) ✅

    Pivot index = 1
    Pivot value = 4

    STEP 2: Pivot se just bigger element dhundhna (right side me)
    --------------------------------------------------------------
    Right se scan karte hain jo pivot (4) se bada ho:

    Right side elements = [6, 5, 3, 2]

    First element > 4 = 5

    Swap pivot with 5

    After swap:
    [1, 5, 6, 4, 3, 2]

    STEP 3: Pivot ke baad wale part ko reverse karna
    ------------------------------------------------
    Pivot index = 1
    Pivot ke baad ka part = [6, 4, 3, 2]

    Reverse it:
    [2, 3, 4, 6]

    Final array:
    [1, 5, 2, 3, 4, 6]

    --------------------------------
    NEXT PERMUTATION RESULT:
    [1, 5, 2, 3, 4, 6]
    --------------------------------

    NOTE:
    - Step 1 next permutation ka turning point dhoondta hai
    - Step 2 number ko thoda sa bada karta hai
    - Step 3 remaining part ko smallest banata hai
*/
