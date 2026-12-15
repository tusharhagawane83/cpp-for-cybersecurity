
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct SecurityEvent {
    string eventName;
    int severity;
    string sourceIP;
    int failedAttempts;
};

vector<SecurityEvent> filterHighSeverity(const vector<SecurityEvent> &events) {
    vector<SecurityEvent> highSeverityEvents;

    for (int i = 0; i < events.size(); i++) {
        if (events[i].severity >= 7) {
            highSeverityEvents.push_back(events[i]);
        }
    }
    return highSeverityEvents;
}

int calculateTotalAttempts(const vector<SecurityEvent> &events) {
    int sum = 0, i = 0;

    while (i < events.size()) {
        sum += events[i].failedAttempts;
        i++;
    }
    return sum;
}

int findHighestSeverity(const vector<SecurityEvent> &highSeverity) {
    if (highSeverity.empty()) {
        return 0;
    }

    int highest = highSeverity[0].severity;

    for (int i = 1; i < highSeverity.size(); i++) {
        if (highSeverity[i].severity > highest) {
            highest = highSeverity[i].severity;
        }
    }
    return highest;
}

void displayEvents(const vector<SecurityEvent> &highSeverity,
                   int total, int highest_val) {
    cout << "========== SECURITY EVENT ANALYZER ==========" << endl;
    cout << endl;

    cout << "HIGH SEVERITY EVENTS" << endl;

    for (int i = 0; i < highSeverity.size(); i++) {
        cout << highSeverity[i].eventName
             << " | Severity:" << highSeverity[i].severity << endl;
    }

    cout << endl;
    cout << "Total failed attempts: " << total << endl;
    cout << "Highest severity: " << highest_val << endl;
}

int main() {
    vector<SecurityEvent> events;

    events.push_back({"Bruteforce attempt", 9, "192.168.1.15", 12});
    events.push_back({"Port scan", 5, "10.0.0.8", 6});
    events.push_back({"Suspicious process", 8, "172.16.0.4", 17});

    vector<SecurityEvent> highSeverity = filterHighSeverity(events);

    int total = calculateTotalAttempts(events);
    int highest_val = findHighestSeverity(highSeverity);

    displayEvents(highSeverity, total, highest_val);

    return 0;
}
