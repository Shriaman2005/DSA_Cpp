// Leetcode 1 (Two Sum)
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        
        // unordered_map to store:
        // key   -> number
        // value -> us number ka index
        unordered_map<int, int> map;
        
        vector<int> ans;

        // Array traverse kar rahe hain
        for(int i = 0; i < nums.size(); i++)
        {
            int first = nums[i];          // current element
            int second = target - first;  // required element to reach target

            // Check: kya 'second' pehle map mein exist karta hai?
            if(map.find(second) != map.end())
            {
                // Agar mil gaya:
                // map[second] -> uska index
                // i -> current index
                ans.push_back(map[second]);
                ans.push_back(i);
                return ans; // answer mil gaya, directly return
            }

            // Agar nahi mila, to current element ko map mein store karo
            // so that future elements isko use kar sake
            map[first] = i;
        }

        // Agar koi pair nahi mila
        return {};
    }
};



// Leetcode 287 (Find the Duplicate Number)
class Solution {
public:
    int findDuplicate(vector<int>& nums) {

        // slow aur fast dono ko start karwa diya
        // nums[0] se, taki linked list jaisa traversal start ho
        int fast = nums[0], slow = nums[0];

        // -------- Phase 1: Cycle detect karna --------
        // slow -> 1 step chalta hai
        // fast -> 2 step chalta hai
        // agar cycle hogi, to dono kisi point par milenge
        do {
            slow = nums[slow];           // slow ek step aage
            fast = nums[nums[fast]];    // fast do step aage
        } while (slow != fast);          // jab tak dono meet na karein

        // -------- Phase 2: Cycle ka entry point (duplicate) find karna --------
        // slow ko starting point par wapas le aaye
        slow = nums[0];

        // ab slow aur fast dono ek-ek step chalayenge
        // jahan ye milenge, wahi duplicate number hoga
        while (slow != fast) {
            slow = nums[slow];           // slow ek step
            fast = nums[fast];           // fast bhi ek step
        }

        // slow (ya fast) ab duplicate number ko point kar raha hai
        return slow;
    }
};



// Leetcode 15 (3 Sum)
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        
        int n = nums.size();
        vector<vector<int>> ans;

        // Step 1: Array ko sort kar rahe hain
        // Sorting se two-pointer technique apply karna easy ho jata hai
        sort(nums.begin(), nums.end());

        // Step 2: Har element ko first element maan ke loop chalayenge
        for (int i = 0; i < n; i++)
        {
            // Duplicate first element skip karo
            // taki same triplet baar-baar na aaye
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            // Two pointers initialize
            int j = i + 1;      // left pointer
            int k = n - 1;      // right pointer

            // Jab tak pointers cross na ho
            while (j < k)
            {
                // Check karo: nums[i] + nums[j] + nums[k] == 0 ?
                // => nums[j] + nums[k] == -nums[i]
                if (nums[j] + nums[k] == -nums[i])
                {
                    // Valid triplet mil gaya
                    ans.push_back({nums[i], nums[j], nums[k]});

                    // Pointers move karo next possible values ke liye
                    j++;
                    k--;

                    // Duplicate j values skip karo
                    while (j < k && nums[j] == nums[j - 1]) j++;

                    // Duplicate k values skip karo
                    while (j < k && nums[k] == nums[k + 1]) k--;
                }
                // Agar sum zyada hai, right pointer left lao
                else if (nums[j] + nums[k] > -nums[i])
                {
                    k--;
                }
                // Agar sum chhota hai, left pointer right le jao
                else
                {
                    j++;
                }
            }
        }

        // Sare unique triplets return karo
        return ans;
    }
};



//Leetcode 18 (4 Sum)
class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {

        // Step 1: Array ko sort kar rahe hain
        // Sorting se two-pointer logic apply kar paayenge
        sort(nums.begin(), nums.end());

        int n = nums.size();
        vector<vector<int>> ans;

        // Step 2: Pehla element fix karo
        for (int i = 0; i < n - 3; i++)
        {
            // Duplicate i skip karo
            // taki same quadruplet repeat na ho
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            // Step 3: Dusra element fix karo
            for (int j = i + 1; j < n - 2; j++)
            {
                // Duplicate j skip karo
                if (j > i + 1 && nums[j] == nums[j - 1]) continue;

                // Step 4: Two pointers for remaining two numbers
                int k = j + 1;
                int l = n - 1;

                // Target ko reduce kar diya
                // ab hume nums[k] + nums[l] == toFind chahiye
                long long toFind = (long long)target 
                                   - (long long)(nums[i] + nums[j]);

                // Jab tak pointers cross na ho
                while (k < l)
                {
                    // Current two pointer sum
                    long long sum = (long long)nums[k] + (long long)nums[l];

                    if (sum == toFind)
                    {
                        // Valid quadruplet mil gaya
                        ans.push_back({nums[i], nums[j], nums[k], nums[l]});

                        // Duplicate k values skip karo
                        while (k < l && nums[k] == nums[k + 1]) k++;

                        // Duplicate l values skip karo
                        while (k < l && nums[l] == nums[l - 1]) l--;

                        // Next possible combination ke liye move
                        k++;
                        l--;
                    }
                    // Agar sum zyada hai, right pointer left lao
                    else if (sum > toFind)
                    {
                        l--;
                    }
                    // Agar sum chhota hai, left pointer right le jao
                    else
                    {
                        k++;
                    }
                }
            }
        }

        // Sare unique quadruplets return karo
        return ans;
    }
};



//Leetcode 560 (Subarray Sum equals K)
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {

        int n = nums.size();
        int sum = 0;     // running prefix sum
        int count = 0;   // answer: number of subarrays with sum = k

        // map: prefixSum -> kitni baar ye prefix sum aaya hai
        map<int, int> S_map;

        // Base case:
        // prefix sum = 0 ek baar pehle se assume karte hain
        // taaki index 0 se start hone wale subarrays handle ho jaaye
        S_map[0] = 1;

        /*
        Example:
        nums = [1, 2, 3], k = 3

        i   nums[i]   sum   sum-k   map before        count
        ---------------------------------------------------
        -     -        0      -     {0:1}               0
        0     1        1     -2     {0:1}               0
              map -> {0:1, 1:1}
        1     2        3      0     {0:1,1:1}           1  (subarray [1,2])
              map -> {0:1,1:1,3:1}
        2     3        6      3     {0:1,1:1,3:1}       2  (subarray [3])
        */

        // Array traverse kar rahe hain
        for (int i = 0; i < n; i++)
        {
            // Current element ko add karke prefix sum update
            sum += nums[i];

            // Check karo:
            // kya koi prefix sum pehle tha jo (sum - k) ke barabar ho?
            if (S_map.find(sum - k) != S_map.end())
            {
                // Agar haan, to utni baar valid subarrays milengi
                count += S_map[sum - k];
            }

            // Current prefix sum ko map mein store / increment karo
            S_map[sum]++;
        }

        // Total number of subarrays jinka sum = k
        return count;
    }
};



//leetcode 46 (permutations)
class Solution {
public:
    // Ye function nums array ko in-place modify karke
    // saari permutations generate karta hai
    void printPermute(vector<int>& nums,vector<vector<int>>& allPermute,int n,int idx)
    {
        // Base case:
        // Agar idx == n ho gaya, matlab ek complete permutation ban chuki hai
        if(idx == n)
        {
            allPermute.push_back(nums); // current arrangement store kar lo
            return;
        }

        // idx position par kaunsa element aayega,
        // uske liye idx se n-1 tak ke elements try karte hain
        for(int i = idx; i < n; i++)
        {
            // current element ko idx position par laao
            swap(nums[idx], nums[i]);

            // next position ke liye recursion
            printPermute(nums, allPermute, n, idx + 1);

            // backtracking:
            // swap wapas karo taaki original state restore ho
            swap(nums[i], nums[idx]);
        }
    }

    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> allPermute;
        int n = nums.size();
        int idx = 0;

        // recursion start from index 0
        printPermute(nums, allPermute, n, idx);

        return allPermute;
    }
};
