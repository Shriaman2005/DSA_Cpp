// leetcode 88
class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {

        // pt1 → nums1 ke last valid element ka index
        // pt2 → nums2 ke last element ka index
        // end → nums1 ke last total position ka index (m + n - 1)
        int pt1 = m - 1, pt2 = n - 1, end = m + n - 1;
        
        // Dono arrays ko end se compare karte hue merge karte hain
        // Peeche se isliye taaki nums1 ke existing elements overwrite na ho
        while (pt1 >= 0 && pt2 >= 0)
        {
            // Agar nums1 ka element bada ya equal hai
            if (nums1[pt1] >= nums2[pt2])
            {
                nums1[end--] = nums1[pt1--];  
            }
            else
            {
                // Agar nums2 ka element bada hai
                nums1[end--] = nums2[pt2--];
            }
        }

        // Agar nums2 ke elements abhi bhi bache hain,
        // to unko direct nums1 me copy kar do
        // (nums1 ke bache elements already correct position pe honge)
        while (pt2 >= 0)
        {
            nums1[end--] = nums2[pt2--];
        }
    }
};
