//Leetcode 37 (Sudoku)

class Solution {
public:
    // Check function: ye verify karta hai ki character `t`
    // given (row, col) par safely place ho sakta hai ya nahi
    bool check(vector<vector<char>>& board,int row, int col,char t)
    {
        // 1️⃣ Row check:
        // Same row me agar t already exist karta hai → invalid
        for(int i=0;i<9;i++)
        {
            if(board[row][i]==t) return false;
        }
    
        // 2️⃣ Column check:
        // Same column me agar t already exist karta hai → invalid
        for(int i=0;i<9;i++)
        {
            if(board[i][col]==t) return false;
        }

        // 3️⃣ 3x3 subgrid check:
        // (row/3)*3 and (col/3)*3 se top-left corner milta hai
        int a = (row/3)*3;
        int b = (col/3)*3;

        // Pure 3x3 box scan kar rahe hain
        for(int i=a;i<a+3;i++)
        {
            for(int j=b;j<b+3;j++)
            {
                if(board[i][j]==t) return false;
            }
        }
        // Agar kahin conflict nahi mila → safe placement
        return true;
    }

    // Sudoku solver using backtracking
    bool sudoku(vector<vector<char>>& board,int row,int col)
    {
        // Next cell calculate kar rahe hain (left to right traversal)
        int next_row=row,next_col=col+1;

        // Column overflow hua → next row start karo
        if(next_col==9)
        {
            next_row++;
            next_col = 0;
        }

        // Base case:
        // Agar row 9 ho gayi, matlab pura board fill ho chuka hai
        if(next_row==9) return true;

        // Agar current cell already filled hai,
        // to seedha next cell par move karo
        if(board[row][col]!='.')
            return sudoku(board,next_row,next_col);
        
        // Try kar rahe hain '1' se '9' tak har possibility
        for(char i='1';i<='9';i++)
        {
            // Agar i safely place ho sakta hai
            if(check(board,row,col,i))
            {
                // Choice: number place karo
                board[row][col]=i;

                // Explore: next cells solve karo
                if(sudoku(board,next_row,next_col)){
                    return true; // solution mil gaya
                }

                // Undo (backtracking):
                // agar solution nahi mila to cell reset karo
                board[row][col]='.';
            }
        }

        // Agar koi bhi number fit nahi hua
        return false;        
    }

    // Driver function
    void solveSudoku(vector<vector<char>>& board) {
        // Backtracking start from top-left cell
        sudoku(board,0,0);
    }
};
