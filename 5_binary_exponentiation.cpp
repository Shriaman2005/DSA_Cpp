//Leetcode 50
class Solution {
public:
    double myPow(double x, int n) {

        long bf = n;        // long isliye use kiya kyunki INT_MIN ko -1 se multiply karne par overflow ho sakta hai
        double ans = 1;     // final answer yaha store hoga

        // Agar exponent negative hai, to x^-n = 1 / x^n hota hai.
        // Isliye base ko invert karte hain aur exponent ko positive bana dete hain.
        if (n < 0)
        {
            x = 1 / x;      // base ko invert
            bf = -bf;       // exponent ko positive
        }

        // Binary Exponentiation (Fast Power)
        // Idea:
        // Even exponent: x^n = (x*x)^(n/2)
        // Odd exponent:  x^n = x * (x*x)^(n/2)
        while (bf > 0)
        {
            // Agar current bit 1 hai (odd power case)
            // to answer me current base multiply kar dete hain
            if (bf % 2 == 1)
            {
                ans *= x;
            }

            x *= x;   // base ko square karna (power halve hone ke liye ready)
            bf /= 2;  // exponent ko half karna
        }

        return ans;   // final answer return
    }
};
