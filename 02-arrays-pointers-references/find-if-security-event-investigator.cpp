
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

    int severityThreshold = 8;

    auto result = find_if(
        events.begin(),
        events.end(),
        [severityThreshold](const SecurityEvent &event) {
            return event.severity >= severityThreshold;
        }
    );

    if (result != events.end()) {

        cout << "First matching event: ";
        cout << result->eventName << " | "
             << result->failedAttempts << endl;

        ++result;

        if (result != events.end()) {
            cout << "Next event: ";
            cout << result->eventName << " | "
                 << result->failedAttempts << endl;
        }
        else {
            cout << "No event exists after the matching event."
                 << endl;
        }
    }
    else {
        cout << "No matching security event found." << endl;
    }

    return 0;
}
