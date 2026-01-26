//Leetcode 51(N-Queens)
// TC = O(n!)

class Solution {
public:
    /*
    ===================== INTUITION =====================

    N-Queens problem = har row me 1 queen place karni hai
    such that:
    - same column me 2 queens na ho
    - same diagonal me 2 queens na ho

    Strategy (Backtracking):
    - Row by row queen place karo (row 0 → row n-1)
    - Har row me har column try karo
    - Agar safe hai, queen place karo
    - Aage recursion
    - Agar solution nahi bana, backtrack (queen hatao)

    IMPORTANT OBSERVATION:
    Jab hum row-wise top to bottom ja rahe hain,
    to conflicts SIRF upar wali rows me ho sakte hain,
    neeche wali rows abhi empty hoti hain.
    */

    bool isSafe(vector<string>& board, int row, int col, int n)
    {
        // ------------------ GALTI (PEHLE) ------------------
        // Row check unnecessary hai kyunki current row me
        // abhi koi queen placed hi nahi hoti
        // (row by row place kar rahe hain)
        //
        // for(int i=0;i<n;i++)
        // {
        //     if(board[row][i]=='Q') return false;
        // }
        // ---------------------------------------------------

        // Check 1: Same column (upar ki rows)
        for(int i = 0; i < row; i++)
        {
            if(board[i][col] == 'Q')
                return false;
        }

        // Check 2: Upper-right diagonal
        // row--, col++
        for(int i = row, j = col; i >= 0 && j < n; i--, j++)
        {
            if(board[i][j] == 'Q')
                return false;
        }

        // Check 3: Upper-left diagonal
        // row--, col--
        for(int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        {
            if(board[i][j] == 'Q')
                return false;
        }

        // Agar koi conflict nahi mila
        return true;
    }

    void place(vector<string>& board,
               vector<vector<string>>& ans,
               int row,
               int n)
    {
        // Base case:
        // Agar saari rows me queen place ho gayi
        if(row == n)
        {
            ans.push_back(board); // ek valid board mil gaya
            return;
        }

        // Current row ke har column me try karo
        for(int col = 0; col < n; col++)
        {
            if(isSafe(board, row, col, n))
            {
                // Queen place karo
                board[row][col] = 'Q';

                // Next row ke liye recursion
                place(board, ans, row + 1, n);

                // Backtracking:
                // Agar aage solution nahi bana,
                // to queen hata do
                board[row][col] = '.';
            }
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> ans;

        /*
        ===================== IMPORTANT LINE =====================

        vector<string> board(n, string(n, '.'));

        Breakdown:
        - vector<string> → board ka type
        - n → total rows
        - string(n, '.') → ek row banata hai jisme n columns hain,
                            sab '.' se filled

        Example (n = 4):
        board =
        [
          "....",
          "....",
          "....",
          "...."
        ]

        '.' = empty cell
        'Q' = queen
        */

        vector<string> board(n, string(n, '.'));

        // Row 0 se placement start
        place(board, ans, 0, n);

        return ans;
    }
};
