#ifndef init_included
#define init_included

class setHEcurves {
 public:
   setHEcurves() {}
   ~setHEcurves() {}
   void operator()(hyperEcurves& HCs, 
                   const inputdata::Hparams&      IHPs,
                   const inputdata::Epsparams&    IEPs,
                   const inputdata::dsPackparams& IDPs,
                   const inputdata::InitCond&     IICs); 
};

class setEcurve {
 public:
   setEcurve() {}
   ~setEcurve() {}
   void operator()(elascurve& EC, 
                   hyperEcurves& HCs, 
                   const inputdata::InitCond&  IICs); 
};

class setProgress {
 public:
    setProgress() {}
    ~setProgress() {}
    void operator()(      progress&               Prog,
                    const inputdata::dsPackparams& IDPs,
                    const inputdata::Output&       IOput); 
};

class setOutput {
 public:
    setOutput() {}
    ~setOutput() {}
    void operator()(      output&                 Oput,
                    const inputdata::dsPackparams& IDPs,
                    const inputdata::Output&       IOput); 
};

class  init {
  public:
    init() {}
    ~init() {}
    void operator()(hyperEcurves& HCs, 
                   const inputdata::Hparams&      IHPs,
                   const inputdata::Epsparams&    IEPs,
                   const inputdata::dsPackparams& IDPs,
                   const inputdata::InitCond&     IICs) { 
        setHEcurves  SetHECs;
        SetHECs(HCs, IHPs, IEPs, IDPs, IICs);
    }
    void operator()(elascurve& EC, 
                   hyperEcurves& HCs, 
                   const inputdata::InitCond&  IICs) {
        setEcurve  SetEC;
        SetEC(EC, HCs, IICs);
    }
    void operator()(      output&                 Oput,
                    const inputdata::dsPackparams& IDPs,
                    const inputdata::Output&       IOput) { 
        setOutput  SetOP;
        SetOP(Oput, IDPs, IOput);
    }
    void operator()(      progress&               Prog,
                    const inputdata::dsPackparams& IDPs,
                    const inputdata::Output&       IOput) { 
        setProgress SetPrg;
        SetPrg(Prog, IDPs, IOput);
    }
};


#endif
