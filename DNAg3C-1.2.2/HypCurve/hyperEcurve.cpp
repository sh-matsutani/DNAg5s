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
    Imphi_zero = Eps.Imphi_zero;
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
    ratioSub    = dsPack.ratioSub;
    dsSubMin    = dsPack.dsSubMin;
    gapDetour   = dsPack.gapDetour;
    ratioDetour = dsPack.ratioDetour;
    dsDetourMax = dsPack.dsDetourMax;
    dsHeightMin = dsPack.dsHeightMin;
    nSubDetour  = dsPack.nSubDetour;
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
    psii_      = Hcurve.psii_;
    K_         = Hcurve.K_;
    dphiC_     = Hcurve.dphiC_;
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
    phi_   = cmplex(phi0, 0.0);
    psii_  = cmplex(0.0, 0.0);
    dphiC_ = cmplex(0.0, 0.0);
    dir_   = dir0;
    k_     = kk;
    Eps_   = Eps0;
    recomp();
    Kcomp();
}

void hyperEcurve::operator=(const hyperEcurve&  Hcurve) {
    setby(Hcurve);
}

void hyperEcurve::recomp() { 
    sinphi_ = Sin(phi_);
    cosphi_ = Cos(phi_);
    sinphigm3_ = cmplex(1.0, 0.0);
    for (int ipow = 0; ipow < k_.g() - 3; ipow ++) {
        sinphigm3_ = sinphigm3_ * sinphi_;
    }
    sinphigm2_ = sinphigm3_ * sinphi_;
    sinphigm1_ = sinphigm2_ * sinphi_;
}

//-------------------------------------------------------------------
// DNAg3C: f_ang(phi) of the paper (the definition of f_ang):
//   prod_i (1 + pmk2_i sin^2 phi) / k1g^2   (pm = -1),
// and - prod_i (...) / k1g^2 for type 1 (Fig. 2(b) of MPAG 2024;
// type 1 is not treated in the paper).
//-------------------------------------------------------------------
cmplex hyperEcurve::fang() const {
    cmplex sinphi2 = sinphi_ * sinphi_;
    cmplex prod(1.0, 0.0);
    for (int ik = 1; ik <= k_.genus(); ik ++) {
        prod = prod * (cmplex(1.0, 0.0) + k_.pmk2(ik) * sinphi2);
    }
    if (k_.type() == 1) prod = - prod;
    return prod / (k_.k1g() * k_.k1g());
}

//-------------------------------------------------------------------
// DNAg3C: K = dir sqrt(f_ang(phi)) at the initial point (real phi).
// A small negative f_ang (phi slightly beyond a branch point) is
// replaced by zero^2.
//-------------------------------------------------------------------
void hyperEcurve::Kcomp() {
    cmplex fang0 = fang();
    double zero2 = Eps_.zero * Eps_.zero / (k_.k1g() * k_.k1g());
    if (fang0.x < zero2) fang0 = cmplex(zero2, 0.0);
    K_ = dir_ * Sqrt(fang0);
}

//-------------------------------------------------------------------
// DNAg3C: proceed (phi, psii, K).  No turning rule: K passes through
// zero at a branch point and changes its sign.
//-------------------------------------------------------------------
void hyperEcurve::proceedby(const cmplex& dphi, const cmplex& dpsii,
                            const cmplex& dK) {
    phi_   += dphi;
    psii_  += dpsii;
    K_     += dK;
    dphiC_  = dphi;
    recomp();
}

//-------------------------------------------------------------------
// DNAg3C: set (phi, K); used for the projection to the real structure
//-------------------------------------------------------------------
void hyperEcurve::stateset(const cmplex& phi, const cmplex& K) {
    phi_ = phi;
    K_   = K;
    recomp();
}

//-------------------------------------------------------------------
// DNAg3C: h(phi) = d f_ang(phi) / dphi of the paper (the WBD equation)
//-------------------------------------------------------------------
cmplex hyperEcurve::dfangdphi() const {
    cmplex sinphi2 = sinphi_ * sinphi_;
    cmplex sin2phi = 2.0 * sinphi_ * cosphi_;
    cmplex dprod(0.0, 0.0);
    for (int ik = 1; ik <= k_.genus(); ik ++) {
        cmplex dprodi = k_.pmk2(ik) * sin2phi;
        for (int jk = 1; jk <= k_.genus(); jk ++) {
            if (jk != ik) {
                dprodi = dprodi * (cmplex(1.0, 0.0) + k_.pmk2(jk) * sinphi2);
            }
        }
        dprod += dprodi;
    }
    if (k_.type() == 1) dprod = - dprod;
    return dprod / (k_.k1g() * k_.k1g());
}

//-------------------------------------------------------------------
// DNAg3C: |K^2 - f_ang(phi)|, a first integral of the flow
//-------------------------------------------------------------------
double hyperEcurve::Kresidual() const {
    return (K_ * K_ - fang()).abs();
}

//-------------------------------------------------------------------
// DNAg3C: dt_g, dt_{g-1}, dt_{g-2} of this point (as in DNAg5R):
//   dt_g     =  (1/2) sin^{g-1} phi        dphi / K,
//   dt_{g-1} =  (1/2) cos phi sin^{g-2} phi dphi / K,
//   dt_{g-2} = -(1/8) sin^{g-3} phi        dphi / K,
// with dphi = 2 K Wg ds; the argument Wg gives dt per ds.
//-------------------------------------------------------------------
dtPack hyperEcurve::dtbyW(const cmplex& Wg) const { 
    return dtPack(  sinphigm1_ * Wg, 
                    cosphi_ * sinphigm2_ * Wg,
                  - sinphigm3_ * Wg / 4.0);
}

//-------------------------------------------------------------------
//       elementary functions of a complex variable  (DNAg3C)
//-------------------------------------------------------------------
cmplex Sin(const cmplex& z) {
    return cmplex(cosh(z.y) * sin(z.x), sinh(z.y) * cos(z.x));
}

cmplex Cos(const cmplex& z) {
    return cmplex(cosh(z.y) * cos(z.x), - sinh(z.y) * sin(z.x));
}

cmplex Sqrt(const cmplex& z) {
    double r = sqrt(z.abs());
    if (r == 0.0) return cmplex(0.0, 0.0);
    double theta = 0.5 * atan2(z.y, z.x);
    return cmplex(r * cos(theta), r * sin(theta));
}
