#include <bits/stdc++.h>
#include <vector>
#include <cmath> 
#include "nlohmann/json.hpp"
using namespace std;
using json = nlohmann::json;

// convert string in base B to integer
long long convertToDecimal(const string &val, int base) {
    long long num = 0;
    for (char c : val) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else if (isalpha(c)) digit = 10 + (tolower(c) - 'a');
        else continue;
        num = num * base + digit;
    }
    return num;
}

// lagrange interpolation to find f(0)
long long lagrangeAtZero(const vector<long long> &xs, const vector<long long> &ys) {
    int k = xs.size();
    long double result = 0.0;
    for (int i = 0; i < k; i++) {
        long double term = ys[i];
        for (int j = 0; j < k; j++) {
            if (i == j) continue;
            term *= ((0.0 - xs[j]) / (xs[i] - xs[j]));
        }
        result += term;
    }
    return llround(result); // round to nearest integer
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // read json from stdin
    json j;
    cin >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];

    vector<long long> xs, ys;

    for (auto &[key, value] : j.items()) {
        if (key == "keys") continue;
        int x = stoi(key); // x-coordinate is the key itself
        int base = stoi(value["base"].get<string>());
        string val = value["value"].get<string>();
        long long y = convertToDecimal(val, base);
        xs.push_back(x);
        ys.push_back(y);
    }

    // use only first k roots
    vector<long long> xs_k(xs.begin(), xs.begin()+k);
    vector<long long> ys_k(ys.begin(), ys.begin()+k);

    cout << lagrangeAtZero(xs_k, ys_k) << "\n";

    return 0;
}