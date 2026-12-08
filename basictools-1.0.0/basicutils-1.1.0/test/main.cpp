#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

#include "definition.h"
#include "combinatory.h"

int main()
{
    FILE *iop;
    iop = fopen("cout2.csv", "w");

    vector<int> data(5);
    for (int i = 0; i < 5; i ++) {
        data[i] = i + 1;
    }
    combinatory comb;
    vector<int> result;

    result.resize(0);
    comb(result, data, 0);
    cout << "0 ::: " << endl;
    for (int i = 0; i < result.size(); i ++) {
       if (i % 5 == 0) cout << endl;
       cout << result[i] << ", ";
    }
    cout << endl;
    cout << endl;

    cout << "1 ::: " << endl;
    result.resize(0);
    comb(result, data, 1);
    for (int i = 0; i < result.size(); i ++) {
       if (i % 5 == 0) cout << endl;
       cout << result[i] << ", ";
    }
    cout << endl;
    cout << endl;

    result.resize(0);
    cout << "2 ::: " << endl;
    comb(result, data, 2);
    for (int i = 0; i < result.size(); i ++) {
       if (i % 5 == 0) cout << endl;
       cout << result[i] << ", ";
    }
    cout << endl;
    cout << endl;

    result.resize(0);
    cout << "3 ::: " << endl;
    comb(result, data, 3);
    for (int i = 0; i < result.size(); i ++) {
       if (i % 5 == 0) cout << endl;
       cout << result[i] << ", ";
    }
    cout << endl;
    cout << endl;

    result.resize(0);
    cout << "4 ::: " << endl;
    comb(result, data, 4);
    for (int i = 0; i < result.size(); i ++) {
       if (i % 5 == 0) cout << endl;
       cout << result[i] << ", ";
    }
    cout << endl;
    cout << endl;

    result.resize(0);
    cout << "5 ::: " << endl;
    comb(result, data, 5);
    for (int i = 0; i < result.size(); i ++) {
       if (i % 5 == 0) cout << endl;
       cout << result[i] << ", ";
    }
    cout << endl;
    cout << endl;

}
