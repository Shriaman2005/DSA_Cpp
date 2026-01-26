// 1. Prime Numbers and Sieve of Eratosthenes (SIEVE = JAALI)

/*
i * i se start isliye:

2*i, 3*i... pehle hi kisi aur prime ne mark kar diya hota hai

Time Complexity:

Sieve: O(n log log n)

Brute: O(n√n)

Space Complexity:

O(n) (boolean array)
*/

int countPrimes(int n) {
    // prime[i] = true => i prime hai (initial assumption)
    vector<bool> prime(n, true);

    // 0 aur 1 prime nahi hote
    if (n > 0) prime[0] = false;
    if (n > 1) prime[1] = false;

    // 2 se sqrt(n) tak loop
    for (int i = 2; i * i < n; i++) {

        // agar i prime hai
        if (prime[i]) {

            // i ke multiples ko non-prime mark karo
            for (int j = i * i; j < n; j += i) {
                prime[j] = false;
            }
        }
    }

    // prime array me true values count karo
    int count = 0;
    for (int i = 2; i < n; i++) {
        if (prime[i]) count++;
    }

    return count;
}






// 2. ARMSTRONG NUMBERS
/*
An Armstrong number (or narcissistic number) is a number that equals the sum of its own digits, 
each raised to the power of the total number of digits in the number, 
such as 153 (\(1^{3}+5^{3}+3^{3}=153\)) or 1634 (\(1^{4}+6^{4}+3^{4}+4^{4}=1634\)).
*/





// 3. GCD/HCF 
/*
the largest positive integer that divides two or more numbers without leaving a remainder,
effectively being the biggest number that's a factor of all of them.
*/
// BY Euclid's Algorithms
int gcd(int a, int b) {
    // base case
    if (b == 0)
        return a;

    // recursive call with (b, a % b), a = big, b = small number. a%b matlab a-b bhi hosakta hai.
    return gcd(b, a % b); 
}
// LCM = (axb)/GCD
int lcm(int a, int b) {
    // formula use kar rahe hain
    return (a / gcd(a, b)) * b;
}

    

