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
#include "basicutils.h"
#include "cmplex.h"
#include "hyperEcurve.h"
#include "hyperEcurves.h"


//-------------------------------------------------------------------
//       hyperEcurves
//-------------------------------------------------------------------
hyperEcurves::hyperEcurves(const hyperEcurves&  SgX) {
    setby(SgX);
}

void hyperEcurves::operator=(const hyperEcurves&  SgX) {
    setby(SgX);
}

void hyperEcurves::setby(const hyperEcurves&  SgX) {
    genus_    = SgX.genus_;
    X_        = SgX.X_;
    Wg_       = SgX.Wg_;
    Wgm1_     = SgX.Wgm1_;
    dphijr_   = SgX.dphijr_;
    dphiji_   = SgX.dphiji_;
    dtj_      = SgX.dtj_;
    phiC_     = SgX.phiC_;
    dphiC_    = SgX.dphiC_;
    ddphiC_   = SgX.ddphiC_;
    dphiCds_  = SgX.dphiCds_;
    dt_       = SgX.dt_;
    k_        = SgX.k_;
    Eps_      = SgX.Eps_;
}

void hyperEcurves::setby(const vector<hyperEcurve>& Xs,
                         const cmplex&    phiC,
                         const cmplex&    dphiC,
                         const cmplex&    ddphiC) {
    genus_    = Xs.size();
    X_        = Xs;
    phiC_     = phiC;
    dphiC_    = dphiC;
    ddphiC_   = ddphiC;
    Wg_.resize(genus_);
    Wgm1_.resize(genus_);
    dphijr_.resize(genus_);
    dphiji_.resize(genus_);
    dtj_.resize(genus_);
    dt_       = dtPack();
    k_        = X(1).k();
    Eps_      = X(1).Eps();
    W_recomp();
    dphiCds_recomp();
}

//-------------------------------------------------------------------
// The last two columns of the matrix cW of the paper,
//   Wg_j   = cW_{j,g}   =   cos(sum') / prod sin,
//   Wgm1_j = cW_{j,g-1} = - sin(sum') / prod sin,
// sum' = sum_{i != j} phi_i, prod sin = prod_{i != j} sin(phi_j - phi_i)
// (j and i of the paper are jX and iX).
//-------------------------------------------------------------------
void hyperEcurves::W_recomp() {
    for (int jX = 1; jX <= genus_; jX ++) {
        double sumphi = 0.0;
        double prodsin = 1.0;
        for (int iX = 1; iX <= genus_; iX ++) {
            if (iX == jX) continue;
            sumphi  += X(iX).phi();
            prodsin *= sin(X(jX).phi() - X(iX).phi());
        }
        Wg(jX)   =   cos(sumphi) / prodsin;
        Wgm1(jX) = - (sin(sumphi) / prodsin);
    }
}

//-------------------------------------------------------------------
// sum_j d(phi_j, phii_j)/ds = sum_j (2 K_j Wg_j, 2 K_j Wgm1_j)
//-------------------------------------------------------------------
void hyperEcurves::dphiCds_recomp() {
    dphiCds_ = cmplex(0.0, 0.0);
    for (int iX = 1; iX <= genus_; iX ++) {
        dphiCds_ += cmplex(2.0 * X(iX).K() * Wg(iX), 
                           2.0 * X(iX).K() * Wgm1(iX));
    }
}

//-------------------------------------------------------------------
// One Euler step with the step ds from SgXold:
//   phi_j  += 2 K_j Wg_j ds       (with the turning rule),
//   phii_j += 2 K_j Wgm1_j ds,
//   t      += dt of the paper,
// all evaluated at SgXold.
//-------------------------------------------------------------------
void hyperEcurves::updatedby(const hyperEcurves& SgXold, double& ds) {
    X_      = SgXold.X_;
    ddphiC_ = SgXold.dphiC_;
    W_recomp();
    dphiCds_recomp();
    dphiC_  = cmplex(0.0, 0.0);
    dt_     = dtPack();
    for (int iX = 1; iX <= genus_; iX ++) {
        double Wgds = Wg(iX) * ds;
        dtj(iX)     = X(iX).dtbyW(Wgds);
        dt_        += dtj(iX);
        dphijr(iX)  = X(iX).renormalizes(2.0 * X(iX).K() * Wgds);
        dphiji(iX)  = 2.0 * X(iX).K() * Wgm1(iX) * ds;
    }
    for (int iX = 1; iX <= genus_; iX ++) {
        X(iX)  += cmplex(dphijr(iX), dphiji(iX));
        dphiC_ += cmplex(dphijr(iX), dphiji(iX));
    }
    phiC_ += dphiC_;
}

//-------------------------------------------------------------------
// max_j |K_j^2 - K(phi_j)^2|  (check of the accuracy)
//-------------------------------------------------------------------
double hyperEcurves::Kresidualmax() const {
    double resmax = 0.0;
    for (int iX = 1; iX <= genus_; iX ++) {
        double res = X(iX).Kresidual();
        if (res < 0.0) res = - res;
        if (res > resmax) resmax = res;
    }
    return resmax;
}
