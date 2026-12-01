#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
int alertCount = 0;
    ifstream file("04-file-handling/security.txt");

    string line;

    while(getline(file,line)){
        if(line.find("ALERT")!=string::npos){
		cout << line << endl;
		alertCount++;
}
}
cout << "Total alerts found:"<< alertCount << endl;

    file.close();

    return 0;
}
