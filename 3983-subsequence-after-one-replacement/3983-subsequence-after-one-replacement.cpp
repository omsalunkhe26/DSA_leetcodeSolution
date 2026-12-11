
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size();
        int n = t.size();

        if (m > n) return false;

        vector<int> left(m + 1, n + 1);
        vector<int> right(m + 1, -1);

        // Step 1: Earliest matching positions from left
        left[0] = 0;

        for (int i = 0; i < m; i++) {
            int j = left[i];

            while (j < n && t[j] != s[i]) {
                j++;
            }

            if (j < n) {
                left[i + 1] = j + 1;
            }
        }

        // Step 2: Latest matching positions from right
        right[m] = n;

        for (int i = m - 1; i >= 0; i--) {
            int j = right[i + 1] - 1;

            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j >= 0) {
                right[i] = j;
            }
        }

        // Step 3: Try replacing each position
        for (int i = 0; i < m; i++) {
            if (left[i] < right[i + 1]) {
                return true;
            }
        }

        return false;
    }
};
