// Leetcode 53
// Kadane's Algorithm: Maximum Subarray Sum
// ----------------------------------------------------
// Intuition:
// We keep a running sum (current_sum). As long as it stays
// positive, it helps in building a larger subarray.
// If current_sum becomes negative, we reset it to zero because
// a negative prefix will only reduce any future sum.

// Why this works:
// Positive momentum continue hota hai.
// Negative ho jaaye toh drop karke fresh start.

class Solution {
public:
    int maxSubArray(vector<int>& nums) {

        int current_sum = 0;       // running sum of current subarray
        int max_sum = INT_MIN;     // best (maximum) sum found so far

        for (int val : nums)
        {
            current_sum += val;            // add current element to running sum

            max_sum = max(max_sum, current_sum);   // update global max if needed

            if (current_sum < 0) {
                // Negative sum doesn't help future subarrays.
                // Reset to start a fresh subarray from next element.
                current_sum = 0;
            }
        }

        return max_sum;   // final maximum subarray sum
    }
};
