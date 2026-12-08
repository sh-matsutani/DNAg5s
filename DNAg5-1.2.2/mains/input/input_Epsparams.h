#ifndef input_Epsparams_included
#define input_Epsparams_included

//-------------------------------------------------------------------
// Epsparams of the input file: small numbers for comparison.
// The names are those of the class Epsparams (Eps_) of HypCurve.
//-------------------------------------------------------------------
namespace  inputdata {
    class Epsparams : public jparams {
        double   zero_;
        double   dphi_nghd_;
        double   dphi_restrt_;
        bool     Debug_;
    public:
        Epsparams() : jparams() {}
        Epsparams(const string& file, const bool& debug) : 
             jparams(file, debug) {}
        Epsparams(const string& file, const content& cont, 
             const bool& debug = true) : 
             jparams(file, cont, debug) {}
        Epsparams(const Epsparams& Ps);
        ~Epsparams() {} 
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, 
                   const bool& debug) { 
            jparams::setby(file, cont, debug);
        }
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
        const double& zero()        const { return zero_; }
        const double& dphi_nghd()   const { return dphi_nghd_; }
        const double& dphi_restrt() const { return dphi_restrt_; }
        void operator=(const Epsparams& Ps);
        void print() const;
    };
}
#endif
