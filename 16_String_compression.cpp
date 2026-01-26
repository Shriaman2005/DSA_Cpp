//Leetcode 443

class Solution {
public:
    int compress(vector<char>& c) {

        // n → original array size
        // freq → current character kitni baar repeat ho raha hai
        // idx → compressed array me next position jahan write karna hai
        int n = c.size(), freq = 0, idx = 0;

        // Original array ko traverse kar rahe hain
        for(int i = 0; i < n; i++)
        {
            // Har naye character group ke liye
            // frequency reset kar do
            freq = 0;

            // Current character ko store kar liya
            char ch = c[i];

            /*
            ===== SLIDING WINDOW + FREQUENCY INTUITION =====
            Jab tak same character continuously milta rahe,
            tab tak window expand karo aur count badhao
            */
            while(i < n && c[i] == ch)
            {
                freq++;   // same character mila → count badhao
                i++;      // window aage badhao
            }

            /*
            Ab ek character ka complete block mil gaya hai
            Decide karna hai kaise compress karna hai
            */

            // Agar character sirf ek baar aaya
            if(freq == 1)
            {
                // Sirf character hi likho
                c[idx++] = ch;
            }
            else
            {
                // Pehle character likho
                c[idx++] = ch;

                // Frequency ko string me convert karo
                // kyunki count multi-digit bhi ho sakta hai
                string str = to_string(freq);

                // Har digit ko alag-alag array me daalo
                for(char &dig : str)
                {
                    c[idx++] = dig;
                }
            }

            /*
            while loop me i ek extra step aage chala jata hai
            aur for loop bhi i++ karega
            Isliye yahan i-- karke index ko balance karte hain
            */
            i--;
        }

        // idx hi final compressed array ki length hai
        return idx;
    }
};
