#include <bits/stdc++.h>
using namespace std;
using BigInt = __int128; // For huge integers (replace with GMP/Boost if needed)

// Convert base string -> decimal (__int128)
BigInt convert(const string &val, int base) {
    BigInt result = 0;
    for (char c : val) {
        int digit = isdigit(c) ? c - '0' : tolower(c) - 'a' + 10;
        result = result * base + digit;
    }
    return result;
}

// Multiply polynomials
vector<BigInt> multiply(const vector<BigInt> &a, const vector<BigInt> &b) {
    vector<BigInt> res(a.size() + b.size() - 1, 0);
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < b.size(); j++)
            res[i + j] += a[i] * b[j];
    return res;
}

// Print __int128 safely
string toString(BigInt x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    if (neg) x = -x;
    string s;
    while (x > 0) {
        s.push_back('0' + (x % 10));
        x /= 10;
    }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    // First 7 roots from TestCase-2
    vector<pair<int,string>> inputs = {
        {6,"13444211440455345511"},
        {15,"aed7015a346d635"},
        {15,"6aeeb69631c227c"},
        {16,"e1b5e05623d881f"},
        {8,"316034514573652620673"},
        {3,"2122212201122002221120200210011020220200"},
        {3,"20120221122211000100210021102001201112121"}
    };

    vector<BigInt> roots;
    for (auto &p : inputs) roots.push_back(convert(p.second, p.first));

    // Build polynomial
    vector<BigInt> poly = {1};
    for (auto r : roots) {
        vector<BigInt> term = {1, -r};
        poly = multiply(poly, term);
    }

    // Print coefficients
    for (auto c : poly) cout << toString(c) << "\n";
}


// Answer:
/*1
-42744980544161216684
150914427531097725248356514473021493441
-123058369562556148671497387504829713924
59606059918704086083325234616899687539
-119495498167542463058503667710572570588
5252970527219450329209526010488173323
50028741587386460071977435291789706956
*/