#ifndef input_InitCond_included
#define input_InitCond_included

namespace  inputdata {
    class InitCond : public jparams {
        int             genus_;
        vector<double>  phicor_;
        vector<int>     ib_;
        vector<double>  ratio_;
        vector<double>  dir_;
        bool            Debug_;
    public:
        InitCond() : jparams() {}
        InitCond(const string& file, const bool& debug) : 
             jparams(file, debug) {}
        InitCond(const string& file, const content& cont, 
             const bool& debug = true) :
             jparams(file, cont, debug) {}
        InitCond(const InitCond& HPs);
        ~InitCond() {} 
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, const bool& debug){ 
            jparams::setby(file, cont, debug);
        }
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
        const int&    genus()            const { return genus_; }
        const double& phicor(const int& ig) const { return phicor_[ig-1]; }
        const double& ratio( const int& ig) const { return ratio_[ig-1]; }
        const double& dir(   const int& ig) const { return dir_[ig-1]; }
        const int&    ib(    const int& ig) const { return ib_[ ig-1]; }
        void operator=(const InitCond& HPs);
        void print() const;
    };
}
#endif

