#include <iostream>
#include <stdio.h>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
#include <deque>


using namespace std;

#include "definition.h"
#include "basicutils.h"
#include "iparams.h"
#include "hyperEcurve.h"
#include "hyperEcurves.h"
#include "elascurve.h"
#include "output.h"
#include "progress.h"
#include "input_def.h"
using namespace std;
using namespace input;
#include "input.h"
#include "init.h"

void setEcurve::operator()(elascurve&    EC, 
                           hyperEcurves& Xs, 
                           const inputdata::InitCond&  IICs) { 
    // psi = 2 (phi_1 + ... + phi_g) of the paper
    cmplex phi0(2.0 * Xs.phiC().x, 0.0);
    cmplex dphids0 = 2.0 * Xs.dphiCds();
    double s     = 0.0;
    double X     = 0.0;
    double Y     = 0.0;

    EC.setby(s, phi0, dphids0, X, Y);
}
