/* ============================================================================
   BIT MANIPULATION -- COMPLETE REVISION NOTES
   Compile & run directly to see every dry run as real output:
     g++ -std=c++17 bit_manipulation_notes.cpp -o bmnotes && ./bmnotes

   INDEX
     1. Bitwise Operators & Examples
     2. Core Bit Tricks (building blocks used everywhere below)
     3. Pattern 1 - Bitmask over all elements          -> Subsets
     4. Pattern 2 - Bit-by-bit frequency counting       -> Hamming Distance, Single Number II
     5. Pattern 3 - Bitmask over a subset of positions  -> Letter Case Permutation
     6. Pattern 4 - OR/AND monotonicity over subsets    -> Max OR Subsets Count
     7. Pattern 5 - XOR of a range [L, R]
     8. Quick revision cheat sheet

   NOTE: each problem below lives in its own class (Solution_<Name>) instead
   of plain `Solution`, only so all of them can coexist in one file. Rename
   the class back to `Solution` when pasting a single one into LeetCode.
============================================================================ */

#include <bits/stdc++.h>
using namespace std;

/* ============================== SECTION 1 ==============================
   BITWISE OPERATORS -- TYPES & EXAMPLES
   All operate on the two's-complement binary representation of ints.
   Using a = 12 (1100), b = 10 (1010) throughout for a consistent example.
   ========================================================================== */

void section1_operators() {
    int a = 12, b = 10;              // a = 1100, b = 1010

    cout << "a & b  = " << (a & b)  << "   AND : 1100 & 1010 = 1000 =  8\n";
    cout << "a | b  = " << (a | b)  << "   OR  : 1100 | 1010 = 1110 = 14\n";
    cout << "a ^ b  = " << (a ^ b)  << "   XOR : 1100 ^ 1010 = 0110 =  6\n";
    cout << "~a     = " << (~a)     << "   NOT : flips every bit, ~x = -x-1\n";
    cout << "a << 2 = " << (a << 2) << "   LEFT SHIFT  : a * 2^2 = 48\n";
    cout << "a >> 2 = " << (a >> 2) << "   RIGHT SHIFT : a / 2^2 =  3\n";

    /*
       AND (&)  -> 1 only if BOTH bits are 1.         Use: masking / checking bits
       OR  (|)  -> 1 if AT LEAST ONE bit is 1.         Use: setting bits / combining
       XOR (^)  -> 1 if the two bits are DIFFERENT.    Use: toggling, dedup, swap
       NOT (~)  -> flips every bit (one's complement). Use: building masks (~0, ~(1<<i))
       <<       -> shift bits left,  fill with 0.       a << k  ==  a * 2^k
       >>       -> shift bits right (arithmetic for signed types). a >> k == a / 2^k for a>=0

       KEY XOR PROPERTIES (the single most-used identity in this whole topic):
         x ^ x = 0        x ^ 0 = x        XOR is commutative & associative
         a ^ b ^ a = b    <- self-cancelling pair; this alone solves
                             "Single Number I" (every element twice except one):
                             XOR the whole array, duplicates cancel to 0,
                             only the lone element survives.

       KEY OR / AND PROPERTIES (used in Pattern 4 below):
         OR  is MONOTONIC INCREASING as you add elements to a subset -- it can
             only set more bits, never clear one.
         AND is MONOTONIC DECREASING as you add elements -- it can only clear
             bits, never set one.
         So: max possible subset-OR = OR of the WHOLE array,
             min possible subset-AND = AND of the WHOLE array.
    */
}

/* ============================== SECTION 2 ==============================
   CORE BIT TRICKS -- the building blocks. Almost every question below is
   just two or three of these chained together.
   ========================================================================== */

void section2_coreTricks() {
    int n = 44;     // 101100
    int i = 2;      // bit position to demo (0-indexed from the LSB)

    int  checkBit  = (n >> i) & 1;                               // 1. is bit i set?         -> 0 or 1
    int  setBit    = n | (1 << i);                                // 2. set bit i to 1
    int  clearBit  = n & ~(1 << i);                                // 3. clear bit i to 0
    int  toggleBit = n ^ (1 << i);                                  // 4. flip bit i
    bool isOdd     = (n & 1) == 1;                                   // 5. odd/even check (last bit = 1 -> odd)
    int  lowestSet = n & (-n);                                        // 6. isolate the lowest set bit (44 -> 4)
    int  removeLow = n & (n - 1);                                      // 7. remove the lowest set bit (44 -> 40)
    bool isPow2    = (n != 0) && ((n & (n - 1)) == 0);                  // 8. power-of-2 check (only one bit set)
    // classic terse idiom for #8 you'll see everywhere: `n && !(n & (n-1))`

    cout << "\n-- Section 2 demo (n=44=101100, i=2) --\n";
    cout << "bit i set?      " << checkBit  << "\n";
    cout << "set bit i       " << setBit    << "\n";
    cout << "clear bit i     " << clearBit  << "\n";
    cout << "toggle bit i    " << toggleBit << "\n";
    cout << "is odd?         " << isOdd     << "\n";
    cout << "lowest set bit  " << lowestSet << "\n";
    cout << "remove low bit  " << removeLow << "\n";
    cout << "is power of 2?  " << isPow2    << "\n";

    // 9. Count set bits -- Brian Kernighan's algorithm. n & (n-1) always kills
    //    exactly the lowest set bit, so this loop runs `popcount(n)` times,
    //    not 32 -- faster than checking every bit one by one.
    int cnt = 0, temp = n;
    while (temp) { temp = temp & (temp - 1); cnt++; }
    cout << "set bit count   " << cnt << "   (or just call __builtin_popcount(n))\n";

    // 10. XOR swap -- swap two ints with no temp variable. Mostly interview
    //     trivia now (std::swap exists and is clearer), but shows up often.
    int x = 5, y = 9;
    x ^= y; y ^= x; x ^= y;
    cout << "xor swap: x,y = 5,9  ->  x,y = " << x << "," << y << "\n";

    // 11. THE big one -- iterate every subset of an n-element array with a
    //     bitmask from 0 to 2^n - 1:
    //         for (int mask = 0; mask < (1 << n); mask++)
    //             // bit j of mask set  <=>  element j is IN this subset
    //     This one idea powers Patterns 1, 3 and 4 below. See Section 3.
}

/* ============================== SECTION 3 ==============================
   PATTERN 1 -- BITMASK OVER ALL ELEMENTS -> GENERATE ALL SUBSETS
   Problem : Subsets (LeetCode 78)
   Time    : O(n * 2^n)      Space: O(2^n)
   Idea    : an n-element array has exactly 2^n subsets, and every integer
   from 0 to 2^n-1, read in binary, is a unique include/exclude pattern over
   the n elements -- loop the mask, read its bits.
   ========================================================================== */

class Solution_Subsets {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> ans;

        // mask goes 000...0 to 111...1 (n bits) -> every subset exactly once.
        // NOTE: 1<<n here, not pow(2,n) -- see tip below.
        for (int i = 0; i < (1 << n); i++) {
            vector<int> temp = {};
            for (int j = 0; j < n; j++) {
                if ((i & (1 << j)) != 0)          // is bit j of mask i set?
                    temp.push_back(nums[j]);       // yes -> nums[j] is in this subset
            }
            ans.push_back(temp);
        }
        return ans;
    }
};

/*
   DRY RUN -- nums = [1, 2, 3]   (n=3, mask runs 0..7)

     mask  binary   nums[0]=1  nums[1]=2  nums[2]=3   subset
      0     000         .          .          .        {}
      1     001         1          .          .        {1}
      2     010         .          2          .        {2}
      3     011         1          2          .        {1,2}
      4     100         .          .          3        {3}
      5     101         1          .          3        {1,3}
      6     110         .          2          3        {2,3}
      7     111         1          2          3        {1,2,3}

   TIPS & TRICKS
   -------------
   - Prefer `1 << n` over `pow(2, n)`. pow() works on doubles and on some
     stdlib implementations is computed as exp(n*log(2)) -- for larger n this
     can round to just under the true power of 2 and silently drop the last
     iteration. `1 << n` is exact integer math and faster.
   - If n can exceed ~30, use `1LL << n` (long long) -- plain `int` overflows
     at 2^31.
   - This exact bitmask-loop template also solves: subsets with a target sum,
     "partition into two equal-sum subsets", and any brute-force "try every
     combination" over <= ~20 elements.
*/

/* ============================== SECTION 4 ==============================
   PATTERN 2 -- BIT-BY-BIT FREQUENCY COUNTING
   Loop over the 32 bit POSITIONS instead of over pairs/values -- turns an
   unclear or O(n^2) problem into a clean O(32n) ~= O(n) one.
   ========================================================================== */

// ---- Total Hamming Distance (LeetCode 477) --------------------------------
// Sum of the Hamming distance between every pair in nums.   Time: O(32n)
class Solution_HammingDistance {
public:
    int totalHammingDistance(vector<int>& nums) {
        int ans = 0;
        for (int i = 0; i < 32; i++) {                    // for every bit position
            int ones = 0;
            for (int j = 0; j < (int)nums.size(); j++) {
                if ((nums[j] >> i) & 1) ones++;             // does nums[j] have bit i set?
            }
            int zeroes = nums.size() - ones;
            // every (has-bit, no-bit) pair at this position differs here, so
            // it contributes +1 to that pair's Hamming distance. There are
            // exactly ones*zeroes such pairs.
            ans += ones * zeroes;
        }
        return ans;
    }
};

/*
   DRY RUN -- nums = [4, 14, 2]   (00100, 01110, 00010)     expect 6

     bit i   bits of [4,14,2]    ones   zeroes   ones*zeroes
       0        0, 0, 0            0      3           0
       1        0, 1, 1            2      1           2
       2        1, 1, 0            2      1           2
       3        0, 1, 0            1      2           2
     4..31      0, 0, 0            0      3           0
                                                total =  6   (matches)

   TIPS & TRICKS
   -------------
   - !! OPERATOR-PRECEDENCE TRAP !!  `x & 1 == 1` is NOT `(x & 1) == 1`.
     In C++, `==` binds TIGHTER than `&`, so `x & 1 == 1` actually parses as
     `x & (1 == 1)`, i.e. `x & 1`. It happens to still work here only because
     the right side of `==` was 1 -- compare against anything else and it
     silently breaks. ALWAYS parenthesize: `(x & 1) == 1`, or just `if (x&1)`.
   - Whenever a problem needs a per-bit vote/count across the WHOLE array
     (Hamming distance, Single Number II/III, "max AND/OR of any pair"), try
     the 32-bit-position loop template -- it converts pairwise O(n^2) ideas
     into O(32n).
*/

// ---- Single Number II (LeetCode 137) --------------------------------------
// Every element appears exactly 3 times except one, which appears once.
// Time: O(32n)   Space: O(1)
class Solution_SingleNumberII {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;
        for (int i = 0; i < 32; i++) {
            int ones = 0;
            for (int j = 0; j < (int)nums.size(); j++) {
                if ((nums[j] & (1 << i)) != 0) ones++;
            }
            // triplicated numbers always contribute a MULTIPLE of 3 to `ones`
            // at every bit position -- whatever survives mod 3 belongs only
            // to the single unique element.
            if (ones % 3 == 1) ans = ans | (1 << i);
        }
        return ans;
    }
};

/*
   DRY RUN -- nums = [2, 2, 3, 2]   (2 = 010 x3, 3 = 011 x1)     expect 3
     bit0: bits are 0,0,1,0  -> ones=1   1%3=1 -> bit0 set in answer
     bit1: bits are 1,1,1,1  -> ones=4   4%3=1 -> bit1 set in answer
     bit2..31: all zero everywhere      -> ones=0, 0%3=0 -> skip
     ans = bit1,bit0 set = binary 11 = 3   (matches)

   GENERALIZES to "every element appears k times except one": change
   `ones % 3 == 1` to `ones % k == 1` (or `!= 0` if the odd-one-out itself
   could appear more than once -- always re-check the exact constraints).

   BONUS -- the O(1)-SPACE interview follow-up (no 32-loop needed at all).
   Track, per bit, whether it has been seen exactly once (`ones`) or exactly
   twice (`twos`) so far; the instant a bit would become a 3rd occurrence,
   both update expressions clear it out again.
*/
int singleNumberOptimized(vector<int>& nums) {
    int ones = 0, twos = 0;
    for (int num : nums) {
        ones = (ones ^ num) & ~twos;   // add num into `ones` unless it's already in `twos`
        twos = (twos ^ num) & ~ones;   // add num into `twos` unless it's (now) already in `ones`
    }
    return ones;   // whatever is left in `ones` after all elements is the singleton
}

/* ============================== SECTION 5 ==============================
   PATTERN 3 -- BITMASK OVER ONLY A SUBSET OF POSITIONS
   Problem : Letter Case Permutation (LeetCode 784)
   Idea    : same "loop mask 0..2^k-1" as Pattern 1, but k = number of
   positions that actually vary (letters only) -- digits/symbols never get a
   mask bit at all.
   ========================================================================== */

class Solution_LetterCase {
public:
    vector<string> letterCasePermutation(string s) {
        int n = s.size(), letterCount = 0;
        for (char c : s)
            if (isalpha(c)) letterCount++;          // only letters get a mask bit

        vector<string> ans;
        for (int i = 0; i < (1 << letterCount); i++) {
            string temp = {};
            int letterIdx = 0;                       // which mask bit we're reading
            for (int j = 0; j < n; j++) {
                if (isalpha(s[j])) {
                    bool keepOriginal = (i & (1 << letterIdx)) != 0;
                    // bit = 1 -> keep s[j] as-is ; bit = 0 -> flip its case
                    temp += keepOriginal ? s[j] : (char)(islower(s[j]) ? s[j] - 32 : s[j] + 32);
                    letterIdx++;
                } else {
                    temp += s[j];                     // digit/symbol: copied as-is, uses no bit
                }
            }
            ans.push_back(temp);
        }
        return ans;
    }
};

/*
   DRY RUN -- s = "a1b2"  ->  letters at index 0('a') and 2('b')  -> letterCount=2
   mask runs 0..3 (bit0 controls 'a', bit1 controls 'b')

     mask  binary   bit0->'a'      bit1->'b'      result
      0     00      flip -> A      flip -> B       "A1B2"
      1     01      keep -> a      flip -> B       "a1B2"
      2     10      flip -> A      keep -> b       "A1b2"
      3     11      keep -> a      keep -> b       "a1b2"

   (exact order double-checked by actually running this file -- see main())

   TIPS & TRICKS
   -------------
   - CASE-TOGGLE TRICK: 'a'-'A' = 32 = bit 5 (0b0100000). Every lower/upper
     ASCII letter pair differs in EXACTLY that one bit, so `c ^ 32` toggles
     the case of ANY letter in a single op -- replaces the if/else +-32
     branching above with one line: `char flipped = s[j] ^ 32;`
   - General pattern here: only allocate a mask bit for positions that
     actually vary. Count how many things vary (k), loop mask 0..2^k-1, and
     keep a SEPARATE "which choice am I on" index (letterIdx) into the mask,
     distinct from the main array index (j). Reusable for "permute only the
     even-indexed elements" or "permute only elements above a threshold".
*/

/* ============================== SECTION 6 ==============================
   PATTERN 4 -- OR / AND MONOTONICITY OVER ALL SUBSETS
   Problem : Maximum OR Subsets Count (count subsets whose OR == the max
   possible OR any subset can reach)                (LeetCode 2044)
   Time    : O(2^n * n) -- fine for the usual n <= ~16 constraint.
   ========================================================================== */

class Solution_MaxORSubsets {
public:
    int countMaxOrSubsets(vector<int>& nums) {
        int n = nums.size(), maxOR = nums[0], count = 0;

        // KEY INSIGHT: OR only ever SETS bits, never clears them, so the
        // largest OR any subset can reach is the OR of the WHOLE array.
        if (n > 1) for (int i = 1; i < n; i++) maxOR |= nums[i];

        for (int i = 0; i < (1 << n); i++) {          // every subset via bitmask
            vector<int> temp;
            for (int j = 0; j < n; j++)
                if ((i & (1 << j)) != 0) temp.push_back(nums[j]);

            int tempOR = -1;
            if (temp.size() > 0) {
                tempOR = temp[0];
                if (temp.size() > 1)
                    for (int k = 1; k < (int)temp.size(); k++) tempOR |= temp[k];
                if (tempOR == maxOR) count++;
            }
        }
        return count;
    }
};

/*
   DRY RUN -- nums = [3, 1]   (3=11, 1=01)   maxOR = 3|1 = 3

     mask  subset    OR    == maxOR(3)?
      0     {}       -1        no     (empty subset, skipped by size()>0 check)
      1     {3}       3        YES  -> count=1
      2     {1}       1        no
      3     {3,1}     3        YES  -> count=2
   answer = 2   (matches)

   TIPS & TRICKS
   -------------
   - Recognize "monotonic OR/AND over subsets" fast: if a problem asks for
     the MAX possible OR of any subset, that VALUE is always OR of the full
     array -- no search needed for it. The only thing that still needs the
     2^n scan is COUNTING how many subsets reach it.
   - Micro-optimization: you don't need to materialize the `temp` vector at
     all -- fold the OR directly while scanning bits:
         int tempOR = 0; bool nonEmpty = false;
         for (int j = 0; j < n; j++)
             if (i & (1 << j)) { tempOR |= nums[j]; nonEmpty = true; }
     Same result, zero vector allocations inside the 2^n loop -- matters once
     n approaches 16-18.
   - Mirror for AND: AND is monotonically DECREASING as you add elements, so
     the MINIMUM possible AND of any subset is the AND of the whole array.
*/

/* ============================== SECTION 7 ==============================
   PATTERN 5 -- XOR OF ALL NUMBERS IN A RANGE [L, R]
   Naive: loop L..R and XOR everything -- O(R-L). The trick below is O(1).
   ========================================================================== */

// XOR of 0,1,2,...,n follows a period-4 pattern. Once you've seen it, never
// re-derive it from scratch -- just memorize these 4 cases.
int xorUpto(int n) {
    if (n < 0) return 0;              // convention: XOR of an empty range = 0
    switch (n % 4) {
        case 0: return n;             // n%4==0 -> XOR(0..n) = n
        case 1: return 1;             // n%4==1 -> XOR(0..n) = 1
        case 2: return n + 1;         // n%4==2 -> XOR(0..n) = n+1
        default: return 0;            // n%4==3 -> XOR(0..n) = 0
    }
}

int xorRange(int L, int R) {
    // XOR(L..R) = XOR(0..R) ^ XOR(0..L-1) -- same "prefix XOR" idea as
    // prefix sums: XOR-ing the same [0, L-1] part twice cancels it (x^x=0).
    return xorUpto(R) ^ xorUpto(L - 1);
}

/*
   WHY THE PERIOD-4 PATTERN EXISTS
     n=0:  0                        = 0
     n=1:  0^1                      = 1
     n=2:  (0^1)^2      = 1^2       = 3     (= n+1)
     n=3:  (..)^3       = 3^3       = 0
     n=4:  (..)^4       = 0^4       = 4     (= n, cycle restarts)
   Any 4 consecutive integers end in binary ..00, ..01, ..10, ..11 -- XOR-ing
   all four always cancels every bit except what n%4 leaves behind, which is
   exactly the 4 cases coded above.

   DRY RUN -- xorRange(2, 5):
     xorUpto(5): 5%4=1 -> 1
     xorUpto(1): 1%4=1 -> 1
     xorRange = 1 ^ 1 = 0
   Manual check: 2^3^4^5 -> (2^3)=1, 1^4=5, 5^5=0.  matches.

   TIPS & TRICKS
   -------------
   - This is a special case of "prefix XOR", the XOR analogue of prefix
     sums -- reuse the same prefix[R] ^ prefix[L-1] shape whenever a problem
     asks for repeated range-XOR queries.
   - Watch the L=0 edge case: xorUpto(L-1) becomes xorUpto(-1); the
     `if (n < 0) return 0;` guard handles it so callers don't need a special
     branch for L=0.
*/

/* ============================== SECTION 8 ==============================
   QUICK REVISION CHEAT SHEET -- skim this block, nothing else, right before
   a contest or interview.
   ==========================================================================

   OPERATORS            &  AND   |  OR   ^  XOR   ~  NOT   <<  left-shift(x*2^k)   >>  right-shift(x/2^k)

   CHECK bit i           (n >> i) & 1
   SET bit i             n | (1 << i)
   CLEAR bit i           n & ~(1 << i)
   TOGGLE bit i          n ^ (1 << i)
   ODD / EVEN            n & 1
   LOWEST SET BIT        n & (-n)
   REMOVE LOWEST BIT     n & (n - 1)
   POWER OF 2 ?          n && !(n & (n-1))
   COUNT SET BITS        Brian Kernighan: while(n){n&=(n-1);cnt++;}   or __builtin_popcount(n)
   ALL SUBSETS           for (mask = 0; mask < (1<<n); mask++)   { bit j of mask <=> elem j included }
   CASE TOGGLE (char)    c ^ 32                          (letters only)
   XOR SWAP              a^=b; b^=a; a^=b;

   XOR IDENTITIES        x^x=0    x^0=x    a^b^a=b    commutative + associative
   OR  IS MONOTONIC ^    more elements -> OR can only grow    -> max subset-OR  = OR(whole array)
   AND IS MONOTONIC v    more elements -> AND can only shrink -> min subset-AND = AND(whole array)

   XOR(0..n)             n%4==0->n | n%4==1->1 | n%4==2->n+1 | n%4==3->0
   XOR(L..R)             xorUpto(R) ^ xorUpto(L-1)

   "elem appears k times except one, other appears once" -> per-bit count %k over 32 bits;
                          `ones % k == 1` -> that bit belongs to the answer
   "find the one that appears once, rest appear twice"    -> plain XOR of the whole array

   GOTCHAS
   - `x & 1 == 1` is NOT `(x & 1) == 1`   (== binds tighter than &) -- always parenthesize.
   - prefer `1 << n` over `pow(2, n)` for exactness + speed; use `1LL << n` if n can exceed ~30.
   - nums.size() is size_t (unsigned) -- compare with an (int) cast, or cache `int n = nums.size();`.
   ========================================================================== */

int main() {
    section1_operators();
    section2_coreTricks();

    cout << "\n-- Section 3: Subsets({1,2,3}) --\n";
    Solution_Subsets s3;
    vector<int> in3 = {1, 2, 3};
    for (auto& v : s3.subsets(in3)) {
        cout << "{ ";
        for (int x : v) cout << x << " ";
        cout << "}\n";
    }

    cout << "\n-- Section 4: totalHammingDistance({4,14,2}) --\n";
    Solution_HammingDistance s4a;
    vector<int> in4a = {4, 14, 2};
    cout << s4a.totalHammingDistance(in4a) << "   (expect 6)\n";

    cout << "\n-- Section 4: Single Number II ({2,2,3,2}) --\n";
    Solution_SingleNumberII s4b;
    vector<int> in4b = {2, 2, 3, 2};
    cout << s4b.singleNumber(in4b) << "   (expect 3)\n";
    vector<int> in4c = {2, 2, 3, 2};
    cout << "optimized version: " << singleNumberOptimized(in4c) << "   (expect 3)\n";

    cout << "\n-- Section 5: letterCasePermutation(\"a1b2\") --\n";
    Solution_LetterCase s5;
    for (auto& str : s5.letterCasePermutation("a1b2")) cout << str << "\n";

    cout << "\n-- Section 6: countMaxOrSubsets({3,1}) --\n";
    Solution_MaxORSubsets s6;
    vector<int> in6 = {3, 1};
    cout << s6.countMaxOrSubsets(in6) << "   (expect 2)\n";

    cout << "\n-- Section 7: xorRange(2,5) --\n";
    cout << xorRange(2, 5) << "   (expect 0)\n";

    return 0;
}
