
#include <iostream>
using namespace std;

int main() {

    int alertCount = 0;
    int threshold = 7;

    auto countCritical = [=](int severity) mutable {
        if (severity >= threshold) {
            alertCount++;
        }
        return alertCount;
    };

    int severityScores[] = {4, 9, 6, 8, 3, 10};

    for (int i = 0; i < 6; i++) {
        cout << "Current critical alerts: "
             << countCritical(severityScores[i]) << endl;
    }

    return 0;
}
