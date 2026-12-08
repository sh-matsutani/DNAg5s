#include <iostream>
#include <cstdio>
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
#include "iparams.h"
#include "hyperEcurve.h"
#include "hyperEcurves.h"
#include "elascurve.h"
#include "progress.h"
#include "output.h"
#include "input_def.h"
using namespace input;
#include "input.h"
using namespace std;
#include "init.h"

int main(int argc, char** argv)
{
    cout.setf(ios::scientific);
    cout << "DNAg3C-1.2.2 00" << endl;
    if (argc < 2) return 0;

    inputdata::params IPs;
    IPs.setby(*(++argv), true);
    IPs.set();
    IPs.print();
    const inputdata::Hparams&       IHP   = IPs.HPs();
    const inputdata::Epsparams&     IEP   = IPs.EPs();
    const inputdata::dsPackparams&  IDP   = IPs.DPs();
    const inputdata::InitCond&      IIC   = IPs.ICs();
    const inputdata::Output&        IOP   = IPs.OPs();


    cout << "INIT 00" << endl;
    init INIT;
    hyperEcurves SgXold;
    hyperEcurves SgXnew;
    INIT(SgXold, IHP, IEP, IDP, IIC);
    SgXnew.setby(SgXold);

    elascurve ECold;
    INIT(ECold, SgXold, IIC);
    elascurve ECnew(ECold);

    progress Prog;
    INIT(Prog, IDP, IOP);
    cout << Prog.Ntimes << " " << Prog.ds << endl;

    output OP;
    INIT(OP, IDP, IOP);

    int jtime = 0;
    int Dintval = IOP.Dinterval();
    cout << endl << jtime << ":";
    for (int ig = 1; ig <= SgXold.g(); ig ++) {
        cout << " " << SgXold.X(ig).phiC().x;
    }


    OP(0, SgXold, ECold);                   // the row of s = 0
    SgXnew = SgXold;
    for (int istep = 0; Prog.doesfinish(istep) ; istep ++){
        if (istep % Dintval == 0 && istep > 0)  {
            cerr << endl << istep << endl;
            for (int ig = 1; ig <= SgXold.g(); ig ++) {
	       cerr << " : " << ig << ", " << SgXold.X(ig).phiC().x << ", ";
	       cerr << SgXold.X(ig).dphiC().x << ", ";
	       cerr << SgXold.X(ig).phiC().y << ", ";
	       cerr << SgXold.X(ig).K().x << ", ";
	       cerr << SgXold.X(ig).K().y << endl;
               //  cout << "ig " << ig << " : " << SgXold.X(ig).k().phip();
               //  cout << ", " << SgXold.X(ig).k().phim() << endl;
            }
            cerr << " Kresidualmax : " << SgXold.Kresidualmax();
            cerr << ", nsub : " << SgXold.nsub();
            cerr << ", ndetour : " << SgXold.ndetour();
            cerr << ", npair : " << SgXold.npair() << endl;
        }
	double ds  = Prog.ds;
        cmplex dphiC;
	SgXnew.updatedby(SgXold, ds);
	dphiC = SgXnew.dphiC();
        //cout << istep << ": dphiC " << dphiC.x << ", " << dphiC.y << endl;
        dphiC = 2.0 * dphiC;                    // psi = 2 sum phi
	ECnew.proceedby(dphiC, ds, SgXnew);
	

        OP(istep + 1, SgXnew, ECnew);
        ECold  = ECnew;
        SgXold = SgXnew;
    }
    OP.finish();
    OP.fpclose();
    exit(0);
    return 0;
}
