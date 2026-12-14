#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct SecurityEvent {
    string eventName;
    int severity;
    string sourceIP;
};

int main() {
    vector<SecurityEvent> events;

    events.push_back({"Brute force attempt", 9, "192.168.1.15"});
    events.push_back({"Port scan", 5, "10.0.0.8"});
    events.push_back({"Suspicious process", 8, "172.16.0.4"});

    cout << "========== HIGH SEVERITY EVENTS ==========" << endl;

    for (int i = 0; i < events.size(); i++) {
        if (events[i].severity >= 7) {
            cout << "Event: " << events[i].eventName << endl;
            cout << "Severity: " << events[i].severity << endl;
            cout << "Source IP: " << events[i].sourceIP << endl;
            cout << endl;
        }
    }

    return 0;
}
