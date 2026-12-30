#include<iostream>
#include<string>
#include<sstream>
#include<cctype>
#include<fstream>
#include<stdexcept>
#include<vector>
using namespace std;

struct SecurityEvent{
    int severity;
    int failedAttempts;
    string sourceIP;
};

enum class ParseStatus {
    Success,
    InvalidFormat,
    InvalidSeverity,
    InvalidAttempts,
    InvalidIPAddress
};

ParseStatus parseRecord(const string &line,SecurityEvent &event){
    stringstream ss(line);

    int severity;
    int failedAttempts;
    string sourceIP;
    
    if(!(ss >> severity >> failedAttempts >> sourceIP)){
        return ParseStatus::InvalidFormat;
    }
       ss >> ws;

    if(!ss.eof()){
        return ParseStatus::InvalidFormat;
    }

    if (sourceIP.empty() || sourceIP.back() == '.') {
    return ParseStatus::InvalidIPAddress;
    }
    
    if(severity < 1 || severity > 10){
        return ParseStatus::InvalidSeverity;
    }

    if(failedAttempts < 0 || failedAttempts > 1000){
        return ParseStatus::InvalidAttempts;
    }

    stringstream ipStream(sourceIP);
    string octet;
    int octetCount = 0;

    while(getline(ipStream,octet,'.')){

            //for checking + in the input by chance
        for (char ch : octet) {
            if (!isdigit(static_cast<unsigned char>(ch))) {
                return ParseStatus::InvalidIPAddress;
            }
        }

        int octetValue;

        try {
            octetValue = stoi(octet);
        }
        catch (const invalid_argument&) {
            return ParseStatus::InvalidIPAddress;
        }
        catch (const out_of_range&) {
            return ParseStatus::InvalidIPAddress;
        }

        if (octet.length() > 1 && octet[0] == '0') {
            return ParseStatus::InvalidIPAddress;
        }

        if(octetValue < 0 || octetValue > 255){
            return ParseStatus::InvalidIPAddress;
        }
        octetCount++;
    }

    if(octetCount != 4){
        return ParseStatus::InvalidIPAddress;
    }

    event.severity = severity;
    event.failedAttempts = failedAttempts;
    event.sourceIP = sourceIP;

    return ParseStatus::Success;
}

void displayReport(
    ostream& output,
    int validCount,
    int invalidFormatCount,
    int invalidSeverityCount,
    int invalidAttemptsCount,
    int invalidIPAddressCount,
    int unknownErrorCount,
    const vector<int> &invalidLineNumbers
){

    int invalidCount = invalidFormatCount
                 + invalidSeverityCount
                 + invalidAttemptsCount
                 + invalidIPAddressCount
                 + unknownErrorCount;

    output << endl;
    output << "Valid Count: " << validCount << endl;
    output << "Invalid Format Count: " << invalidFormatCount << endl;
    output << "Invalid Severity Count: " << invalidSeverityCount << endl;
    output << "Invalid Attempts Count: " << invalidAttemptsCount << endl;
    output << "Invalid IP address Count: " << invalidIPAddressCount << endl;
    output << "Unknown Error Count: " << unknownErrorCount << endl;
    output << endl;

    output << "Total Invalid Count: " << invalidCount << endl;
        output << "\nInvalid records found on lines: ";

        for (int number : invalidLineNumbers) {
            output << number << " " ;
        }
    output << endl;
}

int main(){

    vector<int> invalidLineNumbers;
    
    ifstream file("security.log");

    string line;

    int validCount = 0;
    int invalidFormatCount = 0;
    int invalidSeverityCount = 0;
    int invalidAttemptsCount = 0;
    int invalidIPAddressCount = 0;
    int unknownErrorCount = 0;
    int lineNumber = 0;

    if(file.is_open()){
        while(getline(file, line)){

    lineNumber++;
    
    SecurityEvent event;
    
    ParseStatus status = parseRecord(line,event);
    
    switch (status) {
    case ParseStatus::Success:
        cout << "Record parsed Successfully" << endl;
        cout << "Severity: " << event.severity << endl;
        cout << "Failed Attempts: " << event.failedAttempts << endl;
        cout << "Source IP: " << event.sourceIP << endl;
        validCount++;
        break;

    case ParseStatus::InvalidFormat:
        cout << "Invalid Input Format!" << endl;
        invalidFormatCount++;
        break;

    case ParseStatus::InvalidSeverity:
        cout << "Invalid Severity Alert! " << endl;
        invalidSeverityCount++;
        break;

    case ParseStatus::InvalidAttempts:
        cout << "Invalid Total Attempts! " << endl;
        invalidAttemptsCount++;
        break;

    case ParseStatus::InvalidIPAddress:
        cout << "Invalid IP Address! " << endl;
        invalidIPAddressCount++;
        break;
    default:
        cout << "Unknown parsing error!" << endl;
        unknownErrorCount++;
        break;
}
            if (status != ParseStatus::Success) {
                    invalidLineNumbers.push_back(lineNumber);
            }
        }
    }
    else{
        cout << "File couldn't be opened" << endl;
        return 1;
    }
   file.close();

ofstream reportFile("security-report.txt", ios::trunc);
    
displayReport(cout,validCount,invalidFormatCount,invalidSeverityCount,invalidAttemptsCount,invalidIPAddressCount,unknownErrorCount,invalidLineNumbers);
    
 if (reportFile.is_open()) {
    displayReport(reportFile, validCount,
                  invalidFormatCount,
                  invalidSeverityCount,
                  invalidAttemptsCount,
                  invalidIPAddressCount,
                  unknownErrorCount,
                  invalidLineNumbers);

    reportFile.close();

    if (reportFile) {
        cout << "Report saved successfully!" << endl;
    }
    else {
        cout << "WARNING: Report writing failed!" << endl;
    }
}
else {
    cout << "WARNING: Couldn't save the report!" << endl;
}
        return 0;   
}
