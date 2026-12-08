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
    // dphi_nghd and dphi_restrt shift phi at the turning by an amount
    // independent of ds; their defaults are as small as the round-off
    // so that the Euler step converges as ds -> 0.
    const double dphiTurnDefault = 1.0e-14;
    if (!found || !ipin("zero", zero_, debug)) zero_ = 1.0e-5;
    if (!found || !ipin("dphi_nghd", dphi_nghd_, debug))
        dphi_nghd_ = dphiTurnDefault;
    if (!found || !ipin("dphi_restrt", dphi_restrt_, debug))
        dphi_restrt_ = dphiTurnDefault;
}

void Epsparams::print() const {
    COUT << "zero        = " << zero_ << endl;
    COUT << "dphi_nghd   = " << dphi_nghd_ << endl;
    COUT << "dphi_restrt = " << dphi_restrt_ << endl;
}

Epsparams::Epsparams(const Epsparams& Ps) : jparams(Ps) {
    zero_        = Ps.zero_;
    dphi_nghd_   = Ps.dphi_nghd_;
    dphi_restrt_ = Ps.dphi_restrt_;
}

void Epsparams::operator=(const Epsparams& Ps) {
    this->jparams::operator=(Ps);
    zero_        = Ps.zero_;
    dphi_nghd_   = Ps.dphi_nghd_;
    dphi_restrt_ = Ps.dphi_restrt_;
}
