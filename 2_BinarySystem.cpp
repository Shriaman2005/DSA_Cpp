#include <iostream>
using namespace std;

/*
    WHAT DOES THIS CODE DO?
    --------------------------------
    1) Pehle function decimal number ko binary me convert karta hai.
    2) Doosra function binary number ko decimal me convert karta hai.
    3) Main function user se n leta hai aur 1 se n tak sab numbers ko binary me print karta hai.
*/

/*
    INTUITION (Revision ke time helpful)
    ------------------------------------
    DECIMAL TO BINARY:
    - Number ko 2 se divide karte jao.
    - Remainder (0 ya 1) ko binary ke digits banao.
    - Pehle remainder least significant bit hota hai.
    - Power of 10 se multiply karke number form karo (string nahi use kiya).

    BINARY TO DECIMAL:
    - Binary number ko 1 digit (0 ya 1) se process karo.
    - Har digit ko uske power-of-2 se multiply karo.
    - Power har step pe 2 times ho jaata hai.
    - Ye wahi logic hai jaise normal positional system ka hota hai.
*/

// Decimal to Binary
int Decimal_to_Binary(int n)
{
    int result = 0;   // final binary number
    int power = 1;    // 1, 10, 100... (binary digit place)

    while (n > 0)
    {
        int remainder = n % 2;        // current bit (0 ya 1)
        result += remainder * power;  // bit ko uske place par add kar do
        n /= 2;                       // number ko aage divide karte chalo
        power *= 10;                  // next place (units → tens → hundreds)
    }
    return result;
}

// Binary to Decimal
int Binary_to_Decimal(int n)
{
    int result = 0;   // final decimal number
    int power = 1;    // 1,2,4,8... (powers of 2)

    while (n > 0)
    {
        int bit = n % 10;          // binary ka last digit (0 ya 1)
        n /= 10;                    // number ko reduce karo
        result += bit * power;      // bit * power of 2 add hota hai
        power *= 2;                 // next power (1→2→4→8...)
    }
    
    return result;
}

int main()
{
    int n;
    cout << "Enter n: ";
    cin >> n;

    for (int i = 1; i <= n; i++)
    {
        cout << Decimal_to_Binary(i) << endl;
    }
}
