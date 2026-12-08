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
#include "input_InitCond.h"
using namespace  inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin

void InitCond::set(const bool& debug){
    COUT << "On InitCond ::" << endl;
    set("InitCond", debug);
}

void InitCond::set(const string& scopename, const bool& debug){
    COUT << "On InitCond ::" << scopename << endl;
    if (!iparams::scope(scopename)) {
        cerr << scopename << " cannot be found. " << endl;
        return;
    }
    if(!ipin("genus", genus_, debug)) genus_ =  5;
    phicor_.resize(genus_);
    ratio_.resize(genus_);
    ib_.resize(genus_);
    dir_.resize(genus_);
    for (int ig = 0; ig < genus_; ig ++) {
        {
        ostringstream fname;
        fname << "phicor[" << ig+1 << "]";
        if(!ipin(fname.str(), phicor_[ig], debug)) phicor_[ig] = 0.0;
        fname.flush();
	}
        {
        ostringstream fname;
        fname << "ratio[" << ig+1 << "]";
        if(!ipin(fname.str(), ratio_[ig], debug)) ratio_[ig] = 1.0;
        fname.flush();
	}
        {
        ostringstream fname;
        fname << "ib[" << ig+1 << "]";
        if(!ipin(fname.str(), ib_[ig], debug)) ib_[ig] = 1;
        fname.flush();
	}
        {
        ostringstream fname;
        fname << "dir[" << ig+1 << "]";
        if(!ipin(fname.str(), dir_[ig], debug)) dir_[ig] = 1.0;
        fname.flush();
	}
    }
}

void InitCond::print() const {
    COUT << "genus  = " << genus_   << endl;
    for (int ig = 0; ig < genus_; ig ++) 
        COUT << "phicor[" << ig+1 << "]  = " << phicor_[ig]   << endl;
    for (int ig = 0; ig < genus_; ig ++) 
        COUT << "ratio[" << ig+1 << "]  = " << ratio_[ig]   << endl;
    for (int ig = 0; ig < genus_; ig ++) 
        COUT << "dir[" << ig+1 << "]  = " << dir_[ig]   << endl;
    for (int ig = 0; ig < genus_; ig ++) 
        COUT << "ib[" << ig+1 << "]  = " << ib_[ig]   << endl;
}

InitCond::InitCond(const InitCond& ICs) : jparams(ICs) {
    genus_  = ICs.genus_;
    phicor_ = ICs.phicor_;
    ib_     = ICs.ib_;
    ratio_  = ICs.ratio_;
    dir_    = ICs.dir_;
}

void InitCond::operator=(const InitCond& ICs) {
    this->jparams::operator=(ICs);
    genus_  = ICs.genus_;
    phicor_ = ICs.phicor_;
    ib_     = ICs.ib_;
    ratio_  = ICs.ratio_;
    dir_    = ICs.dir_;
}


