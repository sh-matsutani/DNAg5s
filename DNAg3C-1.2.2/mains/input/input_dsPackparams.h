#ifndef input_dsPackparams_included
#define input_dsPackparams_included

//-------------------------------------------------------------------
// dsPackparams of the input file: the output step ds and the
// parameters of the steps in s; the names are those of the class
// dsPackparams (dsPack_) of HypCurve.
//-------------------------------------------------------------------
namespace  inputdata {
    class dsPackparams : public jparams {
        double   ds_;
        double   ratioSub_;
        double   dsSubMin_;
        double   gapDetour_;
        double   ratioDetour_;
        double   dsDetourMax_;
        double   dsHeightMin_;
        int      nSubDetour_;
        bool     Debug_;
    public:
        dsPackparams() : jparams() {}
        dsPackparams(const string& file, const bool& debug) : 
             jparams(file, debug) {}
        dsPackparams(const string& file, const content& cont, 
             const bool& debug = true) : 
             jparams(file, cont, debug) {}
        dsPackparams(const dsPackparams& Ps);
        ~dsPackparams() {} 
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, 
                   const bool& debug) { 
            jparams::setby(file, cont, debug);
        }
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
        const double& ds()          const { return ds_; }
        const double& ratioSub()    const { return ratioSub_; }
        const double& dsSubMin()    const { return dsSubMin_; }
        const double& gapDetour()   const { return gapDetour_; }
        const double& ratioDetour() const { return ratioDetour_; }
        const double& dsDetourMax() const { return dsDetourMax_; }
        const double& dsHeightMin() const { return dsHeightMin_; }
        const int& nSubDetour()  const { return nSubDetour_; }
        void operator=(const dsPackparams& Ps);
        void print() const;
    };
}
#endif
