#include <bits/stdc++.h>
using namespace std;

// Big integer multiplication of polynomials
vector<__int128> multiplyPoly(const vector<__int128>& a, const vector<__int128>& b) {
    vector<__int128> res(a.size() + b.size() - 1, 0);
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < b.size(); j++) {
            res[i + j] += a[i] * b[j];
        }
    }
    return res;
}

// Convert string in base -> decimal (__int128 used, can be replaced with big-int library if needed)
__int128 convertToDecimal(const string &val, int base) {
    __int128 result = 0;
    for (char c : val) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else if (isalpha(c)) digit = tolower(c) - 'a' + 10;
        else digit = 0;
        result = result * base + digit;
    }
    return result;
}

// Print __int128 safely
string int128ToString(__int128 x) {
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
    // Example: TestCase 1 hardcoded
    int n = 4, k = 3;
    vector<pair<int,string>> inputs = {
        {10,"4"},
        {2,"111"},
        {10,"12"}
    };

    vector<__int128> roots;
    for (int i = 0; i < k; i++) {
        roots.push_back(convertToDecimal(inputs[i].second, inputs[i].first));
    }

    // Polynomial starts with (x - r1)
    vector<__int128> poly = {1, -roots[0]}; // x - r1
    for (int i = 1; i < k; i++) {
        vector<__int128> term = {1, -roots[i]};
        poly = multiplyPoly(poly, term);
    }

    // Print coefficients
    for (size_t i = 0; i < poly.size(); i++) {
        cout << int128ToString(poly[i]) << " ";
    }
    cout << endl;
    return 0;
}
// 1 -23 160 -336 