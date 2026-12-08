#ifndef input_Hparams_included
#define input_Hparams_included

namespace  inputdata {
    class Hparams : public jparams {
        int            genus_;
        vector<double> k_;
        vector<double> pm_;
        vector<int>    ibst_;
        vector<int>    ibed_;
        int            type_;
        bool           Debug_;
    public:
        Hparams() : jparams() {}
        Hparams(const string& file, const bool& debug) : 
             jparams(file, debug) {}
        Hparams(const string& file, const content& cont, 
             const bool& debug = true) : 
             jparams(file, cont, debug) {}
        Hparams(const Hparams& HPs);
        ~Hparams() {} 
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, const bool& debug){ 
            jparams::setby(file, cont, debug);
        }
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
        const int&  genus()              const { return genus_; }
        const double& k( const int& ig)  const { return k_[   ig - 1]; }
        const double& pm(const int& ig)  const { return pm_[  ig - 1]; }
        const int&  ibst(const int& ig)  const { return ibst_[ig - 1]; }
        const int&  ibed(const int& ig)  const { return ibed_[ig - 1]; }
        const int&  type()               const { return type_; }
        void operator=(const Hparams& HPs);
        void print() const;
    };
}
#endif

