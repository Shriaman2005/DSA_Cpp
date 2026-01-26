// To find = number of possible ways (Rat in a Maze)
// Intuition: Recursion + Backtracking
#include <iostream>
#include <vector>
using namespace std;

/*
INTUITION (High level):
----------------------
Hum ek rat ko maze ke (0,0) se (n-1,n-1) tak le jana chahte hain.
Rat 4 directions me move kar sakta hai: Up, Down, Left, Right.

Recursion:
- Har cell se hum try karte hain ki aage kaunsa valid move possible hai.
- Har recursive call ek "decision" represent karti hai.

Backtracking:
- Jab hum kisi cell par aate hain, use temporarily visited mark kar dete hain.
- Jab us path se solution nahi milta (ya mil jaata hai), to wapas jaate waqt
  cell ko unmark kar dete hain.
- Isse hum dusre possible paths explore kar paate hain.
*/

void check(vector<vector<int>>& maze,vector<string>& ans,string path,int row,int col)
{
    int n = maze.size();

    // Base Case 1: Invalid position
    // - maze ke bahar chale gaye
    // - blocked cell (0)
    // - already visited cell (-1)
    if (row < 0 || col < 0 || row >= n || col >= n ||
        maze[row][col] == 0 || maze[row][col] == -1)
        return;

    // Base Case 2: Destination reached
    // Jab rat last cell (n-1, n-1) par pahunch jaye
    if (row == n - 1 && col == n - 1)
    {
        ans.push_back(path); // current path ek valid answer hai
        return;
    }

    // Step 1: Mark current cell as visited
    // -1 ka matlab: is path me already use ho chuki hai
    maze[row][col] = -1;

    // Step 2: Explore all possible directions (Recursion)
    // Har direction ek recursive decision hai

    // Up
    check(maze, ans, path + "U", row - 1, col);

    // Down
    check(maze, ans, path + "D", row + 1, col);

    // Left
    check(maze, ans, path + "L", row, col - 1);

    // Right
    check(maze, ans, path + "R", row, col + 1);

    // Step 3: Backtracking
    // Wapas jaate waqt cell ko original state me restore kar dete hain
    // Taaki dusre paths is cell ko use kar sakein
    maze[row][col] = 1;
}

vector<string> finder(vector<vector<int>>& maze)
{
    vector<string> ans;
    string path = "";

    // Recursion start from top-left corner (0,0)
    check(maze, ans, path, 0, 0);

    return ans;
}

int main()
{
    vector<vector<int>> maze = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };

    vector<string> ans = finder(maze);

    // Print all possible paths
    for (string i : ans)
    {
        cout << i << endl;
    }

    return 0;
}

/*
SUMMARY:
--------
- Recursion: har cell se aage ke moves try karta hai
- Backtracking: galat path ya complete path ke baad undo karta hai
- Time Complexity: O(4^(n*n)) worst case (theoretical)
- Space Complexity: O(n*n) recursion stack + path storage

Ye classic backtracking problem hai jo DFS jaisa behave karta hai.
*/

/*
NOTE: Alternative approach using `mark` (visited) matrix
--------------------------------------------------------

Tumhara pehla approach:
-----------------------
vector<vector<bool>> mark(n, vector<bool>(n, false));

Is approach me:
- Maze ko modify nahi karte
- Ek separate `mark` matrix use hoti hai jo batati hai
  kaunsa cell current path me already visited hai

Logic same rehta hai:
---------------------
1. Agar cell invalid / blocked / already visited ho → return
2. Destination par pahunch gaye → path store
3. mark[row][col] = true
4. 4 directions me recursion
5. mark[row][col] = false (backtracking)

Example intuition:
------------------
- `maze` = actual structure (0/1)
- `mark` = current path ka memory
- Jab recursion wapas aati hai, hum `mark` ko undo kar dete hain

Why it is APPLICABLE:
--------------------
✔️ Readable code
✔️ Maze data safe rehta hai
✔️ Interview-friendly explanation

Why it is NOT SPACE optimal:
----------------------------
- Extra O(n*n) space lagti hai `mark` matrix ke liye
- Recursion stack already O(n*n) le raha hota hai
- Total space ≈ O(n*n) + O(n*n)

Current approach (using -1):
----------------------------
- Maze ko hi visited mark kar rahe hain
- Extra matrix ki zarurat nahi
- Space optimized solution

Comparison summary:
-------------------
mark[][] approach:
- Space: O(n*n) extra
- Maze modify nahi hota
- Easy to understand

-1 marking approach:
- Space: O(1) extra (ignoring recursion stack)
- Maze temporarily modify hota hai
- More efficient

Conclusion:
-----------
Dono approaches logically correct hain.
mark[][] approach beginners ke liye clear hai,
lekin in-place (-1) approach space-wise better hai
aur competitive programming me preferred hoti hai.
*/
