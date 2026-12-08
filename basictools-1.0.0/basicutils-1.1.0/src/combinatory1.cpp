#include <iostream>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
#include <cassert>

using namespace std;

#include "combinatory.h"


combinatory::combinatory() {
}

void combinatory::operator()(vector<int>& result,
                       const vector<int>& candidate,
                              const int&  ngene) const {
     vector<int> chosen;
     chosen.resize(0);
     comb(result, candidate, chosen, ngene);
}

void combinatory::comb(vector<int>& result,
                 const vector<int>& candidate,
                       vector<int>& chosen,
                         const int& igene) const {

    vector<int> newcandidate;
    if (chosen.size() == 0) {
        newcandidate = candidate;
    } else {
        newcandidate = pickup_crush(candidate, chosen[chosen.size() - 1]);
    }
    if (igene == 0) {
        attach(result, chosen);
        attach(result, newcandidate);
	return;
    } 
    for (int ic = 0; ic < newcandidate.size(); ic ++) {
        vector<int> newchosen = chosen;
        newchosen.push_back(newcandidate[ ic ]);
        comb(result, newcandidate, newchosen, igene - 1);
        newcandidate = pickup_crush(newcandidate, 
                                    newchosen[newchosen.size() - 1]);
    }
}

void combinatory::attach(vector<int>& attached, 
                   const vector<int>& newone) const {
    int iend = attached.size();
    attached.resize(iend + newone.size()); 
    for (int i = 0; i < newone.size(); i ++) {
        attached[iend + i] = newone[i];
    }
}

vector<int> combinatory::pickup_crush(const vector<int>& original, 
                                      const int&         ichoice) const {
    vector<int> crushed(original.size() - 1);
    for (int i = 0, j = 0; i < original.size(); i ++) {
        if (original[i] != ichoice) {
            crushed[j] = original[i];
            j ++;
        }
    }
    return crushed;
}

