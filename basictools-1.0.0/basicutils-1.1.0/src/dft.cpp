
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include "definition.h"

using namespace std;

#include "definition.h"
#include "dft.h"

//------------------------------------------------------------
//       dft
//-----------------------------------------------------------

dft::dft(const int& nd) {
    nd_ = nd;
    init(nd);
}

dft::dft(const dft& DFT) {
    nd_  = DFT.nd_;
    cos_ = DFT.cos_;
    sin_ = DFT.sin_;
    fr_  = DFT.fr_;
    fi_  = DFT.fi_;
}

void dft::setby(const int& nd) {
    nd_ = nd;
    init(nd);
}

void dft::operator()(const vector<double>& d) {
    forward(d);
}

vector<double> dft::r(const vector<double>& d) {
    forward(d);
    return fr_;
}

vector<double> dft::i(const vector<double>& d) {
    forward(d);
    return fr_;
}

vector<double> dft::abs( const vector<double>& d) {
    forward(d);
    return abs();
}

vector<double> dft::abs2(const vector<double>& d) {
    forward(d);
    return abs2();
}

void dft::inv(const vector<double>& fr, 
              const vector<double>& fi) {
    inverse(fr, fi);
}
vector<double> dft::inv_r(const vector<double>& fr, 
                          const vector<double>& fi) {
    inverse(fr, fi);
    return fr_;
}

vector<double> dft::inv_i(const vector<double>& fr,
                          const vector<double>& fi) {
    inverse(fr, fi);
    return fr_;
}

vector<double> dft::inv_abs(const vector<double>& fr,
                            const vector<double>& fi) {
    inverse(fr, fi);
    return abs();
}

vector<double> dft::inv_abs2(const vector<double>& fr,
                             const vector<double>& fi) {
    inverse(fr, fi);
    return abs2();
}

vector<double> dft::abs() const {
    vector<double> dens(nd_);
    for (int i = 0; i < nd_; i ++) {
        dens[i] = sqrt(fr_[i] * fr_[i] + fi_[i] * fi_[i]);
    }
    return dens;
}	
vector<double> dft::abs2()  const { 
    vector<double> dens2(nd_);
    for (int i = 0; i < nd_; i ++) {
        dens2[i] = (fr_[i] * fr_[i] + fi_[i] * fi_[i]);
    }
    return dens2;
}	

vector<double> dft::phase() const { 
    vector<double> phas(nd_);
    for (int i = 0; i < nd_; i ++) {
        phas[i] = atan2(fr_[i], fi_[i]);
    }
    return phas;
}	


//-------------------------------------
//           private
//-------------------------------------
void dft::init(const int& nd) {
    nd_ = nd;
    sin_.resize(nd_);
    cos_.resize(nd_);
    fi_.resize(nd_);
    fr_.resize(nd_);

    double dk = 2.0 * PI / (double)nd_;

    for(int id = 0; id < nd_; id++){
        sin_[id] = sin(dk *(double)id);     
        cos_[id] = cos(dk *(double)id);     
    }
}

void dft::fresh() {
    for(int i = 0; i < nd_; i ++){
        fr_[i] = 0.0;
        fi_[i] = 0.0;
    }
}

void dft::forward(const vector<double>& dr) {
    if (dr.size() != nd_) {
        init(dr.size());
    }
    double sqrtnd = sqrt(double(nd_));
    for(int i = 0; i < nd_; i ++){
        fr_[i] = 0.0;
        fi_[i] = 0.0;
        for(int j = 0; j < nd_; j ++){
            int k = (i * j) % nd_;
            fr_[i] += dr[j] * cos_[k] / sqrtnd;
            fi_[i] += dr[j] * sin_[k] / sqrtnd;
        }
    }
}

void dft::inverse(const vector<double>& dr,
                  const vector<double>& di) {
    if (dr.size() != nd_) {
        init(dr.size());
    }
    double sqrtnd = sqrt(double(nd_));
    for(int i = 0; i < nd_; i ++){
        fr_[i] = 0 ;
        fi_[i] = 0 ;
        for(int j = 0; j < nd_; j ++){
            int k = (i * j) % nd_;
            fr_[i] += (dr[j] * cos_[k] + di[j] * sin_[k])/ sqrtnd;
            fr_[i] += (di[j] * cos_[k] - dr[j] * sin_[k])/ sqrtnd;
        }
    }
}

