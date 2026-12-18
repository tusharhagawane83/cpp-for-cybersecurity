
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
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

    int min_severity = 8;
    int min_failedAttempts = 10;

    int count_events = count_if(
        events.begin(),
        events.end(),
        [min_severity, min_failedAttempts](const SecurityEvent &event) {
            return event.severity >= min_severity &&
                   event.failedAttempts >= min_failedAttempts;
        }
    );

    cout << "Matching security events: " << count_events << endl;

    return 0;
}
