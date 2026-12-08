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
#include "hyperEcurves.h"
#include "elascurve.h"


//-------------------------------------------------------------------
//       elascurve
//-------------------------------------------------------------------
//
elascurve::elascurve(const elascurve&  Ecurve) {
    setby(Ecurve);
}

elascurve::elascurve(const double& s0, 
                     const cmplex& phiC0, const cmplex& dphiCds0,
                     const double& X0,    const double& Y0) {
    setby(s0, phiC0, dphiCds0, X0, Y0);
}

void elascurve::setby(const elascurve&  Ecurve) {
    s       = Ecurve.s;
    t       = Ecurve.t;
    dtds    = Ecurve.dtds;
    phiC    = Ecurve.phiC;
    dphiCds = Ecurve.dphiCds;
    X       = Ecurve.X;
    Y       = Ecurve.Y;
    sinphi  = Ecurve.sinphi;
    cosphi  = Ecurve.cosphi;
}

void elascurve::setby(const double& s0, 
                      const cmplex& phiC0, const cmplex& dphiCds0,
                      const double& X0,    const double& Y0) {
    s       = s0;
    t       = dtPack();
    dtds    = dtPack();
    phiC    = phiC0;
    dphiCds = dphiCds0;
    X       = X0;
    Y       = Y0;
    sinphi  = sin(phiC.x);
    cosphi  = cos(phiC.x);
}

void elascurve::recomp() { 
    sinphi = sin(phiC.x);
    cosphi = cos(phiC.x);
}

void elascurve::operator=(const elascurve&  Ecurve) {
    setby(Ecurve);
}

//-------------------------------------------------------------------
// Z = X + i Y is advanced by the integral of exp(i psi)
// over [s, s + ds], psi = phiC.x.  psi is interpolated by the cubic
// Hermite polynomial from psi and dpsi/ds at both ends, and the
// integral is computed by the 4-point Gauss-Legendre rule.
//-------------------------------------------------------------------
void elascurve::proceedby(const cmplex& dphiC,  const double& ds,
                          const hyperEcurves& SgX) {
    const int    ngauss = 4;
    const double taug[ngauss] = {
        0.5 - 0.5 * 0.8611363115940526, 0.5 - 0.5 * 0.3399810435848563,
        0.5 + 0.5 * 0.3399810435848563, 0.5 + 0.5 * 0.8611363115940526};
    const double wgauss[ngauss] = {
        0.5 * 0.3478548451374538, 0.5 * 0.6521451548625461,
        0.5 * 0.6521451548625461, 0.5 * 0.3478548451374538};

    double psio  = phiC.x;
    double psip  = phiC.x + dphiC.x;
    double dpsio = dphiCds.x * ds;
    double dpsip = 2.0 * SgX.dphiCds().x * ds;   // psi = 2 sum phi
    double dX    = 0.0;
    double dY    = 0.0;
    for (int igauss = 0; igauss < ngauss; igauss ++) {
        double tau  = taug[igauss];
        double tau2 = tau * tau;
        double tau3 = tau2 * tau;
        double psi  = (2.0 * tau3 - 3.0 * tau2 + 1.0) * psio
                    + (tau3 - 2.0 * tau2 + tau)        * dpsio
                    + (- 2.0 * tau3 + 3.0 * tau2)      * psip
                    + (tau3 - tau2)                    * dpsip;
        dX += wgauss[igauss] * cos(psi);
        dY += wgauss[igauss] * sin(psi);
    }

    s      += ds;
    t      += SgX.dt();
    dtds    = SgX.dt() / ds;
    phiC    = phiC + dphiC;
    dphiCds = 2.0 * SgX.dphiCds();          // psi = 2 sum phi
    cosphi  = cos(phiC.x);
    sinphi  = sin(phiC.x);
    X      += dX * ds;
    Y      += dY * ds;
}


