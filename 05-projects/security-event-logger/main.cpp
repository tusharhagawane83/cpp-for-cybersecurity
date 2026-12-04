#include<iostream>
#include<string>
#include<fstream>
#include<chrono>
#include<ctime>
#include<iomanip>
#include<limits>
using namespace std;

int main(){
int choice;

    do{
          cout << "====== SECURITY TOOL ======"<< endl;
        
        cout <<"\n1. Record Security Event" << endl;
        cout << "2. Analyze Security Logs" <<endl;
        cout << "3. Exit" << endl;

        cout << "\nEnter your choice:" << endl;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(choice){
            case 1:{
                // Open file in append mode
                ofstream file("security.txt", ios::app);

                // Check whether file opened successfully
                if(!file){
                    cout << "Error: Could not open the file" << endl;
                    break;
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
                    break;
                }

                file << "["
                     << put_time(localTime, "%Y-%m-%d %H:%M:%S")
                     << "] "
                     << event
                     << endl;

                // Close file
                file.close();

                cout << "Security event recorded successfully!" << endl;
                break;
            }
            case 2:{
                ifstream inputFile("security.txt");

                if(!inputFile){
                    cout << "Error: Could not open the file" << endl;
                    break;
                }else{
                    cout << "File opened successfully" << endl;
                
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
                }
            break;
            }
            case 3:{
                cout << "Exiting..." << endl;
                    break;
            }
            default:{
                cout << "Invalid choice" << endl;
            }
        }
    }while(choice != 3);            
                return 0;
}

