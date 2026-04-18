// Leetcode 852
class Solution {
public:
    int peakIndexInMountainArray(vector<int>& arr) {

        int ans = 0;
        int st = 0;
        int end = arr.size() - 1;

        // Binary Search on "Mountain Array"
        // ---------------------------------
        // Mountain array me peak wo index hota hai jaha:
        // arr[mid] > arr[mid+1]
        // Iska matlab mid descending side par hai → peak left side ya mid par ho sakta.
        // Nahi toh mid ascending side par hai → peak right side me hoga.

        while (st <= end)
        {
            int mid = st + (end - st) / 2;

            // Agar mid ka element next se bada hai,
            // to mid descending part me hai → peak left me ho sakti hai
            if (arr[mid] > arr[mid + 1])
            {
                ans = mid;       // mid potential peak
                end = mid - 1;   // left side search
            }
            else
            {
                // mid ascending part me hai → peak right me
                st = mid + 1;
            }
        }

        return ans;   // final peak index
    }
};

//Leetcode 81 / Search in Rotated Sorted Array II.
class Solution {
public:
    bool search(vector<int>& nums, int t) {
        int st = 0, end = nums.size() - 1;

        while (st <= end)
        {   
            int mid = st + (end - st) / 2;

            // agar mid pe hi target mil gaya
            if (nums[mid] == t) return true;

            // case: duplicates → kuch samajh nahi aa raha kaunsa part sorted hai
            // isliye safely range shrink kar do
            else if (nums[st] == nums[mid] && nums[mid] == nums[end])
            {
                st++;
                end--;
            }

            // case: left half sorted hai
            else if (nums[st] <= nums[mid])
            {
                // check karo target left range me aata hai ya nahi
                if (t >= nums[st] && t < nums[mid])
                    end = mid - 1;   // left me search karo
                else
                    st = mid + 1;   // right me jao
            }

            // case: right half sorted hai
            else
            {
                // check karo target right range me hai ya nahi
                if (t > nums[mid] && t <= nums[end])
                    st = mid + 1;   // right me search
                else
                    end = mid - 1; // left me jao
            }
        }

        // agar pura search kar liya aur nahi mila
        return false;
    }
};
