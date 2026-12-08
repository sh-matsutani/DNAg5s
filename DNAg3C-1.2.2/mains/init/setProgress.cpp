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

void setProgress::operator()(      progress&               Prog,
                             const inputdata::dsPackparams& IDPs,
                             const inputdata::Output&       IOput) { 
 

    int    Nterminal  = IOput.Nterminal();
    double ds         = IDPs.ds();
    Prog.setby(Nterminal, ds);
    cout << "setProgress " << ds << ", " << Prog.ds << endl;
    cout << "setProgress " << Nterminal << ", " << Prog.Ntimes << endl;
}

