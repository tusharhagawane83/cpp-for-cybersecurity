#include<iostream>
#include<algorithm>
#include<vector>
#include<string>
using namespace std;

struct SecurityEvents {
    string eventName;
    int severity;
    int failedAttempts;
};

int main(){

vector<SecurityEvents> events = {
    {"Brute Force", 9, 15},
    {"Port Scan", 5, 3},
    {"Suspicious Process", 8, 6},
    {"Unauthorized Access", 10, 12},
    {"Failed Login", 3, 2}
};

events.erase(
    remove_if(
    events.begin(),
    events.end(),
    [](const SecurityEvents &event){
        return event.severity < 7;
    }
),
events.end()
);

cout << "Remaining Security Events: " << endl;
cout << endl;

    for(const SecurityEvents &event:events){
        cout << event.eventName << " | Severity: " << event.severity << endl;
    }

cout << endl;
cout << "Total Remaining Events: " << events.size();

return 0;
}
