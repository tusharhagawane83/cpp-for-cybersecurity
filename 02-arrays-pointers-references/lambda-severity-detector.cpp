#include <iostream>
using namespace std;

int main() {

    auto isHighSeverity = [](int severity) {
        return severity >= 7;
    };

    int severity[] = {3, 8, 5, 9, 6};

    for (int i = 0; i < 5; i++) {
        if (isHighSeverity(severity[i])) {
            cout << severity[i] << " is high severity." << endl;
        }
    }

    return 0;
}
