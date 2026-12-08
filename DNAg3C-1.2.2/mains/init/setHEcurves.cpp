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

void setHEcurves::operator()(hyperEcurves& HCs, 
                             const inputdata::Hparams&  IHPs,
                             const inputdata::Epsparams&    IEPs,
                             const inputdata::dsPackparams& IDPs,
                             const inputdata::InitCond&     IICs) { 
 
    int  genus = IHPs.genus();
    vector<double> kk(genus);
    vector<double> pm(genus);
    vector<int>    ibst(genus);
    vector<int>    ibed(genus);
    for (int ig = 1; ig <= genus; ig ++) kk[ig-1] = IHPs.k( ig);
    for (int ig = 1; ig <= genus; ig ++) pm[ig-1] = IHPs.pm(ig);
    for (int ig = 1; ig <= genus; ig ++) ibst[ig-1] = IHPs.ibst(ig);
    for (int ig = 1; ig <= genus; ig ++) ibed[ig-1] = IHPs.ibed(ig);
    int    type = IHPs.type();

    Epsparams Eps;
    Eps.zero       = IEPs.zero();
    Eps.s_roundoff = IEPs.s_roundoff();
    Eps.Imphi_zero = IEPs.Imphi_zero();

    dsPackparams dsPack;
    dsPack.ratioSub    = IDPs.ratioSub();
    dsPack.dsSubMin    = IDPs.dsSubMin();
    dsPack.gapDetour   = IDPs.gapDetour();
    dsPack.ratioDetour = IDPs.ratioDetour();
    dsPack.dsDetourMax = IDPs.dsDetourMax();
    dsPack.dsHeightMin = IDPs.dsHeightMin();
    dsPack.nSubDetour  = IDPs.nSubDetour();

    vector<int>    ibI(genus);
    vector<double> phicorI(genus);
    vector<double> ratioI(genus);
    vector<double> dirI(genus);
    for (int ig = 1; ig <= genus; ig ++) {
        ibI[    ig - 1] = IICs.ib(ig);
        phicorI[ig - 1] = IICs.phicor(ig);
        ratioI[ ig - 1] = IICs.ratio(ig);
        dirI[   ig - 1] = IICs.dir(ig);
    }
    const int    nbranch_perk = 4;                     // per k_i > 1
    const int    nbranch_Wcvr = nbranch_perk * genus;  // in phi
    const double phib_absent  = 1000.0 * PI;           // for k_i <= 1
    vector<double> phib0(genus);
    vector<double> phib(nbranch_Wcvr);
    int narcs = 0;
    for (int ig = 0; ig <  genus; ig ++) if (1.0 < kk[ig]) narcs ++;
    for (int ig = 0; ig <  narcs; ig ++) {
        phib0[ig] = asin(1.0 / kk[ig]);
        phib[    narcs - ig - 1] =    - phib0[ig];
        phib[    narcs + ig    ] =      phib0[ig];
        phib[3 * narcs - ig - 1] = PI - phib0[ig];
        phib[3 * narcs + ig    ] = PI + phib0[ig];
    }
    phib[nbranch_perk * narcs - 1] -= 2.0 * PI;
    for (int ig = nbranch_perk * narcs; ig < nbranch_Wcvr; ig ++) {
	phib[  ig] = - phib_absent;
	phib[++ig] =   phib_absent;
    }

    for (int ig = 0; ig < nbranch_Wcvr; ig ++)
        cout << ig << ": " << phib[ig] << endl;

    vector<hyperEcurve> Xs(genus);
    double phiI = 0.0;
    for (int ig = 1; ig <= genus; ig ++) {
        int jbst = ibst[ibI[ig-1] - 1] - 1;
        int jbed = ibed[ibI[ig-1] - 1] - 1;
        double dphi0 = (phib[jbed] -  phib[jbst]) * ratioI[ig-1]; 
        double  phi0 = phib[jbst] + dphi0 + phicorI[ig - 1];
        double  dir0 = dirI[ig-1];
        cout << ig << "jbst : " << jbst + 1 << " : " << phib[jbst] << endl;
        cout << ig << "jbed : " << jbed + 1 << " : " << phib[jbed] << endl;
        cout << "phi0 : " << ig << " : " << phi0 << endl;
        coeffk kcoef;
        kcoef.setby(kk, pm, phib, jbst+1, jbed+1, type);
        Xs[ig - 1].setby(phi0, dir0, kcoef, Eps);
        phiI   +=  phi0; 
    }
    cmplex phiC = cmplex(phiI, 0.0);
    HCs.setby(Xs, phiC, cmplex(0.0, 0.0), cmplex(0.0, 0.0), dsPack);
    cout << "phiC.x : " << phiI << endl;
}

