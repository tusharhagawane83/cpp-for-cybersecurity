#include<iostream>
#include<string>
#include<sstream>
using namespace std;

struct SecurityEvent{
    int severity;
    int failedAttempts;
    string sourceIP;
};

bool parseRecord(const string &record,SecurityEvent &event){
    stringstream ss(record);

    int severity;
    int failedAttempts;
    string sourceIP;
    
    if(!(ss >> severity >> failedAttempts >> sourceIP)){
        return false;
    }
       ss >> ws;

    if(!ss.eof()){
        cout << "Extra Characters Detected!" << endl;
        return false;
    }

    if (sourceIP.empty() || sourceIP.back() == '.') {
    cout << "Invalid IPv4 address!" << endl;
    return false;
    }
    
    if(severity < 1 || severity > 10){
        cout << "Invalid Severity! " << endl;
        return false;
    }

    if(failedAttempts < 0 || failedAttempts > 1000){
        cout << "Invalid Failed Attempts! " << endl;
        return false;
    }

    stringstream ipStream(sourceIP);
    string octet;
    int octetCount = 0;

    while(getline(ipStream,octet,'.')){

        stringstream octetStream(octet);
        int octetValue;

        if(!(octetStream >> octetValue)){
            cout << "Invalid IP octet." << endl;
            return false;
        }

        if(!octetStream.eof()){
            cout << "Invalid IP Octet." << endl;
            return false;
        }
        
        if(octetValue < 0 || octetValue > 255){
            cout << "Invalid sourceIP!";
            return false;
        }
        octetCount++;
    }

    if(octetCount != 4){
        cout << "Invalid IPV4 format." << endl;
        return false;
    }

    event.severity = severity;
    event.failedAttempts = failedAttempts;
    event.sourceIP = sourceIP;

    return true;
}

int main(){
    string record;
    SecurityEvent event;

    cout << "Enter an record: ";
    getline(cin, record);

    if(parseRecord(record,event)){
        cout << "Record parsed Successfully" << endl;
        cout << "Severity: " << event.severity << endl;
        cout << "Failed Attempts: " << event.failedAttempts << endl;
        cout << "Source IP: " << event.sourceIP << endl;
    }
    else{
        cout << "Invalid record" << endl;
    }
    return 0; 
}
