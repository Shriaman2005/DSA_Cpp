/*
   PROBLEM: Allocate Minimum Number of Pages

   You are given an array 'arr' where arr[i] represents the number of pages 
   in the i-th book. There are 'm' students, and each student must receive 
   a CONTINUOUS sequence of books.

   Goal:
   ---------
   Distribute the books such that the maximum number of pages assigned to 
   any student is minimized.

   Conditions:
   ----------
   1) Each book must be allocated to exactly one student.
   2) Each student must get at least one book.
   3) Books must be allocated in order (no rearranging allowed).

   Return:
   --------
   The minimum possible value of the maximum pages assigned to a student.

   Example:
   --------
   Input:
       arr = [2, 1, 3, 4]
       m = 2

   Possible allocations:
       Student 1 -> [2, 1]   (total = 3)
       Student 2 -> [3, 4]   (total = 7)
       Maximum pages = 7

       Student 1 -> [2, 1, 3]  (total = 6)
       Student 2 -> [4]        (total = 4)
       Maximum pages = 6

   Correct Output:
       6

   Explanation:
       Among all possible allocations, the minimum possible 'maximum pages'
       is 6.
*/


#include <iostream>
#include <vector>
using namespace std;

// -----------------------------------------------------------
// isValid() function:
// Check karta hai ki kya 'mid' pages ki limit me hum books
// ko maximum 'm' students me baant sakte hain ya nahi.
//
// Logic:
// - Har student ko continuous books milni chahiye
// - Agar current_sum + book <= mid, to same student ko de do
// - Nahi to naya student lagao
// - Agar students > m ho gaye, allocation possible nahi
// -----------------------------------------------------------
bool isValid(vector<int> &arr, int m, int n, int mid)
{
    int stu = 1;          // abhi tak kitne students use hue
    int curr_sum = 0;     // current student ke total pages

    for (int i = 0; i < n; i++)
    {
        // Single book hi mid se badi hai to impossible
        if (arr[i] > mid) 
            return false;

        // Agar current student ke pages mid limit me fit ho rahe
        if (curr_sum + arr[i] <= mid)
        {
            curr_sum += arr[i];
        }
        else 
        {
            // Naya student chahiye
            stu++;
            curr_sum = arr[i];
        }
    }

    // Agar required students m se zyada ho gaye
    return stu > m ? false : true;
}

int main()
{
    vector<int> arr = {40,30,10,20};  // pages in books

    int max_sum = 0, ans = -1;
    int m = 2;                    // students
    int n = arr.size();

    // Agar students books se zyada hon to allocation impossible
    if (m > n) 
        return -1;

    // Total pages ka sum nikalna (upper bound)
    for (int i = 0; i < n; i++)
        max_sum += arr[i];

    // -----------------------------------------------------------
    // Binary search on answer space:
    // low  = 0 or max(arr[i]) (optional strict)
    // high = total sum of array
    // -----------------------------------------------------------
    int st = 0, end = max_sum;

    while (st <= end)
    {
        int mid = st + (end - st) / 2; // possible max pages per student

        if (isValid(arr, m, n, mid))
        {   
            ans = mid;        // mid is a valid answer
            end = mid - 1;    // try to minimize further
        }
        else 
        {
            st = mid + 1;     // mid too small, increase limit
        }
    }

    cout << ans;   // minimum possible maximum pages
    return 0;
}
