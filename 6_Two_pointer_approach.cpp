//Leetcode 11
class Solution {
public:
    int maxArea(vector<int>& height) {

        int width = 0, main_height = 0;
        int len = height.size();
        int area = 0, newarea = 0;
        int lp = 0, rp = len - 1;   // two pointers: left & right end

        // Two Pointer Technique for "Container With Most Water"
        // ------------------------------------------------------
        // Intuition:
        // Area = min(height[left], height[right]) * (right - left)
        // Large width se start karte hain, phir jis side ki height chhoti ho,
        // us pointer ko move kar dete hain, kyunki height hi limiting factor hoti hai.
        // Width ko kam karna padta hai, isliye height improve karne ki koshish karte hain.

        while (lp < rp)
        {
            int lw = height[lp];    // left wall height
            int rw = height[rp];    // right wall height

            width = rp - lp;        // distance between walls
            main_height = min(lw, rw);     // water fill height decides by smaller wall

            newarea = main_height * width; // current container area
            area = max(area, newarea);     // update max area found so far

            // Move the pointer with smaller height
            // Kyunki smaller height ki wajah se area limit ho raha hai.
            lw < rw ? lp++ : rp--;
        }

        return area;
    }
};
