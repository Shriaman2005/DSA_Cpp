/*
    PROBLEM: Aggressive Cows (Maximize Minimum Distance)

    You are given 'n' stalls positioned along a straight line.
    The positions of the stalls are given in an array 'arr'.

    You have 'c' cows, and you want to place these cows in the stalls
    such that:
        - No two cows are placed in the same stall.
        - The distance between any two cows is as large as possible.

    GOAL:
    -----
    Find the **maximum possible minimum distance** between any two cows.

    CONDITIONS:
    -----------
    - A cow must be placed in one of the stalls.
    - Once placed, cows must occupy stalls, but order of stalls cannot be changed.
    - Greedy placement is used to test feasibility.
    - Binary Search is used on the answer (the distance).

    EXAMPLE:
    --------
    Input:
        arr = [1, 2, 8, 4, 9]
        c = 3

    Sorted stalls = [1, 2, 4, 8, 9]

    One possible placement:
        Cow 1 -> stall 1
        Cow 2 -> stall 4
        Cow 3 -> stall 8
        Minimum distance = 3

    Maximum minimum distance achievable = 3

    Output:
        3
*/


#include <iostream>
#include <algorithm> // Array Sort() use karne ke liye
#include <vector>
using namespace std;

// -----------------------------------------------------------
// isValid()
// Check karta hai ki kya hum 'c' cows ko stalls me aise rakh
// sakte hain ki unke beech ka minimum distance ≥ mid ho.
//
// Logic (Greedy):
// - Pehli cow ko first stall me rakh do
// - Har next stall pe check karo:
//      agar arr[i] - lastStall >= mid
//          → yaha cow rakh do
// - Agar cows ki count 'c' tak pahunch gayi,
//          → mid feasible distance hai
// -----------------------------------------------------------
bool isValid(vector<int> arr, int mid, int n, int c)
{
    int lastStall = arr[0];   // jaha last cow rakhi thi
    int cows = 1;             // pehli cow already placed

    for (int i = 1; i < n; i++)
    {
        // Agar current stall aur last wale ka distance ≥ mid
        if (arr[i] - lastStall >= mid)
        {
            lastStall = arr[i];   // yaha cow rakh do
            cows++;               // cow count badhao
        }

        // Agar required cows place ho gayi → return true
        if (cows == c) 
            return true;
    }

    return false;   // nahi ho paya
}

// -----------------------------------------------------------
// MinDistance()
// Binary Search on Answer approach
//
// Aim: Maximum of minimum distance find karna
//
// low  = 1
// high = last_stall - first_stall
//
// mid = possible distance
// check is mid feasible?
//     yes → answer store + distance badhao
//     no  → distance kam karo
// -----------------------------------------------------------
int MinDistance(vector<int> arr, int c, int n)
{
    sort(arr.begin(), arr.end());   // stalls ko sort karna mandatory

    int st = 1;                     // minimum possible distance
    int end = arr[n - 1] - arr[0];  // maximum possible distance
    int ans = -1;

    while (st <= end)
    {
        int mid = st + (end - st) / 2;

        // mid feasible hai kya?
        if (isValid(arr, mid, n, c))
        {
            ans = mid;        // mid ek valid answer ho sakta
            st = mid + 1;     // try to maximize distance
        }
        else 
        {
            end = mid - 1;    // mid too large, reduce karo
        }
    }

    return ans;
}

int main()
{
    vector<int> arr = {1, 2, 8, 4, 9};
    int c = 3;                 // cows
    int n = arr.size();        // stalls count

    cout << MinDistance(arr, c, n);   // max possible minimum distance

    return 0;
}
