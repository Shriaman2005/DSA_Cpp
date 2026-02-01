#include <iostream>
#include <vector>
#include <stack>
using namespace std;

/*
==================== CELEBRITY PROBLEM ====================

Celebrity conditions:
1) Celebrity kisi ko nahi jaanta  -> row me sab 0
2) Sab celebrity ko jaante hain   -> column me sab 1 (except diagonal)

Matrix m[a][b] = 1  => a knows b
Matrix m[a][b] = 0  => a does NOT know b
*/

/*---------------------------------------------------------
 METHOD 1: TWO POINTER APPROACH (Best / O(1) Space)
----------------------------------------------------------*/
int celebrityTwoPointer(vector<vector<int>>& m) {
    int n = m.size();
    int i = 0, j = n - 1;

    // Step 1: Elimination phase
    // Har comparison me ek banda eliminate hota hai
    while (i < j) {
        if (m[i][j] == 1) {
            // i, j ko jaanta hai → i celebrity nahi ho sakta
            i++;
        } else {
            // i, j ko nahi jaanta → j celebrity nahi ho sakta
            j--;
        }
    }

    // Step 2: Verification phase
    // i possible celebrity hai, ab check karo
    for (int k = 0; k < n; k++) {
        if (k == i) continue;

        // Agar i kisi ko jaanta ho OR koi i ko na jaanta ho → invalid
        if (m[i][k] != 0 || m[k][i] != 1)
            return -1;
    }

    return i; // celebrity index
}

/*---------------------------------------------------------
 METHOD 2: STACK APPROACH (Concept clarity / O(n) Space)
----------------------------------------------------------*/
int celebrityStack(vector<vector<int>>& m) {
    int n = m.size();
    stack<int> st;

    // Step 1: Sabko stack me daal do
    for (int i = 0; i < n; i++) {
        st.push(i);
    }

    // Step 2: Pairwise elimination
    while (st.size() > 1) {
        int a = st.top(); st.pop();
        int b = st.top(); st.pop();

        if (m[a][b] == 1) {
            // a, b ko jaanta hai → a celebrity nahi
            st.push(b);
        } else {
            // a, b ko nahi jaanta → b celebrity nahi
            st.push(a);
        }
    }

    // Step 3: Potential celebrity
    int cand = st.top();

    // Step 4: Verification
    for (int i = 0; i < n; i++) {
        if (i == cand) continue;

        if (m[cand][i] != 0 || m[i][cand] != 1)
            return -1;
    }

    return cand;
}

/*---------------------------------------------------------
 MAIN
----------------------------------------------------------*/
int main() {
    vector<vector<int>> m = {
        {0,1,0},
        {0,0,0},
        {0,1,0}
    };

    cout << "Two Pointer Celebrity: " << celebrityTwoPointer(m) << endl;
    cout << "Stack Celebrity: " << celebrityStack(m) << endl;

    return 0;
}

/*
==================== QUICK REVISION ====================

Two Pointer:
- Space O(1)
- Interview preferred
- Direct elimination using m[i][j]

Stack:
- Space O(n)
- Conceptually clear
- Pairwise elimination

Dono ka core logic SAME hai:
"Har step me ek non-celebrity eliminate karo"
*/
