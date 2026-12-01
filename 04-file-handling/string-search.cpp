#include <iostream>
#include <string>
using namespace std;

int main() {

    string message = "WARNING: FAILED login attempt detected";

    
if (message.find("FAILED") != string::npos) {
    cout << "Suspicious activity detected!" << endl;
}
else {
    cout << "No suspicious activity found." << endl;
}


    return 0;
}
