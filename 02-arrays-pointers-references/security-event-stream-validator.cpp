#include<iostream>
#include<string>
#include<sstream>
using namespace std;
int main(){

    string name;

    cout << "Enter a Stream: ";
    getline(cin,name);

    stringstream ss(name);
    int severity,failedAttempts;

    if (!(ss >> severity >> failedAttempts)) {
    cout << "Invalid Input Format";
    return 1;
    }
    
    ss >> ws;

    if (!ss.eof()) {
    cout << "Extra Characters Detected";
    return 1;
    }
        
    if(severity < 1 || severity > 10){
        cout << "InValid severity" << endl;
            return 1;
        }

    if(failedAttempts < 0 || failedAttempts > 1000){
        cout << "Invalid FailedAttempts" << endl;
        return 1;
         }
    cout << "Validation Successful" << endl;
    
    return 0;   
}
