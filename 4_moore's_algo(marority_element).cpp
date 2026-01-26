// Leetcode 169
class Solution {
public:
    int majorityElement(vector<int>& nums) {

        int count = 0;     // majority candidate ka vote balance
        int result = 0;    // possible majority element
        int len = nums.size();

        for (int i = 0; i < len; i++)
        {
            // Agar count 0 ho gaya hai, iska matlab previous candidate cancel ho chuka.
            // Ab naya candidate set karte hain.
            if (count == 0) {
                result = nums[i];
            }

            // Agar current element candidate jaisa hai -> vote ++
            if (result == nums[i]) {
                count++;
            }
            else {
                // Agar alag hai -> vote cancel (--)
                count--;
            }
        }

        // Moore's Voting ka rule:
        // End me 'result' majority candidate hota hai (verification alag pass me hoti hai).
        return result;
    }
};
