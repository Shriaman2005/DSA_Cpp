class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        
        vector<int> ans;              // Final answer store karega
        stack<int> list;              // Monotonic stack (next greater ke liye)
        unordered_map<int,int> m;     // nums2 ke har element ka next greater store karega

        // nums2 ko right se left traverse kar rahe hain
        for(int i = nums2.size() - 1; i >= 0; i--)
        {
            // Jab tak stack empty nahi hoti aur
            // top element current element se chhota ya equal hai
            // tab tak pop karo (kyunki next greater nahi ho sakta)
            while(!list.empty() && list.top() <= nums2[i])
            {
                list.pop();
            }

            // Agar stack empty ho gayi
            // matlab right side me koi greater element nahi hai
            if(list.empty())
            {
                m[nums2[i]] = -1;
            }
            else
            {
                // Stack ka top hi next greater element hoga
                m[nums2[i]] = list.top();
            }

            // Current element ko stack me push karo
            // taaki left side ke elements ke liye use ho sake
            list.push(nums2[i]);
        }

        // Ab nums1 ke liye answer banao
        // kyunki nums1 ke elements nums2 me exist karte hain
        for(int i = 0; i < nums1.size(); i++)
        {
            ans.push_back(m[nums1[i]]);
        }

        return ans;
    }
};
/*
TC:
nums2 traversal + stack ops → O(n)
nums1 traversal → O(m)
Overall: O(n + m)
SC:
Stack + map → O(n)
*/


// NEXT GREATER ELEMENT 2(LC-503)
class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();

        // =========================
        // MAIN METHOD: i % n METHOD
        // =========================

        // ans[i] -> next greater element of nums[i]
        vector<int> ans(n, -1);

        // Stack stores indices (monotonic decreasing stack)
        stack<int> s;

        /*
        IDEA:
        - Circular array ko 2*n times traverse karte hain
        - Real index = j % n
        - j >= n  -> stack prepare hota hai (no answer write)
        - j < n   -> actual answers fill hote hain
        */

        for (int j = 2 * n - 1; j >= 0; j--) {

            // Jab tak stack ka top current element se chhota ya equal hai
            // pop karte jao (next greater dhundhne ke liye)
            while (!s.empty() && nums[s.top()] <= nums[j % n]) {
                s.pop();
            }

            // Sirf original array ke indices ke liye answer store karo
            if (j < n) {
                if (s.empty())
                    ans[j] = -1;          // koi greater element nahi mila
                else
                    ans[j] = nums[s.top()]; // stack ka top hi next greater hai
            }

            // Current index ko stack me push karo (mod index)
            s.push(j % n);
        }

        return ans;
    }
};


/*
====================================================
ALTERNATIVE METHOD: ARRAY DUPLICATION METHOD (NOTES)
====================================================

NOTE:
- Ye method samajhne ke liye hai
- Interview / contest me usually i % n method prefer hota hai
- Ye input array ko modify karta hai
- Kaam kare ya na kare, concept yaad rakhne ke liye likha hai

----------------------------------------------------
STEPS:
1) nums ko physically duplicate karo (size = 2*n)
2) Normal Next Greater Element (non-circular) logic lagao
3) Answer sirf first n indices ke liye lo
----------------------------------------------------

Pseudo / Reference Code:
*/

vector<int> nextGreaterElements_DuplicateMethod(vector<int>& nums) {
    int n = nums.size();

    // Step 1: array duplicate karna
    for (int i = 0; i < n; i++) {
        nums.push_back(nums[i]);
    }

    // Ab nums ka size = 2*n
    vector<int> tempAns(2 * n, -1);
    stack<int> st;

    // Step 2: normal NGE from right to left
    for (int i = 2 * n - 1; i >= 0; i--) {
        while (!st.empty() && nums[st.top()] <= nums[i]) {
            st.pop();
        }

        if (!st.empty())
            tempAns[i] = nums[st.top()];
        else
            tempAns[i] = -1;

        st.push(i);
    }

    // Step 3: sirf first n answers return karo
    vector<int> ans(n);
    for (int i = 0; i < n; i++) {
        ans[i] = tempAns[i];
    }

    return ans;
}

/*
SUMMARY (REVISION NOTE):

1) Best Method:
   - 2*n traversal
   - index = i % n
   - answer only when i < n

2) Alternative Method:
   - Array duplicate karo
   - Normal NGE lagao
   - First n answers lo

Golden Line:
"Circular array = 2n loop + i % n + answer only for original indices"
*/
