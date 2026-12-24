
#include <iostream>
#include <stdexcept>
#include <limits>

using namespace std;

int main() {

    int severity, failedAttempts;

    // Validate severity input type
    while (true) {

        cout << "Enter Severity Score (1-10): ";
        cin >> severity;

        if (cin.fail()) {
            cout << "Invalid Input Type! Digits only.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        break;
    }

    // Validate failed attempts input type
    while (true) {

        cout << "Enter Failed Attempts (0-1000): ";
        cin >> failedAttempts;

        if (cin.fail()) {
            cout << "Invalid Input Type! Digits only.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        break;
    }

    // Validate numeric ranges
    try {

        if (severity < 1 || severity > 10) {
            throw invalid_argument(
                "Severity must be between 1 and 10."
            );
        }

        if (failedAttempts < 0 || failedAttempts > 1000) {
            throw out_of_range(
                "Failed attempts must be between 0 and 1000."
            );
        }

        cout << "\nValidation Successful!\n";
        cout << "Severity: " << severity << '\n';
        cout << "Failed Attempts: " << failedAttempts << '\n';

    }
    catch (const invalid_argument &e) {
        cout << "Validation Error: " << e.what() << '\n';
    }
    catch (const out_of_range &e) {
        cout << "Range Error: " << e.what() << '\n';
    }
    catch (...) {
        cout << "Unknown Exception Occurred!\n";
    }

    return 0;
}
