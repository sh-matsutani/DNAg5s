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

void setOutput::operator()(      output&                 Oput,
                           const inputdata::dsPackparams& IDPs,
                           const inputdata::Output&       IOput) { 
 

    int  Nterminal  = IOput.Nterminal();
    int  interval   = IOput.interval();
    int  istart     = IOput.istart();
    int  iend       = IOput.iend();
    string filehead = IOput.filehead();
    string precision = IOput.precision();
    bool   header    = IOput.header();

    Oput.setby(Nterminal, interval, istart, iend, filehead, precision,
                header);
}

