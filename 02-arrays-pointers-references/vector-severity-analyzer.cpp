
#include <iostream>
#include <vector>
using namespace std;

vector<int> analyzeSeverity(const vector<int>& highest) {
    vector<int> highSeverity;

    for (int i = 0; i < highest.size(); i++) {
        if (highest[i] >= 7) {
            highSeverity.push_back(highest[i]);
        }
    }

    return highSeverity;
}

int calculateTotal(const vector<int>& res) {
    int sum = 0;
    int i = 0;

    while (i < res.size()) {
        sum = sum + res[i];
        i++;
    }

    return sum;
}

int main() {
    vector<int> severityScores = {2, 8, 3, 9, 1, 7, 5};

    vector<int> result = analyzeSeverity(severityScores);

    cout << "High Severity Scores: ";

    for (int i = 0; i < result.size(); i++) {
        cout << result[i] << " ";
    }

    int total = calculateTotal(result);

    cout << "\nTotal High Severity: " << total << endl;

    return 0;
}
