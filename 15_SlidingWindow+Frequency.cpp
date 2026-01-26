//Leetcode 567

class Solution {
public:

    // Ye function check karta hai:
    // kya dono frequency arrays exactly same hain ya nahi
    // Agar same → anagram / permutation possible
    bool isValid(int freq1[], int freq2[])
    {
        // 26 letters (a–z) ke liye compare
        for(int i = 0; i < 26; i++)
        {
            if(freq1[i] != freq2[i])
            {
                // Agar kisi bhi character ki count match nahi hui
                return false;
            }
        }
        // Sab characters ki frequency same hai
        return true;
    }

    bool checkInclusion(string s1, string s2) {

        /*
        ===== FREQUENCY INTUITION =====
        Permutation me order matter nahi karta,
        sirf ye matter karta hai ki kaunsa character
        kitni baar aaya hai.
        Isliye hum frequency array use karte hain.
        */

        // s1 ke characters ki frequency store karne ke liye
        int freq[26] = {0};

        // s1 ka frequency map banana
        for(int i = 0; i < s1.length(); i++)
        {
            freq[s1[i] - 'a']++;
        }

        // Sliding window ka size fix hota hai = length of s1
        int wind_size = s1.size();

        /*
        ===== SLIDING WINDOW INTUITION =====
        s2 me hum har possible substring check karte hain
        jiska size = s1.length()
        i.e.
        s2[0 ... k-1],
        s2[1 ... k],
        s2[2 ... k+1] ...
        */

        // Har index ko window ka starting point maan rahe hain
        for(int i = 0; i < s2.size(); i++)
        {
            int wind_idx = 0;   // window ke andar kitne chars add hue
            int idx = i;        // s2 ka actual index
            int wind_freq[26] = {0}; // current window ki frequency

            // Current window build kar rahe hain
            while(wind_idx < wind_size && idx < s2.size())
            {
                // s2 ke character ka count badha do
                wind_freq[s2[idx] - 'a']++;

                wind_idx++; // window ka size increase
                idx++;      // next character pe jao
            }

            // Window banne ke baad frequency compare karo
            if(isValid(freq, wind_freq))
            {
                // Agar frequency match → permutation mil gayi
                return true;
            }
        }

        // Koi bhi window match nahi hui
        return false;
    }
};
