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
