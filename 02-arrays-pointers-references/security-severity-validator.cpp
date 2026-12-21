
#include <iostream>
#include <stdexcept>
using namespace std;

int main() {
    int severity;

    cout << "Enter Severity Score: ";
    cin >> severity;

    try {
        if (severity < 1 || severity > 10) {
            throw invalid_argument("Severity must be between 1 and 10");
        }

        cout << "Severity accepted!" << endl;
    }
    catch (const invalid_argument &e) {
        cout << "Invalid Input: " << e.what() << endl;
    }

    cout << "Validation Completed" << endl;

    return 0;
}
