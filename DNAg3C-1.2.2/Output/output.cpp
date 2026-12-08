#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
#include <cassert>
#include <iomanip>
#include <deque>

using namespace std;

#include "definition.h"
#include "basicutils.h"

#include "hyperEcurve.h"
#include "hyperEcurves.h"
#include "elascurve.h"
#include "output.h"

//------------------------------------------------------------------
//     output
//------------------------------------------------------------------
output::output(int& N, int& ival, int& jst, int& jed, string& fname,
               string& precision, bool& header) {
    setby(N, ival, jst, jed, fname, precision, header);
}

void output::setby(int& N, int& ival, int& jst, int& jed,
                   string& fname, string& precision, bool& header) {
    Ntimes   = N;
    interval = ival;
    ist      = jst;
    ied      = jed;
    filename = fname;
    isFine   = (precision == string("FINE"));
    isHeader = header;
    cont     = 0;
    sst      = 0.0;
    tst      = dtPack();
    started_    = false;
    headerDone_ = false;
    sStart_   = 0.0;
    psiStart_ = 0.0;
    XStart_   = 0.0;
    YStart_   = 0.0;
    sLast_    = 0.0;
    psiLast_  = 0.0;
    XLast_    = 0.0;
    YLast_    = 0.0;
    dpsidsStart_ = 0.0;
    dpsidsLast_  = 0.0;
    Kresmax_  = 0.0;

    oI.open((filename + string("I.csv")).c_str());
    oII.open((filename + string("II.csv")).c_str());
    oIII.open((filename + string("III.csv")).c_str());
    oIV.open((filename + string("IV.csv")).c_str());
    oI    << scientific << setprecision(digitNormal);
    oII   << scientific << setprecision(digitNormal);
    oIII  << scientific << setprecision(digitNormal);
    oIV   << scientific << setprecision(digitNormal);
    if (!isFine) return;
    oIp.open((filename + string("Ip.csv")).c_str());
    oIIp.open((filename + string("IIp.csv")).c_str());
    oIIIp.open((filename + string("IIIp.csv")).c_str());
    oIVp.open((filename + string("IVp.csv")).c_str());
    oIp   << scientific << setprecision(digitFine);
    oIIp  << scientific << setprecision(digitFine);
    oIIIp << scientific << setprecision(digitFine);
    oIVp  << scientific << setprecision(digitFine);
}

void output::fpclose() {
    oI.close();
    oII.close();
    oIII.close();
    oIV.close();
    if (!isFine) return;
    oIp.close();
    oIIp.close();
    oIIIp.close();
    oIVp.close();
}

void output::operator()(int istep, hyperEcurves& HC,
                                   elascurve&    EC) {
    if (istep < ist) {
        sst    = EC.s;
        tst    = EC.t;
        return;
    }
    //cout << "output " << endl;
    if (istep > ied) return;
    updateGlobals(HC, EC);
    if (((istep - ist) % interval != 0) && istep != ied) return;
    if (isHeader && !headerDone_) printheaders(HC.g());

    printfileI(oI, istep, HC, EC);
    printfileII(oII, istep, HC, EC);
    printfileIII(oIII, istep, HC, EC);
    printfileIV(oIV, istep, HC, EC);
    if (isFine) {
        printfileI(oIp, istep, HC, EC);
        printfileII(oIIp, istep, HC, EC);
        printfileIII(oIIIp, istep, HC, EC);
        printfileIV(oIVp, istep, HC, EC);
    }
    return;
}

//------------------------------------------------------------------
// the rows of the files; the precision is that of the stream os
//------------------------------------------------------------------
void output::printfileI(ostream& os, int istep, hyperEcurves& HC,
                                                elascurve&    EC) {
    os << istep << ", " << EC.s - sst << ", "
       << EC.phiC.x << ", " << EC.phiC.y << ", "
       << EC.dphiCds.x << ", " << EC.dphiCds.y << ",";
    os << "|, " << EC.s - sst << ", " << EC.t.g.x - tst.g.x << ", "
       << EC.t.gm1.x - tst.gm1.x << ", " << EC.t.gm2.x - tst.gm2.x << ", "
       << EC.dtds.g.x << ", " << EC.dtds.gm1.x << ", "
       << EC.dtds.gm2.x << ",";
    os << "||, " << EC.X << ", " << EC.Y << " \n";
}

// DNAg3C: phi_j (real parts || imaginary parts),
//         K_j (real parts after |||, imaginary parts after ||||)
void output::printfileII(ostream& os, int istep, hyperEcurves& HC,
                                                 elascurve&    EC) {
    os << istep << ", " << EC.s - sst << ", " << HC.phiC().x << ",";
    for (int ig = 1; ig <= HC.g(); ig ++) {
        os << HC.X(ig).phiC().x << ",";
    }
    os << "||, " << EC.s - sst << ", " << HC.phiC().y << ",";
    for (int ig = 1; ig <= HC.g(); ig ++) {
        os << HC.X(ig).phiC().y << ",";
    }
    os << "|||, ";
    for (int ig = 1; ig <= HC.g(); ig ++) {
        os << HC.X(ig).K().x << ",";
    }
    os << "||||, ";
    for (int ig = 1; ig <= HC.g(); ig ++) {
        os << HC.X(ig).K().y << ",";
    }
    os << "\n";
}

void output::printfileIII(ostream& os, int istep, hyperEcurves& HC,
                                                  elascurve&    EC) {
    os << istep << ", " << EC.s - sst << ", " << HC.dt().g.x << ",";
    for (int ig = 1; ig <= HC.g(); ig ++) {
        os << HC.dtj(ig).g.x << ",";
    }
    os << "|||, " << istep << ", " << EC.s - sst << ", "
       << HC.dt().gm1.x << ",";
    for (int ig = 1; ig <= HC.g(); ig ++) {
        os << HC.dtj(ig).gm1.x << ",";
    }
    os << "\n";
}

// DNAg3C: increments of phi_j (real parts ||| imaginary parts)
void output::printfileIV(ostream& os, int istep, hyperEcurves& HC,
                                                 elascurve&    EC) {
    os << istep << ", " << EC.s - sst << ", " << EC.phiC.x << ", "
       << EC.dphiCds.x << ", |,";
    for (int ig = 1; ig <= HC.g(); ig ++) {
        os << HC.dphijr(ig) << ",";
    }
    os << "|||, " << istep << ", " << EC.s - sst << ", "
       << EC.phiC.y << ", " << EC.dphiCds.y << ", |,";
    for (int ig = 1; ig <= HC.g(); ig ++) {
        os << HC.dphiji(ig) << ",";
    }
    os << "||||, " << HC.Kresidualmax() << ",";
    os << "\n";
}

//------------------------------------------------------------------
// the global values of the run, updated at every step in
// [ist, ied] (not only at the output rows)
//------------------------------------------------------------------
void output::updateGlobals(hyperEcurves& HC, elascurve& EC) {
    double sNow   = EC.s - sst;
    double psiNow = EC.phiC.x;
    if (!started_) {
        sStart_   = sNow;
        psiStart_ = psiNow;
        XStart_   = EC.X;
        YStart_   = EC.Y;
        dpsidsStart_ = EC.dphiCds.x;
        started_  = true;
    }
    sLast_   = sNow;
    psiLast_ = psiNow;
    XLast_   = EC.X;
    YLast_   = EC.Y;
    dpsidsLast_  = EC.dphiCds.x;
    double Kres = HC.Kresidualmax();
    if (Kres > Kresmax_) Kresmax_ = Kres;
}

//------------------------------------------------------------------
// the names of the columns (header = ON), written once in the line
// before the first row; the separators are those of the rows
//------------------------------------------------------------------
void output::printheaders(int genus) {
    headerDone_ = true;
    printheaderI(oI, genus);
    printheaderII(oII, genus);
    printheaderIII(oIII, genus);
    printheaderIV(oIV, genus);
    if (!isFine) return;
    printheaderI(oIp, genus);
    printheaderII(oIIp, genus);
    printheaderIII(oIIIp, genus);
    printheaderIV(oIVp, genus);
}

void output::printheaderI(ostream& os, int genus) {
    os << "istep, s, psir, psii, dpsirds, dpsiids,";
    os << "|, s, tg, tgm1, tgm2, dtgds, dtgm1ds, dtgm2ds,";
    os << "||, X, Y \n";
}

void output::printheaderII(ostream& os, int genus) {
    os << "istep, s, sumphir,";
    for (int ig = 1; ig <= genus; ig ++) {
        os << "phi" << ig << "r,";
    }
    os << "||, s, sumphii,";
    for (int ig = 1; ig <= genus; ig ++) {
        os << "phi" << ig << "i,";
    }
    os << "|||, ";
    for (int ig = 1; ig <= genus; ig ++) {
        os << "K" << ig << "r,";
    }
    os << "||||, ";
    for (int ig = 1; ig <= genus; ig ++) {
        os << "K" << ig << "i,";
    }
    os << "\n";
}

void output::printheaderIII(ostream& os, int genus) {
    os << "istep, s, dtg,";
    for (int ig = 1; ig <= genus; ig ++) {
        os << "dtg_" << ig << ",";
    }
    os << "|||, istep, s, dtgm1,";
    for (int ig = 1; ig <= genus; ig ++) {
        os << "dtgm1_" << ig << ",";
    }
    os << "\n";
}

void output::printheaderIV(ostream& os, int genus) {
    os << "istep, s, psir, dpsirds, |,";
    for (int ig = 1; ig <= genus; ig ++) {
        os << "dphi" << ig << "r,";
    }
    os << "|||, istep, s, psii, dpsiids, |,";
    for (int ig = 1; ig <= genus; ig ++) {
        os << "dphi" << ig << "i,";
    }
    os << "||||, Kresmax,";
    os << "\n";
}

//------------------------------------------------------------------
// filehead V.csv: the global values of the run as "name, value";
//   ell          : s at the last step (from the first output step)
//   DeltaZ       : |Z(last) - Z(first)|
//   index(dpsi)  : the rotation index n = round(Dpsi / 2 pi),
//                  Dpsi = psi_r(last) - psi_r(first)
//   Deltapsi     : Dpsi - 2 pi n
//   Deltadpsids  : dpsi_r/ds(last) - dpsi_r/ds(first)
//   Kresidualmax : max_j |K_j^2 - f_ang(phi_j)| over all the steps
// The values are as computed at the last step (no interpolation).
//------------------------------------------------------------------
void output::printfileV(ostream& os) {
    const double twoPi = 8.0 * atan(1.0);
    double dX       = XLast_ - XStart_;
    double dY       = YLast_ - YStart_;
    double dpsi     = psiLast_ - psiStart_;
    int    rotation = (int)floor(dpsi / twoPi + 0.5);
    os << "ell, "          << sLast_ - sStart_ << "\n";
    os << "DeltaZ, "       << sqrt(dX * dX + dY * dY) << "\n";
    os << "index(dpsi), "  << rotation << "\n";
    os << "Deltapsi, "     << dpsi - twoPi * rotation << "\n";
    os << "Deltadpsids, "  << dpsidsLast_ - dpsidsStart_ << "\n";
    os << "Kresidualmax, " << Kresmax_ << "\n";
}

void output::finish() {
    ofstream oV((filename + string("V.csv")).c_str());
    oV << scientific << setprecision(digitFine);
    printfileV(oV);
    oV.close();
}
