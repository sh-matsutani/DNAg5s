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
//       dods
//-------------------------------------------------------------------
void dods::resize(const int& g) {
    phir.resize(g);
    phii.resize(g);
    K.resize(g);
    t.resize(g);
}

//-------------------------------------------------------------------
//       hyperEcurves
//-------------------------------------------------------------------
//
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
    dKj_      = SgX.dKj_;
    dtj_      = SgX.dtj_;
    nsub_     = SgX.nsub_;
    phiC_     = SgX.phiC_;
    dphiC_    = SgX.dphiC_;
    ddphiC_   = SgX.ddphiC_;
    dphiCds_  = SgX.dphiCds_;
    dt_       = SgX.dt_;
    k_        = SgX.k_;
    Eps_      = SgX.Eps_;
    dsPack_   = SgX.dsPack_;
}

void hyperEcurves::setby(const vector<hyperEcurve>& Xs,
                         const cmplex&    phiC,
                         const cmplex&    dphiC,
                         const cmplex&    ddphiC,
                         const dsPackparams& dsPack0) {
    genus_    = Xs.size();
    X_        = Xs;
    phiC_     = phiC;
    dphiC_    = dphiC;
    ddphiC_   = ddphiC;
    Wg_.resize(genus_);
    Wgm1_.resize(genus_);
    dphijr_.resize(genus_);
    dphiji_.resize(genus_);
    dKj_.resize(genus_);
    dtj_.resize(genus_);
    nsub_     = 1;
    k_        = X(1).k();
    Eps_      = X(1).Eps();
    dsPack_   = dsPack0;
    recomp();
    dphiCds_recomp();
}

void hyperEcurves::recomp() {
    W_recomp();
}

//-------------------------------------------------------------------
// Advance by ds.  [s, s + ds] is divided into Runge-Kutta substeps
// dsSub; dsSub is chosen so that every point moves at most ratioSub
// times its distance |sin(phi_j - phi_i)| to the nearest other point
// (substepsize()).  ds itself is not changed, so that s = itime ds
// as in the output.
//-------------------------------------------------------------------
void hyperEcurves::updatedby(const hyperEcurves& SgXold, double& ds) {
    const double dsend = ds * (1.0 - Eps_.s_roundoff);
    vector<hyperEcurve> Xsub = SgXold.X();
    vector<dtPack> dtSum(genus_);

    X_ = SgXold.X();
    recomp();
    double sdone = 0.0;
    int    nsub  = 0;
    while (sdone < dsend) {
        double dsSub = substepsize(ds - sdone);
        rk4stepby(Xsub, dsSub);
        for (int iX = 1; iX <= genus_; iX ++) {
            dtSum[iX - 1] += dtj(iX);
        }
        Xsub   = X_;
        sdone += dsSub;
        nsub ++;
    }

    ddphiC_ = SgXold.dphiC_;
    phiC_   = SgXold.phiC_;
    dphiC_  = cmplex(0.0, 0.0);
    dt_     = dtPack();
    for (int iX = 1; iX <= genus_; iX ++) {
        dphijr(iX) = X(iX).phi()  - SgXold.X(iX).phi();
        dphiji(iX) = X(iX).phii() - SgXold.X(iX).phii();
        dKj(iX)    = X(iX).K()    - SgXold.X(iX).K();
        dtj(iX)    = dtSum[iX - 1];
        dphiC_    += cmplex(dphijr(iX), dphiji(iX));
        dt_       += dtj(iX);
    }
    nsub_   = nsub;
    phiC_  += dphiC_;
    return;
}

//-------------------------------------------------------------------
// Runge-Kutta substep at the present configuration:
//   dsSub = min(dsSubMax, ratioSub min_j gap_j / |dphi_j/ds|),
//   gap_j = min_{i != j} |sin(phi_j - phi_i)|,
// and dsSub >= dsSubMin.  Usually dsSub = dsSubMax = ds.  dsSub
// becomes smaller only when two points come close to each other,
// where d phi_j / ds changes on the scale of gap_j.
//-------------------------------------------------------------------
double hyperEcurves::substepsize(const double& dsSubMax) const {
    double dsSub = dsSubMax;
    for (int jX = 1; jX <= genus_; jX ++) {
        double dphids = fabs(2.0 * Wg(jX) * X(jX).K());
        if (dphids <= 0.0) continue;
        double gap = 1.0;
        for (int iX = 1; iX <= genus_; iX ++) {
            if (iX == jX) continue;
            double gapij = fabs(sin(X(jX).phi() - X(iX).phi()));
            if (gapij < gap) gap = gapij;
        }
        double dsSubj = dsPack_.ratioSub * gap / dphids;
        if (dsSubj < dsSub) dsSub = dsSubj;
    }
    if (dsSub < dsPack_.dsSubMin) dsSub = dsPack_.dsSubMin;
    return dsSub;
}

//-------------------------------------------------------------------
// One step of the classical Runge-Kutta method for the WBD equation
// with the step dsSub.  The gauge part phii_j and dt of the
// point j are advanced in the same step.
//-------------------------------------------------------------------
void hyperEcurves::rk4stepby(const vector<hyperEcurve>& Xold,
                             const double&              dsSub) {
    dods V1;
    dods V2;
    dods V3;
    dods V4;
    V1.resize(genus_);
    V2.resize(genus_);
    V3.resize(genus_);
    V4.resize(genus_);

    X_ = Xold;
    recomp();
    dods_recomp(V1);
    stage_setby(Xold, V1, 0.5 * dsSub);
    dods_recomp(V2);
    stage_setby(Xold, V2, 0.5 * dsSub);
    dods_recomp(V3);
    stage_setby(Xold, V3, dsSub);
    dods_recomp(V4);

    dphiC_  = cmplex(0.0, 0.0);
    dt_     = dtPack();
    double dsSub6 = dsSub / 6.0;
    for (int iX = 1; iX <= genus_; iX ++) {
        dphijr(iX) = dsSub6 * (V1.phir[iX - 1] + 2.0 * V2.phir[iX - 1]
                             + 2.0 * V3.phir[iX - 1] + V4.phir[iX - 1]);
        dphiji(iX) = dsSub6 * (V1.phii[iX - 1] + 2.0 * V2.phii[iX - 1]
                             + 2.0 * V3.phii[iX - 1] + V4.phii[iX - 1]);
        dKj(iX)    = dsSub6 * (V1.K[iX - 1] + 2.0 * V2.K[iX - 1]
                             + 2.0 * V3.K[iX - 1] + V4.K[iX - 1]);
        dtj(iX)    = dsSub6 * (V1.t[iX - 1] + 2.0 * V2.t[iX - 1]
                             + 2.0 * V3.t[iX - 1] + V4.t[iX - 1]);
        X(iX)      = Xold[iX - 1];
        X(iX).proceedby(cmplex(dphijr(iX), dphiji(iX)), dKj(iX));
        dphiC_    += cmplex(dphijr(iX), dphiji(iX));
        dt_       += dtj(iX);
    }
    recomp();
    dphiCds_recomp();
}

//-------------------------------------------------------------------
// The last two columns of the matrix cW of the paper,
//   Wg_j   = cW_{j,g}
//          =   cos(sum_{i != j} phi_i) / prod_{i != j} sin(phi_j - phi_i),
//   Wgm1_j = cW_{j,g-1}
//          = - sin(sum_{i != j} phi_i) / prod_{i != j} sin(phi_j - phi_i),
// so that d phi_j / ds = 2 K_j Wg_j and d phi_j / dft = 2 K_j Wgm1_j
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
// d o / ds at the present configuration
// (recomp() must have been called):
//   phir: d phi_j / ds = 2 K_j Wg_j,  phii: d phi_j / dft = 2 K_j Wgm1_j
//   (the gauge field is 2 sum_j phii),  K: d K_j / ds = h(phi_j) Wg_j,
//   t: dt of the point j per ds.
//-------------------------------------------------------------------
void hyperEcurves::dods_recomp(dods& V) const {
    for (int iX = 1; iX <= genus_; iX ++) {
        double Wgj       = Wg(iX);
        V.phir[iX - 1]   = 2.0 * X(iX).K() * Wgj;
        V.phii[iX - 1]   = 2.0 * X(iX).K() * Wgm1(iX);
        V.K[iX - 1]      = X(iX).dfangdphi() * Wgj;
        V.t[iX - 1]      = X(iX).dtbyW(Wgj);
    }
}

//-------------------------------------------------------------------
// intermediate stage  X = Xold + dsSub V  of the Runge-Kutta step
//-------------------------------------------------------------------
void hyperEcurves::stage_setby(const vector<hyperEcurve>& Xold,
                               const dods&                V,
                               const double&              dsSub) {
    for (int iX = 1; iX <= genus_; iX ++) {
        X(iX) = Xold[iX - 1];
        X(iX).proceedby(cmplex(dsSub * V.phir[iX - 1], 
                               dsSub * V.phii[iX - 1]),
                        dsSub * V.K[iX - 1]);
    }
    recomp();
}

//-------------------------------------------------------------------
// d(phi_1 + ... + phi_g)/ds at the present configuration,
// used for the curve Z in elascurve::proceedby().
//-------------------------------------------------------------------
void hyperEcurves::dphiCds_recomp() {
    dods V;
    V.resize(genus_);
    dods_recomp(V);
    dphiCds_ = cmplex(0.0, 0.0);
    for (int iX = 1; iX <= genus_; iX ++) {
        dphiCds_ += cmplex(V.phir[iX - 1], V.phii[iX - 1]);
    }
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
