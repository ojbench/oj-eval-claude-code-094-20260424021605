#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    int m, n;
    if (!(cin >> m >> n)) return 0;

    vector<vector<int>> M(m, vector<int>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> M[i][j];
        }
    }

    for (int r = 0; r < 3 * m; ++r) {
        for (int c = 0; c < 3 * n; ++c) {
            if (r % 3 == 1 && c % 3 == 1) {
                cout << M[r / 3][c / 3] << (c == 3 * n - 1 ? "" : " ");
                continue;
            }

            vector<int> A, B;
            // A-type: dist 1. B-type: dist 2.
            // Center points are at (3i+1, 3j+1)
            // We only need to check nearby centers.
            // Center (i, j) is at (3i+1, 3j+1)
            int i_start = (r - 4) / 3;
            int i_end = (r + 4) / 3;
            int j_start = (c - 4) / 3;
            int j_end = (c + 4) / 3;

            for (int i = max(0, i_start); i <= min(m - 1, i_end); ++i) {
                for (int j = max(0, j_start); j <= min(n - 1, j_end); ++j) {
                    int cr = 3 * i + 1;
                    int cc = 3 * j + 1;
                    int dist = abs(r - cr) + abs(c - cc);
                    if (dist == 1) A.push_back(M[i][j]);
                    else if (dist == 2) B.push_back(M[i][j]);
                }
            }

            int result = 0;
            if (A.empty() && !B.empty()) {
                double sumB = 0;
                for (int val : B) sumB += val;
                result = (int)floor(sumB / B.size());
            } else if (!A.empty() && B.empty()) {
                double sumA = 0;
                for (int val : A) sumA += val;
                result = (int)floor(sumA / A.size());
            } else if (!A.empty() && !B.empty()) {
                double sumA = 0;
                for (int val : A) sumA += val;
                double meanA = sumA / A.size();
                double sumB = 0;
                for (int val : B) sumB += val;
                double meanB = sumB / B.size();
                result = (int)floor(meanA * 0.8 + meanB * 0.2 + 1e-9); // 1e-9 to avoid precision issues
            }

            cout << result << " ";
        }
        cout << endl;
    }

    return 0;
}
