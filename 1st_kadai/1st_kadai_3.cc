#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main(void)
{
    int x, y;

    cin >> x >> y;
    cout << x + y << endl;

    ifstream file("input.txt");
    if (!file) {
        cout << "ファイルが開きません" << endl;
        exit(1);
    }

    string word;
    file >> word;
    file.close();

    ofstream output("output.txt");
    if (!output) {
        cout << "ファイルが開きません" << endl;
        exit(1);
    }

    output << word << endl;
    output.close();

    return 0;
}