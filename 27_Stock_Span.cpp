#include <iostream>
#include <stack>
#include <vector>
using namespace std;

/*
Stock Span Problem
------------------
Har day i ke liye span = kitne continuous previous days
(including aaj) tak stock price <= aaj ke price ke.

Approach (Hinglish intuition):
- Ek monotonic decreasing stack use karte hain
- Stack me HUM PRICES NAHI, INDEXES store karte hain
- Stack ka kaam: left side ka nearest GREATER element batana
*/

void stock_span(vector<int>& s, vector<int>& ans)
{
    stack<int> span;          // stack me indexes store honge
    int len = s.size();

    for(int i = 0; i < len; i++)
    {
        // Jab tak stack empty na ho
        // aur current price stack ke top wale index se bada ya equal ho
        // tab tak pop karte jao
        // kyunki wo elements future span me kaam ke nahi rahenge
        while(!span.empty() && s[i] >= s[span.top()])
        {
            span.pop();
        }

        // Agar stack empty ho gayi
        // matlab current price ab tak sabse bada hai
        // to span = i + 1 (day 0 se aaj tak)
        if(span.empty())
            ans.push_back(i + 1);
        else
            // Stack ka top nearest greater element ka index hai
            // span = current index - us greater element ka index
            ans.push_back(i - span.top());

        // Current index ko stack me push kar dete hain
        // taaki future days ke span calculate ho sake
        span.push(i);
    }
}

int main()
{
    vector<int> stocks = {100,80,60,70,60,75,85};
    vector<int> ans;

    stock_span(stocks, ans);

    for(int it : ans)
        cout << it << " ";

    return 0;
}

/*
Time Complexity: O(n)
Har index ek baar push aur ek baar pop hota hai, isliye total linear time.

Space Complexity: O(n)
Worst case me (strictly decreasing prices) stack me saare indexes store ho sakte hain.
*/