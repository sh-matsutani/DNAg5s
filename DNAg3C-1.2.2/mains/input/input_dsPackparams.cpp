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
#include "input_dsPackparams.h"
using namespace  inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin

void dsPackparams::set(const bool& debug){
    COUT << "On dsPackparams ::" << endl;
    set("dsPackparams", debug);
}

//-------------------------------------------------------------------
// If the class dsPackparams or an item is not in the input file,
// the default value is used.
//-------------------------------------------------------------------
void dsPackparams::set(const string& scopename, const bool& debug){
    COUT << "On dsPackparams ::" << scopename << endl;
    bool found = iparams::scope(scopename);
    if (!found) {
        cerr << scopename << " cannot be found; the defaults are used. " 
             << endl;
    }
    if (!found || (!ipin("ds ", ds_, debug) && !ipin("ds=", ds_, debug))) 
                                   ds_ = 1.0e-5;
    if (!found || !ipin("ratioSub", ratioSub_, debug)) ratioSub_ = 0.01;
    if (!found || !ipin("dsSubMin", dsSubMin_, debug)) dsSubMin_ = 1.0e-12;
    if (!found || !ipin("gapDetour", gapDetour_, debug)) gapDetour_ = 0.02;
    if (!found || !ipin("ratioDetour", ratioDetour_, debug))
        ratioDetour_ = 4.0;
    if (!found || !ipin("dsDetourMax", dsDetourMax_, debug))
        dsDetourMax_ = 0.05;
    if (!found || !ipin("dsHeightMin", dsHeightMin_, debug))
        dsHeightMin_ = 0.01;
    if (!found || !ipin("nSubDetour", nSubDetour_, debug)) nSubDetour_ = 2000;
}

void dsPackparams::print() const {
    COUT << "ds          = " << ds_ << endl;
    COUT << "ratioSub    = " << ratioSub_ << endl;
    COUT << "dsSubMin    = " << dsSubMin_ << endl;
    COUT << "gapDetour   = " << gapDetour_ << endl;
    COUT << "ratioDetour = " << ratioDetour_ << endl;
    COUT << "dsDetourMax = " << dsDetourMax_ << endl;
    COUT << "dsHeightMin = " << dsHeightMin_ << endl;
    COUT << "nSubDetour  = " << nSubDetour_ << endl;
}

dsPackparams::dsPackparams(const dsPackparams& Ps) : jparams(Ps) {
    ds_          = Ps.ds_;
    ratioSub_    = Ps.ratioSub_;
    dsSubMin_    = Ps.dsSubMin_;
    gapDetour_   = Ps.gapDetour_;
    ratioDetour_ = Ps.ratioDetour_;
    dsDetourMax_ = Ps.dsDetourMax_;
    dsHeightMin_ = Ps.dsHeightMin_;
    nSubDetour_  = Ps.nSubDetour_;
}

void dsPackparams::operator=(const dsPackparams& Ps) {
    this->jparams::operator=(Ps);
    ds_          = Ps.ds_;
    ratioSub_    = Ps.ratioSub_;
    dsSubMin_    = Ps.dsSubMin_;
    gapDetour_   = Ps.gapDetour_;
    ratioDetour_ = Ps.ratioDetour_;
    dsDetourMax_ = Ps.dsDetourMax_;
    dsHeightMin_ = Ps.dsHeightMin_;
    nSubDetour_  = Ps.nSubDetour_;
}
