/*
A cloud storage provider has limited storage capacity S GB.
It must decide which files (each with a size and an importance value) to back up to maximize the total importance.

Using Dynamic Programming or Branch and Bound, write a C++ program to find the subset of files
that yields the maximum importance without exceeding storage capacity.

Display:

Selected files

Total size

Total importance score
*/

#include <iostream>
using namespace std;

class FileStorage {
    int n;           // number of files
    int capacity;    // storage capacity (max size)
    int size[20];    // array of file sizes
    int importance[20]; // array of file importance values
    int dp[20][50];  // DP table for storing results

public:
    void input() {
        cout << "Enter number of files: ";
        cin >> n;
        cout << "Enter storage capacity: ";
        cin >> capacity;

        cout << "Enter size and importance of each file:\n";
        for (int i = 0; i < n; i++) {
            cout << "File " << i + 1 << ": ";
            cin >> size[i] >> importance[i];
        }
    }

    void solve() {
        // Build DP table
        for (int i = 0; i <= n; i++) {
            for (int w = 0; w <= capacity; w++) {
                if (i == 0 || w == 0)
                    dp[i][w] = 0; // base case
                else if (size[i - 1] <= w)
                    dp[i][w] = max(importance[i - 1] + dp[i - 1][w - size[i - 1]], dp[i - 1][w]);
                else
                    dp[i][w] = dp[i - 1][w];
            }
        }

        cout << "\nMaximum Total Importance: " << dp[n][capacity] << endl;

        // Backtrack to find selected files
        cout << "Selected Files: ";
        int w = capacity;
        int totalSize = 0;

        for (int i = n; i > 0 && dp[i][w] > 0; i--) {
            if (dp[i][w] != dp[i - 1][w]) {
                cout << "File" << i << " ";
                totalSize += size[i - 1];
                w -= size[i - 1];
            }
        }

        cout << "\nTotal Storage Used: " << totalSize << " GB\n";
    }
};

int main() {
    FileStorage fs;
    fs.input();
    fs.solve();
    return 0;
}
