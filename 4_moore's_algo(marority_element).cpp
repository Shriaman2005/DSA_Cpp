/*Quick revision notes (pattern yaad rakhne ke liye):

Pattern: > n/k frequency waale elements dhoondne ho toh k-1 candidate slots chahiye hote (counting argument: k elements each >n/k → sum >n, impossible).

n/2 → 1 candidate (Majority Element I)
n/3 → 2 candidates (ye wala)
n/4 → 3 candidates


Do passes kyu:

Pass 1 = candidates dhoondo (voting/cancellation logic)
Pass 2 = un candidates ki real frequency verify karo (kyunki pass 1 ka count trustworthy nahi hai)


Complexity: O(n) time, O(1) space — dono passes O(n) hain, extra space sirf 4 variables.
*/

// Leetcode 169 (MAJORITY ELEMENT)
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

// Leetcode 229 (MAJORITY ELEMENT 2)
class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
        int n = nums.size();

        // Do candidate slots rakhte hain kyunki n/3 se zyada
        // baar aane wale max 2 hi distinct elements ho sakte hain
        // (proof: 3 elements each >n/3 => total >n, contradiction)
        int element1 = 0, element2 = 0;
        int count1 = 0, count2 = 0;

        // ---------- PASS 1: Candidates dhoondo (Boyer-Moore Voting) ----------
        for (int num : nums) {

            // Agar slot1 khaali hai (count1==0) aur ye number
            // element2 ke equal nahi hai, toh slot1 claim kar lo
            if (count1 == 0 && element2 != num) {
                element1 = num;
                count1 = 1;
            }
            // Warna agar slot2 khaali hai aur element1 ke equal nahi
            else if (count2 == 0 && element1 != num) {
                element2 = num;
                count2 = 1;
            }
            // Agar current number pehle candidate se match karta hai
            else if (num == element1) {
                count1++;
            }
            // Agar current number dusre candidate se match karta hai
            else if (num == element2) {
                count2++;
            }
            // Na element1 se match, na element2 se
            // => ye ek "vote against both" hai, dono ka count ghatao
            else {
                count1--;
                count2--;
            }
        }

        // ---------- PASS 2: Candidates ko verify karo ----------
        // NOTE: Pass 1 ke count1/count2 sirf voting counters the,
        // actual frequency nahi. Isliye fresh se real count nikaalo.
        count1 = 0;
        count2 = 0;
        for (int num : nums) {
            if (num == element1) count1++;
            else if (num == element2) count2++;
        }

        // ---------- Result banao ----------
        // Sirf wahi candidates final answer mein jaayenge
        // jinki ACTUAL frequency > n/3 ho
        vector<int> result;
        if (count1 > n / 3) result.push_back(element1);
        if (count2 > n / 3) result.push_back(element2);

        return result;
    }
};