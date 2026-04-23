#include <iostream>
#include <string>
using namespace std;

int main()
{
    //EXAMPLE FOR CHAR 
    char n[] = "Aman Shrivastava";
    cout << "Enter char array:- "; //input lene pe ye overwrite kardeta hai
    cin.getline(n,10);
    
    for(char ite: n)
    {
        cout<< ite << " ";
    }
    cout<< endl;
    
    //EXAMPLE FOR STRING
    string intro;
    cout << "Enter a String:- ";
    getline(cin,intro);
    cout<< intro<< endl;
    
    //String Finding...
    cout<< intro.find("aman")<<endl;//this function gives the starting position of finding target

    //String Erase
    intro.erase(intro.size()-3,3);
    cout<< "output after erasing:- "<<intro<<endl;

    cout<< intro.find("aman")<<endl;
    return 0;
}

/*
LC  796 Rotate String
---
### Example samajh lo:
```
s = "abcde"
goal = "cdeab"

s + s = "abcdeabcde"

Ab check karte hain:
"kya 'cdeab' iss string me present hai?"

→ Haan, mil gaya ✔

Isliye answer = true
```

---

### One-line intuition:

👉 Rotation ka matlab hai string ko shift karna
👉 Aur saari shifts `s + s` me already present hoti hain


class Solution {
public:
    bool rotateString(string s, string goal) {
        
        // Step 1: Length same honi chahiye
        // Agar length different hai to rotation possible hi nahi
        if(s.size() != goal.size()) return false;

        // Step 2: Core trick
        // s + s karne se saari possible rotations ek hi string me aa jati hain
        // Example:
        // s = "abcde"
        // s+s = "abcdeabcde"
        // isme "bcdea", "cdeab", "deabc", "eabcd" sab mil jayenge

        // Step 3: find() check karta hai ki goal substring hai ya nahi
        // Agar mil gaya -> return true
        // Agar nahi mila -> return false

        return (s + s).find(goal) != string::npos;
    }
};

*/