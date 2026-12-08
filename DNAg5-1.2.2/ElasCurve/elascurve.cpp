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
// One Euler step of Z = X + i Y,  dZ/ds = exp(i psi), with psi at
// the end of the step.
//-------------------------------------------------------------------
void elascurve::proceedby(const cmplex& dphiC,  const double& ds,
                          const hyperEcurves& SgX) {
    s      += ds;
    t      += SgX.dt();
    dtds    = SgX.dt() / ds;
    phiC    = phiC + dphiC;
    dphiCds = dphiC / ds;
    cosphi  = cos(phiC.x);
    sinphi  = sin(phiC.x);
    X      += cosphi * ds;
    Y      += sinphi * ds;
}
