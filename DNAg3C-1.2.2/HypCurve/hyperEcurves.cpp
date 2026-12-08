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
    phi.resize(g);
    psii.resize(g);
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
    k_        = SgX.k_;
    Eps_      = SgX.Eps_;
    dsPack_   = SgX.dsPack_;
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
    nsub_     = SgX.nsub_;
    ndetour_  = SgX.ndetour_;
    npair_    = SgX.npair_;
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
    dtj_.resize(genus_);
    nsub_    = 1;
    ndetour_ = 0;
    npair_   = 0;

    k_   = X(1).k();
    Eps_    = X(1).Eps();
    dsPack_ = dsPack0;
    recomp();
    dphiCds_recomp();
}

void hyperEcurves::recomp() {
    W_recomp();
}

//-------------------------------------------------------------------
// The last two columns of the matrix cW of the paper (any g):
//   Wg_j   = cW_{j,g}
//          =   cos(sum_{i != j} phi_i) / prod_{i != j} sin(phi_j - phi_i),
//   Wgm1_j = cW_{j,g-1}
//          = - sin(sum_{i != j} phi_i) / prod_{i != j} sin(phi_j - phi_i)
// (j and i of the paper are jX and iX).
//-------------------------------------------------------------------
void hyperEcurves::W_recomp() {
    for (int jX = 1; jX <= genus_; jX ++) {
        cmplex sumphi(0.0, 0.0);
        cmplex prodsin(1.0, 0.0);
        for (int iX = 1; iX <= genus_; iX ++) {
            if (iX == jX) continue;
            sumphi  += X(iX).phi();
            prodsin  = prodsin * Sin(X(jX).phi() - X(iX).phi());
        }
        Wg_[  jX - 1] =   Cos(sumphi) / prodsin;
        Wgm1_[jX - 1] = - (Sin(sumphi) / prodsin);
    }
}

//-------------------------------------------------------------------
// d o / ds at the present configuration (any g):
//   d phi_j / ds = 2 K_j Wg_j,  d psii_j / ds = d phi_j / dft = 2 K_j Wgm1_j,
//   d K_j / ds = h(phi_j) Wg_j,  and dt of the point j per ds.
//-------------------------------------------------------------------
void hyperEcurves::dods_recomp(dods& V) const {
    for (int iX = 1; iX <= genus_; iX ++) {
        cmplex Wgj       = Wg(iX);
        V.phi[iX - 1]    = 2.0 * X(iX).K() * Wgj;
        V.psii[iX - 1]   = 2.0 * X(iX).K() * Wgm1(iX);
        V.K[iX - 1]      = X(iX).dfangdphi() * Wgj;
        V.t[iX - 1]      = X(iX).dtbyW(Wgj);
    }
}

//-------------------------------------------------------------------
// intermediate stage  X = Xold + dsSub V  of the Runge-Kutta step
//-------------------------------------------------------------------
void hyperEcurves::stage_setby(const vector<hyperEcurve>& Xold,
                               const dods&                V,
                               const cmplex&              dsSub) {
    for (int iX = 1; iX <= genus_; iX ++) {
        X(iX) = Xold[iX - 1];
        X(iX).proceedby(dsSub * V.phi[iX - 1], dsSub * V.psii[iX - 1], 
                        dsSub * V.K[iX - 1]);
    }
    recomp();
}

//-------------------------------------------------------------------
// One step of the classical Runge-Kutta method with the step dsSub
// in s (any g).  dsSub may be complex (detour in complex s, g = 3).
// dtSum[iX - 1] accumulates dt of the point iX.
//-------------------------------------------------------------------
void hyperEcurves::rk4stepby(const vector<hyperEcurve>& Xold,
                             const cmplex&              dsSub,
                             vector<dtPack>&            dtSum) {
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

    cmplex dsSub6 = dsSub / 6.0;
    for (int iX = 1; iX <= genus_; iX ++) {
        cmplex dphi  = dsSub6 * (V1.phi[iX - 1]  + 2.0 * V2.phi[iX - 1]
                               + 2.0 * V3.phi[iX - 1]  + V4.phi[iX - 1]);
        cmplex dpsii = dsSub6 * (V1.psii[iX - 1] + 2.0 * V2.psii[iX - 1]
                               + 2.0 * V3.psii[iX - 1] + V4.psii[iX - 1]);
        cmplex dK    = dsSub6 * (V1.K[iX - 1]    + 2.0 * V2.K[iX - 1]
                               + 2.0 * V3.K[iX - 1]    + V4.K[iX - 1]);
        dtSum[iX - 1] += dsSub6 * (V1.t[iX - 1] + 2.0 * V2.t[iX - 1]
                                 + 2.0 * V3.t[iX - 1] + V4.t[iX - 1]);
        X(iX) = Xold[iX - 1];
        X(iX).proceedby(dphi, dpsii, dK);
    }
    recomp();
}

//-------------------------------------------------------------------
// Advance by ds along the real s.
//  (any g)  [s, s + ds] is divided into Runge-Kutta substeps
//           (substepsize()).
//  (g = 3)  before every substep, if two points on the same arc are
//           about to meet (distance < gapDetour and the estimated
//           s-length T to the meeting has ratioDetour T < dsDetourMax),
//           the next part is a detour in complex s of the real length
//           dsDetour = max(ratioDetour T, the rest of ds); then ds is
//           set to the real length advanced.
//           After every substep and detour the configuration is
//           projected to the real structure (symmetrize()).
//-------------------------------------------------------------------
void hyperEcurves::updatedby(const hyperEcurves& SgXold, double& ds) {
    const int    nlegs = 3;   // the legs of a detour (up, right, down)
    const double dsend = ds * (1.0 - Eps_.s_roundoff);
    vector<dtPack> dtSum(genus_);
    vector<hyperEcurve> Xsub = SgXold.X();

    X_ = SgXold.X();
    recomp();
    double sdone = 0.0;
    int    nsub  = 0;
    while (sdone < dsend) {
        if (genus_ == genus_Detourable) {
            int    iXa;
            int    iXb;
            double dist = closestpair(iXa, iXb);
            double T    = -1.0;
            if (dist < dsPack_.gapDetour) T = dstomeeting(iXa, iXb, dist);
            if (T >= 0.0 && dsPack_.ratioDetour * T < dsPack_.dsDetourMax) {
                double dsDetour = dsPack_.ratioDetour * T;
                if (dsDetour < ds - sdone) dsDetour = ds - sdone;
                double dsHeight = dsDetour;
                if (dsHeight < dsPack_.dsHeightMin) {
                    dsHeight = dsPack_.dsHeightMin;
                }
                detour(dsDetour, dsHeight, dtSum);
                symmetrize();
                Xsub   = X_;
                sdone += dsDetour;
                nsub  += nlegs * dsPack_.nSubDetour;
                ndetour_ ++;
                continue;
            }
        }
        double dsSub = substepsize(ds - sdone);
        rk4stepby(Xsub, cmplex(dsSub, 0.0), dtSum);
        if (genus_ == genus_Detourable) symmetrize();
        Xsub   = X_;
        sdone += dsSub;
        nsub ++;
    }
    if (sdone > ds) ds = sdone;
    nsub_ = nsub;

    ddphiC_ = SgXold.dphiC_;
    cmplex dphisum(0.0, 0.0);
    cmplex dpsiisum(0.0, 0.0);
    dt_     = dtPack();
    phiC_   = cmplex(0.0, 0.0);
    for (int iX = 1; iX <= genus_; iX ++) {
        cmplex dphi  = X(iX).phi()  - SgXold.X(iX).phi();
        cmplex dpsii = X(iX).psii() - SgXold.X(iX).psii();
        dphijr_[iX - 1] = dphi.x;
        dphiji_[iX - 1] = dphi.y;
        dtj_[iX - 1]    = dtSum[iX - 1];
        dphisum        += dphi;
        dpsiisum       += dpsii;
        phiC_          += X(iX).phi();
        dt_            += dtj_[iX - 1];
    }
    dphiC_ = cmplex(dphisum.x, dpsiisum.x);
    dphiCds_recomp();
    return;
}

//-------------------------------------------------------------------
// Runge-Kutta substep at the present configuration (any g):
//   dsSub = min(dsSubMax, ratioSub min_j gap_j / |dphi_j/ds|),
//   gap_j = min_{i != j} |sin(phi_j - phi_i)|,
// and dsSub >= dsSubMin.
//-------------------------------------------------------------------
double hyperEcurves::substepsize(const double& dsSubMax) const {
    double dsSub = dsSubMax;
    for (int jX = 1; jX <= genus_; jX ++) {
        double dphids = (2.0 * Wg(jX) * X(jX).K()).abs();
        if (dphids <= 0.0) continue;
        double gap = 1.0;
        for (int iX = 1; iX <= genus_; iX ++) {
            if (iX == jX) continue;
            double gapij = Sin(X(jX).phi() - X(iX).phi()).abs();
            if (gapij < gap) gap = gapij;
        }
        double dsSubj = dsPack_.ratioSub * gap / dphids;
        if (dsSubj < dsSub) dsSub = dsSubj;
    }
    if (dsSub < dsPack_.dsSubMin) dsSub = dsPack_.dsSubMin;
    return dsSub;
}

//-------------------------------------------------------------------
// d(phi_1 + ... + phi_g)/ds and the gauge part d(psii_1 + ...)/ds
// at the present configuration (real parts), for the curve Z.
//-------------------------------------------------------------------
void hyperEcurves::dphiCds_recomp() {
    dods V;
    V.resize(genus_);
    dods_recomp(V);
    cmplex dphisum(0.0, 0.0);
    cmplex dpsiisum(0.0, 0.0);
    for (int iX = 1; iX <= genus_; iX ++) {
        dphisum  += V.phi[iX - 1];
        dpsiisum += V.psii[iX - 1];
    }
    dphiCds_ = cmplex(dphisum.x, dpsiisum.x);
}

//-------------------------------------------------------------------
// max_j |K_j^2 - f_ang(phi_j)|  (check of the accuracy)
//-------------------------------------------------------------------
double hyperEcurves::Kresidualmax() const {
    double resmax = 0.0;
    for (int iX = 1; iX <= genus_; iX ++) {
        double res = X(iX).Kresidual();
        if (res > resmax) resmax = res;
    }
    return resmax;
}

//-------------------------------------------------------------------
// g = 3: two points can meet only when they are on the same arc,
// i.e., no branch point lies between their real parts (modulo pi,
// since exp(2 i phi) has the period pi), or when they already form a
// complex pair.
//-------------------------------------------------------------------
bool hyperEcurves::samearc(const int& iXa, const int& iXb) const {
    const double phiout       = 10.0;
    const int    npi_shift    = 2;
    const int    nbranch_perk = 4;                      // per k_i > 1
    const int    nbranch_Wcvr = nbranch_perk * genus_;  // in phi
    if (fabs(X(iXa).phi().y) > Eps_.Imphi_zero && 
        fabs(X(iXb).phi().y) > Eps_.Imphi_zero) {
        return true;
    }
    double phia = X(iXa).phi().x;
    double phib = X(iXb).phi().x;
    phia -= PI * floor(phia / PI + 0.5);
    phib -= PI * floor((phib - phia) / PI + 0.5);
    double phimin = phia;
    double phimax = phib;
    if (phimin > phimax) {
        phimin = phib;
        phimax = phia;
    }
    for (int ibranch = 1; ibranch <= nbranch_Wcvr; ibranch ++) {
        double phibr = k_.phib(ibranch);
        if (fabs(phibr) > phiout) continue;
        for (int ishift = - npi_shift; ishift <= npi_shift; ishift ++) {
            double phibrn = phibr + ishift * PI;
            if (phimin < phibrn && phibrn < phimax) return false;
        }
    }
    return true;
}

//-------------------------------------------------------------------
// g = 3: the closest pair (iXa, iXb) on the same arc and its distance
// |sin(phi_a - phi_b)| (exp(2 i phi) has the period pi in phi).
//-------------------------------------------------------------------
double hyperEcurves::closestpair(int& iXa, int& iXb) const {
    const double dist_farpair = 1.0e300;  // larger than any distance
    double dist = dist_farpair;
    iXa = 1;
    iXb = 2;
    for (int jXa = 1; jXa <= genus_; jXa ++) {
        for (int jXb = jXa + 1; jXb <= genus_; jXb ++) {
            if (!samearc(jXa, jXb)) continue;
            double distab = Sin(X(jXa).phi() - X(jXb).phi()).abs();
            if (distab < dist) {
                dist = distab;
                iXa  = jXa;
                iXb  = jXb;
            }
        }
    }
    return dist;
}

//-------------------------------------------------------------------
// g = 3: the s-length T to the meeting of the closest pair
// (iXa, iXb) with the distance dist (closestpair()), from
//   d = |sin(phi_a - phi_b)| ~ sqrt(s0 - s):  s0 - s = d / (2 |d'|).
// A negative value if they are separating.
//-------------------------------------------------------------------
double hyperEcurves::dstomeeting(const int& iXa, const int& iXb,
                                 const double& dist) const {
    cmplex va = 2.0 * X(iXa).K() * Wg(iXa);
    cmplex vb = 2.0 * X(iXb).K() * Wg(iXb);
    cmplex sinab  = Sin(X(iXa).phi() - X(iXb).phi());
    cmplex dsinab = Cos(X(iXa).phi() - X(iXb).phi()) * (va - vb);
    double ddist  = (sinab.x * dsinab.x + sinab.y * dsinab.y) / dist;
    if (ddist >= 0.0) return -1.0;
    return dist / (2.0 * (- ddist));
}

//-------------------------------------------------------------------
// g = 3: detour in complex s around the meeting point,
//   s -> s + i dsHeight -> s + dsDetour + i dsHeight -> s + dsDetour,
// nSubDetour Runge-Kutta steps on each leg.
//-------------------------------------------------------------------
void hyperEcurves::detour(const double& dsDetour, const double& dsHeight,
                          vector<dtPack>& dtSum) {
    const int nSub = dsPack_.nSubDetour;
    cmplex dsSubUp(   0.0,  dsHeight / nSub);
    cmplex dsSubRight(dsDetour / nSub, 0.0);
    cmplex dsSubDown( 0.0, - dsHeight / nSub);
    vector<hyperEcurve> Xsub = X_;
    for (int isub = 0; isub < nSub; isub ++) {
        rk4stepby(Xsub, dsSubUp, dtSum);
        Xsub = X_;
    }
    for (int isub = 0; isub < nSub; isub ++) {
        rk4stepby(Xsub, dsSubRight, dtSum);
        Xsub = X_;
    }
    for (int isub = 0; isub < nSub; isub ++) {
        rk4stepby(Xsub, dsSubDown, dtSum);
        Xsub = X_;
    }
}

//-------------------------------------------------------------------
// g = 3: projection to the real structure.  The configuration is
// compared with
//   (o) all points on the circle:  phi_j = conj(phi_j),
//   (a, b) a pair:  phi_b = conj(phi_a) + n pi, the third on the circle,
// by  sum |sin(phi_j - conj(phi_t(j)))|, and replaced by the average
// of itself and its image under the nearest involution t.
//-------------------------------------------------------------------
double hyperEcurves::symmetrize() {
    const int g    = genus_Detourable;
    const int iXsum = g * (g + 1) / 2;    // 1 + 2 + ... + g
    double self[g + 1];
    for (int iX = 1; iX <= g; iX ++) {
        self[iX] = Sin(X(iX).phi() - Conj(X(iX).phi())).abs();
    }
    double best = self[1] + self[2] + self[3];
    int    iXpa = 0;
    int    iXpb = 0;
    for (int iXa = 1; iXa <= g; iXa ++) {
        for (int iXb = iXa + 1; iXb <= g; iXb ++) {
            int    iXc  = iXsum - iXa - iXb;
            double cost = 2.0 * Sin(X(iXa).phi() 
                                    - Conj(X(iXb).phi())).abs()
                        + self[iXc];
            if (cost < best) {
                best = cost;
                iXpa = iXa;
                iXpb = iXb;
            }
        }
    }

    for (int iX = 1; iX <= g; iX ++) {
        if (iX == iXpa || iX == iXpb) continue;
        cmplex phi(X(iX).phi().x, 0.0);
        cmplex K(  X(iX).K().x,   0.0);
        X(iX).stateset(phi, K);
    }
    npair_ = 0;
    if (iXpa > 0) {
        double n = floor((X(iXpa).phi().x - X(iXpb).phi().x) / PI + 0.5);
        cmplex shift(n * PI, 0.0);
        cmplex phia = 0.5 * (X(iXpa).phi() + Conj(X(iXpb).phi()) + shift);
        cmplex Ka   = 0.5 * (X(iXpa).K()   + Conj(X(iXpb).K()));
        X(iXpa).stateset(phia, Ka);
        X(iXpb).stateset(Conj(phia) - shift, Conj(Ka));
        npair_ = 1;
    }
    recomp();
    return best;
}
