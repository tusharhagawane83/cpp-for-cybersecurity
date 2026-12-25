#include<iostream>
#include<string>
#include<sstream>
using namespace std;

int main(){
    string records;

    cout << "Insert an Record: ";
    getline(cin, records);

    stringstream ss(records);

    int severity,failedAttempts;
    string sourceIP;

    if(!(ss >> severity >> failedAttempts >> sourceIP)){
        cout << "Extraction Failed: ";
        return 1;
    }

    ss >> ws;

    if(!ss.eof()){
        cout << "Extra Characters Detected!" << endl;
        return 1;
    }

    if (sourceIP.empty() || sourceIP.back() == '.') {
    cout << "Invalid IPv4 address!" << endl;
    return 1;
    }
    
    if(severity < 1 || severity > 10){
        cout << "Invalid Severity! " << endl;
        return 1;
    }

    if(failedAttempts < 0 || failedAttempts > 1000){
        cout << "Invalid Failed Attempts! " << endl;
        return 1;
    }

    stringstream ipStream(sourceIP);
    string octet;
    int octetCount = 0;

    while(getline(ipStream,octet,'.')){

        stringstream octetStream(octet);
        int octetValue;

        if(!(octetStream >> octetValue)){
            cout << "Invalid IP octet." << endl;
            return 1;
        }

        if(!octetStream.eof()){
            cout << "Invalid IP Octet." << endl;
            return 1;
        }
        
        if(octetValue < 0 || octetValue > 255){
            cout << "Invalid sourceIP!";
            return 1;
        }
        octetCount++;
    }

    if(octetCount != 4){
        cout << "Invalid IPV4 format." << endl;
        return 1;
    }

    cout << "Extraction Successful! " << endl;
    cout << "Severity:" << severity << endl;
    cout << "Failed Attempts: " << failedAttempts << endl;
    cout << "Source IP: " << sourceIP << endl;
    cout << "Total Octets: " << octetCount << endl;
    
    return 0;
}
