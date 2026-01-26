#include <iostream>
#include <vector>
using namespace std;

bool isSorted(vector<int>& arr,int n);
int BinSearch(vector<int>& arr, int i,int j,int tar);

int main()
{
    vector<int> arr1 = {0,2,4,5,6,8,10,23,46,56,100,246,346,600,687};
    vector<int> arr2 = {1,4,2,64,78,455};
    int n1 = arr1.size()-1; 
    int n2 = arr2.size()-1; 
    
    
    if(isSorted(arr1,n1)==false)
    {
        cout<< "Unsorted Array" <<endl;
        return 0;
    } 
    int tar = 246,x = BinSearch(arr1,0,n1,tar);
    if(x==-1) cout<< "Not Found "<<endl;
    else cout<< "The position of " <<tar<<" in array one is "<<x<<endl;
    return 0;
}



bool isSorted(vector<int>& arr,int n)
{
    if (n<=1)
    {
        return true;
    }
    else if (arr[n-1]<=arr[n])
    {
        return isSorted(arr,n-1);
    }
    else
    {
        return false;
    }
}

int BinSearch(vector<int>& arr, int i,int j,int tar)
{   
    if(i>j) return -1;
    
    int mid = i + (j-i)/2;

    if(arr[mid]==tar) return mid;

    else if (arr[mid]>tar)
    {
        return BinSearch(arr,i,mid-1,tar);
    }
    else return BinSearch(arr,mid+1,j,tar);
}



//Leetcode 78 (Subsets)

/*
Intuition:-

1. Har element ke paas 2 choices hoti hain:
include ya exclude

2. Recursion ek decision tree banata hai

3. Jab end tak pahuchte ho → ek valid subset mil jata hai

4. push_back(ans) us waqt ka copy store karta hai (reference nahi)
*/

class Solution {
public:
    // nums  → original array
    // ans   → current subset (jo ban raha hai)
    // i     → current index (decision point)
    // allSubsets → saare subsets store karne ke liye
    void PowerSet(vector<int>& nums, vector<int>& ans, int i,  vector<vector<int>>& allSubsets)
    {
        // Base case:
        // Jab i last index se aage chala gaya,
        // matlab ek complete subset ban chuka hai
        if (i == nums.size())
        {
            // ans ka CURRENT snapshot copy ho kar
            // allSubsets ke andar store ho jaata hai
            allSubsets.push_back(ans);
            return;
        }

        // 🔹 Choice 1: nums[i] ko subset me include karo
        ans.push_back(nums[i]);

        // Next index ke liye recursion
        PowerSet(nums, ans, i + 1, allSubsets);

        // 🔹 Backtracking:
        // include karne ke baad undo karo
        ans.pop_back();

        // 🔹 Choice 2: nums[i] ko subset me include mat karo
        PowerSet(nums, ans, i + 1, allSubsets);
    }

    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> allSubsets; // final answer
        vector<int> ans;                // ek temporary subset

        // Recursion start from index 0
        PowerSet(nums, ans, 0, allSubsets);

        return allSubsets;
    }
};



//leetcode 39 (Combination Sum)
class Solution {
public:
    void finder(vector<int>& candi, vector<vector<int>>& allcom, vector<int>& com, int t, int i)
    {
        // ❌ Invalid states:
        // 1. target negative ho gaya → path invalid
        // 2. i array ke bahar chala gaya → aur elements nahi bache
        if(t < 0 || i == candi.size()) return;

        // ✅ Valid combination mil gaya
        // Jaise hi target 0 ho, current combination answer hai
        if(t == 0)
        {
            allcom.push_back(com);
            return;
        } 

        // ---------- Choice 1: PICK ----------
        // Current element choose karo
        com.push_back(candi[i]);

        // Same index pass kar rahe hain kyunki
        // Combination Sum me same element reuse allowed hai
        finder(candi, allcom, com, t - candi[i], i);

        // Backtrack:
        // Jo element pick kiya tha, usse hata do
        // taaki next choice clean state se ho
        com.pop_back();

        // ---------- Choice 2: SKIP ----------
        // Current element skip karo
        // Target same rahega, index aage badhega
        finder(candi, allcom, com, t, i + 1);
    }

    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> allcom;  // final answers
        vector<int> com;             // current combination

        // recursion start: index 0 se, full target ke saath
        finder(candidates, allcom, com, target, 0);

        return allcom;
    }
};



//Leetcode 131(Palindrome Partitioning)
/*
Intuition-
1. Prefix choose karo
2. Agar prefix palindrome ho → path me add
3. Baaki string par recursion
4. Return aate waqt pop (backtracking)
*/

class Solution {
public:
    // Function to check if a string is palindrome or not
    // Logic: string ko reverse karke original se compare kar do
    bool isPalin(string s)
    {
        string rev = s;
        reverse(rev.begin(), rev.end());
        return s == rev;
    }

    // Recursive function jo palindrome partitions generate karta hai
    // s      -> remaining string jiska partition banana hai
    // allpart-> final answer (saare valid partitions)
    // part   -> current partition path (jo abhi tak ban chuka hai)
    void partfinder(string s, vector<vector<string>>& allpart, vector<string>& part)
    {
        // Base case:
        // Agar string khatam ho gayi, matlab ek valid partition mil gaya
        if (s.size() == 0)
        {
            allpart.push_back(part); // current path ko answer me store karo
            return;
        }

        // Har possible prefix try kar rahe hain
        for (int i = 0; i < s.size(); i++)
        {
            // Prefix substring: index 0 se i tak
            // i+1 isliye kyunki substr length hoti hai
            string s1 = s.substr(0, i + 1);

            // Agar prefix palindrome hai tabhi aage badhenge
            if (isPalin(s1))
            {
                // Choice: palindrome prefix ko path me add karo
                part.push_back(s1);

                // Recursion: remaining suffix (i+1 se end tak) par kaam karo
                partfinder(s.substr(i + 1), allpart, part);

                // Backtracking:
                // Last added string hata do taaki next choice try ho sake
                part.pop_back();
            }
        }
    }

    vector<vector<string>> partition(string s) {
        vector<vector<string>> allpart; // saare palindrome partitions
        vector<string> part;            // current partition path

        // DFS + Backtracking start
        partfinder(s, allpart, part);

        return allpart;
    }
};
