#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<int> computePrefixFunction(const string& pattern) {
    int m = pattern.size();
    vector<int> prefix(m, 0);
    int k = 0;
    for (int i = 1; i < m; ++i) {
        while (k > 0 && pattern[k] != pattern[i]) {
            k = prefix[k - 1];
        }
        if (pattern[k] == pattern[i]) {
            k++;
        }
        prefix[i] = k;
    }
    return prefix;
}

vector<int> KMPSearch(const string& text, const string& pattern) {
    vector<int> positions;
    int n = text.size();
    int m = pattern.size();
    if (m == 0) return positions;

    vector<int> prefix = computePrefixFunction(pattern);
    int q = 0;
    for (int i = 0; i < n; ++i) {
        while (q > 0 && pattern[q] != text[i]) {
            q = prefix[q - 1];
        }
        if (pattern[q] == text[i]) {
            q++;
        }
        if (q == m) {
            positions.push_back(i - m + 1);
            q = prefix[q - 1];
        }
    }
    return positions;
}

int main() {
    string text = "ABABDABACDABABCABAB";
    string pattern = "ABABCABAB";
    vector<int> positions = KMPSearch(text, pattern);
    if (positions.empty()) {
        cout << "Підрядок не знайдено в тексті\n";
    }
    else {
        cout << "Підрядок знайдено в наступних позиціях: ";
        for (int pos : positions) {
            cout << pos << " ";
        }
        cout << endl;
    }
    return 0;
}
