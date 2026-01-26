#include <iostream>
#include <vector>
using namespace std;

/*
INTUITION (High level):
Inversion = pair (i, j) such that i < j and arr[i] > arr[j]

Brute force O(n^2) hota hai, jo slow hai.
Merge Sort ke saath hum O(n log n) me inversion count kar sakte hain.

Key idea:
Total inversions =
1) Left half ke inversions
2) Right half ke inversions
3) Cross inversions (merge ke time)
*/

// Ye function sirf CROSS inversions count karta hai
// saath hi arr[st..end] ko sorted bhi kar deta hai
int inversion_counter(vector<int>& arr, int st, int end, int mid)
{
    vector<int> temp;
    int i = st;        // pointer for left half
    int j = mid + 1;   // pointer for right half
    int count = 0;

    // Dono halves already sorted hain
    while (i <= mid && j <= end)
    {
        // Agar left element chhota ya equal hai
        // toh inversion nahi banega
        if (arr[i] <= arr[j])
        {
            temp.push_back(arr[i++]);
        }
        else
        {
            // IMPORTANT PART:
            // arr[i] > arr[j] ka matlab:
            // left ke i se mid tak ke SAARE elements
            // arr[j] se bade hain (kyunki left sorted hai)
            count += (mid - i + 1);
            temp.push_back(arr[j++]);
        }
    }

    // Agar left half ke elements bache ho
    while (i <= mid)
    {
        temp.push_back(arr[i++]);
    }

    // Agar right half ke elements bache ho
    while (j <= end)
    {
        temp.push_back(arr[j++]);
    }

    // temp ko wapas original array me copy karna
    for (int k = 0; k < temp.size(); k++)
    {
        arr[st + k] = temp[k];
    }

    return count;
}

// Ye main recursive function hai
int counter(vector<int>& arr, int st, int end)
{
    // Base case: single element → no inversion
    if (st >= end) return 0;

    int mid = st + (end - st) / 2;

    // Left side inversions
    int left_count = counter(arr, st, mid);

    // Right side inversions
    int right_count = counter(arr, mid + 1, end);

    // Cross inversions (merge ke time)
    int cross_inversion = inversion_counter(arr, st, end, mid);

    // Total inversions
    return left_count + right_count + cross_inversion;
}

int main()
{
    vector<int> arr = {3, 5, 6, 3, 7, 8, 9, 4};
    int n = arr.size();

    int ans = counter(arr, 0, n - 1);
    cout << ans;

    return 0;
}
