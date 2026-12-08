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
#include "input_Hparams.h"
using namespace  inputdata;

#define ipin iparams::pin
#define iPin iparams::Pin

void Hparams::set(const bool& debug){
    COUT << "On Hparams ::" << endl;
    set("Hparams", debug);
}

void Hparams::set(const string& scopename, const bool& debug){
    COUT << "On Hparams ::" << scopename << endl;
    if (!iparams::scope(scopename)) {
        cerr << scopename << " cannot be found. " << endl;
        return;
    }
    if(!ipin("genus", genus_, debug)) genus_ =  5;
    k_.resize(genus_);
    pm_.resize(genus_);
    ibst_.resize(genus_);
    ibed_.resize(genus_);
    for (int ig = 0; ig < genus_; ig ++) {
        {
        ostringstream fname;
        fname << "k[" << ig+1 << "]";
        if(!ipin(fname.str(), k_[ig], debug)) k_[ig] = 0.0;
        fname.flush();
        }
        {
        ostringstream fname;
        fname << "pm[" << ig+1 << "]";
        if(!ipin(fname.str(), pm_[ig], debug)) pm_[ig] = 1.0;
        fname.flush();
        }
        {
        ostringstream fname;
        fname << "ibst[" << ig+1 << "]";
        if(!ipin(fname.str(), ibst_[ig], debug)) ibst_[ig] = 1;
        fname.flush();
        }
        {
        ostringstream fname;
        fname << "ibed[" << ig+1 << "]";
        if(!ipin(fname.str(), ibed_[ig], debug)) ibed_[ig] = 1;
        fname.flush();
        }
    }
    if(!ipin("type", type_, debug)) type_ =  0;
}

void Hparams::print() const {
    COUT << "genus  = " << genus_   << endl;
    for (int ig = 0; ig < genus_; ig ++) 
        COUT << "k[" << ig+1 << "]  = " << k_[ig]   << endl;
    for (int ig = 0; ig < genus_; ig ++) 
        COUT << "pm[" << ig+1 << "]  = " << pm_[ig]   << endl;
    for (int ig = 0; ig < genus_; ig ++) {
        COUT << "ibst[" << ig+1 << "]  = " << ibst_[ig]   << endl;
        COUT << "ibed[" << ig+1 << "]  = " << ibed_[ig]   << endl;
    }
    COUT << "type = " << type_   << endl;
}

Hparams::Hparams(const Hparams& HPs) : jparams(HPs) {
    genus_  = HPs.genus_;
    k_      = HPs.k_;
    pm_     = HPs.pm_;
    ibst_   = HPs.ibst_;
    ibed_   = HPs.ibed_;
    type_  = HPs.type_;
}

void Hparams::operator=(const Hparams& HPs) {
    this->jparams::operator=(HPs);
    genus_  = HPs.genus_;
    k_      = HPs.k_;
    pm_     = HPs.pm_;
    ibst_   = HPs.ibst_;
    ibed_   = HPs.ibed_;
    type_  = HPs.type_;
}


