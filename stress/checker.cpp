#include<bits/stdc++.h>
using namespace std;

/*
 * CHECKER  (only used in MODE=checker, for problems with MULTIPLE valid answers)
 *
 * Called as:   ./checker <input> <sol_output> <expected_output>
 * Exit code:   0  = accepted (sol's output is valid)
 *              1  = wrong answer  (print a reason to stderr/stdout)
 *
 * The DEFAULT below is a whitespace-insensitive token comparison — identical
 * in spirit to diff mode, useful as a starting point. For a real multi-answer
 * problem you REPLACE the body: read the input and validate <sol_output>
 * directly, and typically ignore <expected_output> (or use it only to compare
 * a score/length, e.g. "is sol's path the same LENGTH as brute's?").
 */

vector<string> tokens(const string& path) {
    ifstream f(path);
    vector<string> t; string s;
    while (f >> s) t.push_back(s);
    return t;
}

int wa(const string& msg) { cout << "WA: " << msg << "\n"; return 1; }

int main(int argc, char** argv) {
    if (argc < 4) { cout << "usage: checker <input> <sol_out> <expected_out>\n"; return 2; }
    // argv[1] (the input file) is available for validation-style checkers below.

    // ---------------- default: token-equality check ----------------
    vector<string> got = tokens(argv[2]);
    vector<string> exp = tokens(argv[3]);
    if (got.size() != exp.size())
        return wa("token count differs: got " + to_string(got.size()) + ", expected " + to_string(exp.size()));
    for (size_t i = 0; i < got.size(); i++)
        if (got[i] != exp[i])
            return wa("token " + to_string(i) + " differs: got '" + got[i] + "', expected '" + exp[i] + "'");
    return 0; // accepted
    // ---------------------------------------------------------------

    /* EXAMPLE of a validation-style checker (multiple valid answers):
     *
     *   ifstream in(argv[1]);
     *   int n, target; in >> n >> target;
     *   vector<int> a(n); for (auto& x : a) in >> x;
     *
     *   ifstream so(argv[2]);
     *   int i, j; if (!(so >> i >> j)) return wa("no output");
     *   if (i < 0 || j < 0 || i >= n || j >= n || i == j) return wa("bad indices");
     *   if (a[i] + a[j] != target) return wa("pair does not sum to target");
     *   return 0; // any valid pair is accepted
     */
}
