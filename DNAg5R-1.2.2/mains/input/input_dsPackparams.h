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
        const double& ds()       const { return ds_; }
        const double& ratioSub() const { return ratioSub_; }
        const double& dsSubMin() const { return dsSubMin_; }
        void operator=(const dsPackparams& Ps);
        void print() const;
    };
}
#endif
