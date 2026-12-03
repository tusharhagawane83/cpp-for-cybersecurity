
#include<iostream>
#include<string>
#include<fstream>
#include<chrono>
#include<ctime>
#include<iomanip>

using namespace std;

int main(){

    // Open file in append mode
    ofstream file("security.txt", ios::app);

    // Check whether file opened successfully
    if(!file){
        cout << "Error: Could not open the file" << endl;
        return 1;
    }

    cout << "File opened successfully!" << endl;

    // Get security event from user
    string event;

    cout << "Enter Security Event: ";
    getline(cin, event);

    // Get current system time
    auto now = chrono::system_clock::now();

    // Convert system time
    time_t currentTime = chrono::system_clock::to_time_t(now);

    // Convert to local time
    tm* localTime = localtime(&currentTime);

    // Write timestamp and event into file
    if(localTime == nullptr){
        cout << "Error: Could not obtain local time" << endl;
        return 1;
    }

    file << "["
         << put_time(localTime, "%Y-%m-%d %H:%M:%S")
         << "] "
         << event
         << endl;

    // Close file
    file.close();

    cout << "Security event recorded successfully!" << endl;

    ifstream inputFile("security.txt");

    if(!inputFile){
    cout << "Error: Could not open the file" << endl;
    return 1;
    }else{
    cout << "File opened successfully" << endl;
    }

    int totalEvents = 0;
    int failedLogins = 0;
    int suspiciousProcesses = 0;
    int unauthorizedAccess = 0;
    int totalSuspicious;
    string line;

   while(getline(inputFile,line)){
   if(line.find("Failed login") != string::npos){
   failedLogins++;
   }

   if(line.find("Suspicious process") != string::npos){
   suspiciousProcesses++;
   }

   if(line.find("Unauthorized access") != string::npos){
   unauthorizedAccess++;
   }
   totalEvents++;
   }
   totalSuspicious = failedLogins+suspiciousProcesses+unauthorizedAccess;

   cout << "\n========== SECURITY REPORT ==========" << endl;
   cout << "Total events:" << totalEvents <<endl;
   cout << "Failed Logins:" << failedLogins << endl;
   cout << "Suspicious process:"<< suspiciousProcesses <<endl;
   cout << "Unauthorized access:" << unauthorizedAccess << endl;
   cout << "Total Suspicious Events:" << totalSuspicious << endl;
   cout << "====================================" << endl;

   inputFile.close();
    return 0;
}


