
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct SecurityEvent {
    string eventName;
    int severity;
    int failedAttempts;
};

int main() {
    vector<SecurityEvent> events = {
        {"Brute Force", 9, 15},
        {"Port Scan", 5, 3},
        {"Suspicious Process", 8, 6},
        {"Unauthorized Access", 10, 12}
    };

    int minimumSeverity = 7;
    int minimumAttempts = 10;

    auto compareSeverity = [](const SecurityEvent &a,
                               const SecurityEvent &b) {
        return a.severity > b.severity;
    };

    auto isCritical = [minimumSeverity](const SecurityEvent &event) {
        return event.severity >= minimumSeverity;
    };

    auto hasManyAttempts = [minimumAttempts](const SecurityEvent &event) {
        return event.failedAttempts >= minimumAttempts;
    };

    sort(events.begin(), events.end(), compareSeverity);

    for (const SecurityEvent &event : events) {
        if (isCritical(event) && hasManyAttempts(event)) {
            cout << event.eventName
                 << " | Severity: " << event.severity
                 << " | Failed Attempts: " << event.failedAttempts
                 << endl;
        }
    }

    return 0;
}
