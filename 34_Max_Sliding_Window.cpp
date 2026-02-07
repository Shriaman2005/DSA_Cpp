/*
Deque me sirf wahi indices rakhte hain jo future windows me maximum banne ke candidate ho sakte hain;
jo bhi element chhota ya out-of-window ho jaata hai, use turant hata dete hain.
*/


class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        vector<int> ans;          // final answer store karega (har window ka max)
        deque<int> q;             // deque me HUM VALUES NAHI, INDICES store kar rahe hain

        // =========================
        // STEP 1: First window (0 to k-1)
        // =========================
        for(int i = 0; i < k; i++) {
            // Jab tak deque ke peeche ka element
            // current element se chhota ya equal hai,
            // usko hata do
            //
            // Intuition:
            // Agar nums[i] bada hai, to peeche ke chhote elements
            // future me kabhi max nahi ban sakte
            while(!q.empty() && nums[q.back()] <= nums[i]) {
                q.pop_back();
            }

            // Current index ko deque me daal do
            q.push_back(i);
        }

        // =========================
        // STEP 2: Sliding the window
        // =========================
        for(int i = k; i < nums.size(); i++) {

            // Deque ka front hamesha current window ka MAX hota hai
            ans.push_back(nums[q.front()]);

            // Window ka left boundary = i - k
            // Agar front index window ke bahar chala gaya
            // to usko hata do
            //
            // Intuition:
            // Jo element window ka part hi nahi hai,
            // wo max bhi nahi ho sakta
            while(!q.empty() && q.front() <= i - k) {
                q.pop_front();
            }

            // Phir se same rule:
            // current element agar bada hai,
            // to peeche ke saare chhote elements useless
            while(!q.empty() && nums[q.back()] <= nums[i]) {
                q.pop_back();
            }

            // Current index ko deque me daal do
            q.push_back(i);
        }

        // =========================
        // STEP 3: Last window ka max
        // =========================
        ans.push_back(nums[q.front()]);

        return ans;
    }
};
