#include <iostream>
#include <stdio.h>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>


using namespace std;

#include "definition.h"
#include "basicutils.h"
#include "iparams.h"
#include "input_def.h"
using namespace  input;
#include "input_Epsparams.h"
using namespace  inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin

void Epsparams::set(const bool& debug){
    COUT << "On Epsparams ::" << endl;
    set("Epsparams", debug);
}

//-------------------------------------------------------------------
// If the class Epsparams or an item is not in the input file,
// the default value is used.
//-------------------------------------------------------------------
void Epsparams::set(const string& scopename, const bool& debug){
    COUT << "On Epsparams ::" << scopename << endl;
    bool found = iparams::scope(scopename);
    if (!found) {
        cerr << scopename << " cannot be found; the defaults are used. " 
             << endl;
    }
    if (!found || !ipin("zero", zero_, debug)) zero_ = 1.0e-5;
    if (!found || !ipin("s_roundoff", s_roundoff_, debug))
        s_roundoff_ = 1.0e-12;
    if (!found || !ipin("Imphi_zero", Imphi_zero_, debug))
        Imphi_zero_ = 1.0e-10;
}

void Epsparams::print() const {
    COUT << "zero       = " << zero_ << endl;
    COUT << "s_roundoff = " << s_roundoff_ << endl;
    COUT << "Imphi_zero = " << Imphi_zero_ << endl;
}

Epsparams::Epsparams(const Epsparams& Ps) : jparams(Ps) {
    zero_       = Ps.zero_;
    s_roundoff_ = Ps.s_roundoff_;
    Imphi_zero_ = Ps.Imphi_zero_;
}

void Epsparams::operator=(const Epsparams& Ps) {
    this->jparams::operator=(Ps);
    zero_       = Ps.zero_;
    s_roundoff_ = Ps.s_roundoff_;
    Imphi_zero_ = Ps.Imphi_zero_;
}
