
#include <iostream>
#include <stdexcept>
using namespace std;

int main() {

    int choice;

    cout << "Enter test case (1-3): ";
    cin >> choice;

    try {
        if (choice == 1) {
            throw invalid_argument("Invalid security input");
        }
        else if (choice == 2) {
            throw out_of_range("Security value out of range");
        }
        else if (choice == 3) {
            throw 404;
        }
        else {
            cout << "No exception occurred!" << endl;
        }
    }
    catch (const invalid_argument &e) {
        cout << "Input Error: " << e.what() << endl;
    }
    catch (const out_of_range &e) {
        cout << "Range Error: " << e.what() << endl;
    }
    catch (...) {
        cout << "Unknown exception occurred!" << endl;
    }

    cout << "Program continues normally." << endl;

    return 0;
}
