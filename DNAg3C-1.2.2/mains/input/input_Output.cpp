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
#include "input_Output.h"
using namespace  inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin


void Output::set(const bool& debug){
    set("Output", debug);
}

void Output::set(const string& scopename, const bool& debug){
    if (!iparams::scope(scopename)) {
        cerr << scopename << " cannot be found. " << endl;
        return;
    }
    if(!ipin("filehead",  filehead_,  debug)) filehead_  = string("dataOO");
    if(!ipin("Nterminal", Nterminal_, debug)) Nterminal_ = 100;
    if(!ipin("interval",  interval_,  debug)) interval_  = 1;
    if(!ipin("Dinterval", Dinterval_, debug)) Dinterval_  = interval_;
    if(!ipin("istart",    istart_,    debug)) istart_    = 0;
    if(!ipin("iend",      iend_,      debug)) iend_      = Nterminal_;
    if(!ipin("precision", precision_, debug)) precision_ = string("NFINE");
    string headerOnOff;
    if(!ipin("header",    headerOnOff, debug)) headerOnOff = string("OFF");
    header_ = (headerOnOff == string("ON"));
}

void Output::print() const {
    cout << "Output:  " << endl;
    cout << "filehead  = " << filehead_ << endl;
    cout << "Nterminal = " << Nterminal_ << endl;
    cout << "interval  = " << interval_ << endl;
    cout << "Dinterval = " << Dinterval_ << endl;
    cout << "istart    = " << istart_ << endl;
    cout << "iend      = " << iend_ << endl;
    cout << "precision = " << precision_ << endl;
    cout << "header    = " << (header_ ? "ON" : "OFF") << endl;
}

Output::Output(const Output& Oparams) :
     jparams(Oparams.file_, Oparams.debug_) {
    filehead_  = Oparams.filehead_;
    Nterminal_ = Oparams.Nterminal_;
    interval_  = Oparams.interval_;
    Dinterval_ = Oparams.Dinterval_;
    istart_    = Oparams.istart_;
    iend_      = Oparams.iend_;
    precision_ = Oparams.precision_;
    header_    = Oparams.header_;
}

void Output::operator=(const Output& Oparams) {
    this->jparams::operator=(Oparams);
    filehead_  = Oparams.filehead_;
    Nterminal_ = Oparams.Nterminal_;
    interval_  = Oparams.interval_;
    Dinterval_ = Oparams.Dinterval_;
    istart_    = Oparams.istart_;
    iend_      = Oparams.iend_;
    precision_ = Oparams.precision_;
    header_    = Oparams.header_;
}


