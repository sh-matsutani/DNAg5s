#include <iostream>
#include <cstdlib>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
#include <cassert>
#include <iomanip>

using namespace std;

#include "definition.h"
#include "utils.h"
#include "cmplex.h"
#include "hyperEcurve.h"

//-------------------------------------------------------------------
//       coeffk
//-------------------------------------------------------------------
coeffk::coeffk(const coeffk&  kk) {
    setby(kk);
}

coeffk::coeffk(const vector<double>& kk,  const vector<double>& pm0,
               const vector<double>& phib,
               const int&  ibst0, const int&  ibed0, const int& type0) {
    setby(kk, pm0, phib, ibst0, ibed0, type0);
}

void coeffk::setby(const coeffk&  kk) {
    genus_ = kk.genus_;
    o_     = kk.o_;
    pm_    = kk.pm_;
    pmk2_  = kk.pmk2_;
    phib_  = kk.phib_;
    k1g_   = kk.k1g_;
    phip_  = kk.phip_;
    phim_  = kk.phim_;
    ibp_   = kk.ibp_;
    ibm_   = kk.ibm_;
    type_  = kk.type_;
}

void coeffk::setby(const vector<double>& kk,  const vector<double>& pm,
                   const vector<double>& phiB,
                   const int& ibst, const int& ibed, const int& type) {
    genus_ = kk.size();
    o_     = kk;
    pm_    = pm;
    phib_  = phiB;
    pmk2_setby(kk, pm);
    k1g_setby(kk);
    type_  = type;
    ibm_   = ibst;
    ibp_   = ibed;
    phim_  = phib(ibst); // Assume kj > kj+1
    phip_  = phib(ibed); // Assume kj > kj+1
    cout << "phim_ phip " << phim_ << ", " << phip_ << endl;
    if (phip_ < phim_) {
       double phitmp = phip_;
       phip_ = phim_;
       phim_ = phitmp;
       int    ibtmp = ibp_;
       ibp_ = ibm_;
       ibm_ = ibtmp;
    }
}

void coeffk::operator=(const coeffk& kk) {
    setby(kk);
}

double coeffk::phi_ratio(const double& ratio) const {
    double phic = (phip_ + phim_) / 2.0;
    double dphi =  phip_ - phic;
    return phic + ratio * dphi;
}

void coeffk::pmk2_setby(const vector<double>& kk, const vector<double>& pm) {
    pmk2_.resize(genus_);
    for (uint ik = 0; ik < genus_; ik ++) {
        pmk2_[ik] = pm[ik] * kk[ik] * kk[ik];
        cout << "pmk2[" << ik << "] : " << pmk2_[ik] << endl;
    }
}

void coeffk::k1g_setby(const vector<double>& kk) {
    k1g_ = 1.0;
    for (uint ik = 0; ik < genus_; ik ++) {
        k1g_ *= kk[ik];
    }
}

//-------------------------------------------------------------------
//       Epsparams
//-------------------------------------------------------------------
Epsparams::Epsparams(const Epsparams&  Eps) {
    setby(Eps);
}

void Epsparams::setby(const Epsparams&  Eps) {
    zero       = Eps.zero;
    s_roundoff = Eps.s_roundoff;
}

void Epsparams::operator=(const Epsparams&  Eps) {
    setby(Eps);
}

//-------------------------------------------------------------------
//       dsPackparams
//-------------------------------------------------------------------
dsPackparams::dsPackparams(const dsPackparams&  dsPack) {
    setby(dsPack);
}

void dsPackparams::setby(const dsPackparams&  dsPack) {
    ratioSub = dsPack.ratioSub;
    dsSubMin = dsPack.dsSubMin;
}

void dsPackparams::operator=(const dsPackparams&  dsPack) {
    setby(dsPack);
}


//-------------------------------------------------------------------
//       hyperEcurve
//-------------------------------------------------------------------
//
hyperEcurve::hyperEcurve(const hyperEcurve&  Hcurve) {
    setby(Hcurve);
}

hyperEcurve::hyperEcurve(const double& phi0, const double&  dir0, 
                         const coeffk& kk,   const Epsparams& Eps0) {
    setby(phi0, dir0, kk, Eps0);
}

void hyperEcurve::setby(const hyperEcurve&  Hcurve) {
    phi_       = Hcurve.phi_;
    phii_      = Hcurve.phii_;
    dphiC_     = Hcurve.dphiC_;
    K_         = Hcurve.K_;
    dir_       = Hcurve.dir_;
    sinphi_    = Hcurve.sinphi_;
    cosphi_    = Hcurve.cosphi_;
    sinphigm1_ = Hcurve.sinphigm1_;
    sinphigm2_ = Hcurve.sinphigm2_;
    sinphigm3_ = Hcurve.sinphigm3_;
    k_         = Hcurve.k_;
    Eps_       = Hcurve.Eps_;
}

void hyperEcurve::setby(const double& phi0, const double&  dir0, 
                        const coeffk& kk,   const Epsparams& Eps0) {
    phi_   = phi0;
    phii_  = 0.0;
    dir_   = dir0;
    dphiC_ = cmplex(0.0, 0.0);
    k_     = kk;
    Eps_   = Eps0;
    recomp();
    Kcomp();
}

void hyperEcurve::operator=(const hyperEcurve&  Hcurve) {
    setby(Hcurve);
}

//-------------------------------------------------------------------
// sin phi, cos phi and sin^{g-1,g-2,g-3} phi at the present phi
//-------------------------------------------------------------------
void hyperEcurve::recomp() { 
    sinphi_ = sin(phi_);
    cosphi_ = cos(phi_);
    sinphigm3_ = 1.0;
    for (int ipow = 0; ipow < k_.g() - 3; ipow ++) sinphigm3_ *= sinphi_;
    sinphigm2_ = sinphigm3_ * sinphi_;
    sinphigm1_ = sinphigm2_ * sinphi_;
}

//-------------------------------------------------------------------
// K = dir sqrt(f_ang(phi)) of the paper (the definition of f_ang) at the
// initial point, computed as dir sqrt(prod_i (1 + pmk2_i sin^2 phi))
// / (k_1 ... k_g)  (pmk2_i = - k_i^2).  A negative value under the
// square root (phi slightly outside the arc) is replaced by zero^2.
//-------------------------------------------------------------------
void hyperEcurve::Kcomp() {
    double sinphi2 = sinphi_ * sinphi_;
    double numall  = 1.0;
    for (int ik = 1; ik <= k_.genus(); ik ++) {
        numall *= 1.0 + k_.pmk2(ik) * sinphi2;
    }
    if (numall < 0.0) numall = Eps_.zero * Eps_.zero;
    K_ = dir_ * sqrt(numall) / k_.k1g();
}

//-------------------------------------------------------------------
// proceed (phi, phii, K) by (dphiC, dK).  No turning rule: K passes
// through zero at a branch point and changes its sign.
//-------------------------------------------------------------------
void hyperEcurve::proceedby(const cmplex& dphiC, const double& dK) {
    phi_   += dphiC.x;
    phii_  += dphiC.y;
    K_     += dK;
    dphiC_  = dphiC;
    if (K_ >= 0.0) dir_ =  1.0;
    else           dir_ = -1.0;
    recomp();
}

//-------------------------------------------------------------------
// h(phi) = d f_ang(phi) / dphi of the paper (the WBD equation),
// so that dK/ds = h(phi) Wg when dphi/ds = 2 K Wg.
//-------------------------------------------------------------------
double hyperEcurve::dfangdphi() const {
    double sinphi2  = sinphi_ * sinphi_;
    double sin2phi  = 2.0 * sinphi_ * cosphi_;
    double dprod    = 0.0;
    for (int ik = 1; ik <= k_.genus(); ik ++) {
        double dprodi = k_.pmk2(ik) * sin2phi;
        for (int jk = 1; jk <= k_.genus(); jk ++) {
            if (jk != ik) dprodi *= 1.0 + k_.pmk2(jk) * sinphi2;
        }
        dprod += dprodi;
    }
    return dprod / (k_.k1g() * k_.k1g());
}

//-------------------------------------------------------------------
// f_ang(phi) = prod_i (1 + pmk2_i sin^2 phi) / (k_1 ... k_g)^2
// of the paper (the definition of f_ang).
//-------------------------------------------------------------------
double hyperEcurve::fang() const {
    double sinphi2 = sinphi_ * sinphi_;
    double prod    = 1.0;
    for (int ik = 1; ik <= k_.genus(); ik ++) {
        prod *= 1.0 + k_.pmk2(ik) * sinphi2;
    }
    return prod / (k_.k1g() * k_.k1g());
}

//-------------------------------------------------------------------
// K^2 - f_ang(phi), a first integral of the flow
// (zero for the exact solution).
//-------------------------------------------------------------------
double hyperEcurve::Kresidual() const {
    return K_ * K_ - fang();
}

//-------------------------------------------------------------------
// dt_g, dt_{g-1}, dt_{g-2} of this point (the paper):
//   dt_g     =  (1/2) sin^{g-1} phi        dphi / K,
//   dt_{g-1} =  (1/2) cos phi sin^{g-2} phi dphi / K,
//   dt_{g-2} = -(1/8) sin^{g-3} phi        dphi / K.
// For dphi = 2 K Wg ds (the s-flow) they are given per ds by the
// argument Wg without division by K.  Summed over the points,
// dt_g = ds and dt_{g-1} = dt_{g-2} = 0 for the exact s-flow.
//-------------------------------------------------------------------
dtPack hyperEcurve::dtbyW(const double& Wg) const { 
    return dtPack(  sinphigm1_ * Wg, 
                    cosphi_ * sinphigm2_ * Wg,
                  - sinphigm3_ * Wg / 4.0);
}
