#ifndef input_Output_included
#define input_Output_included

namespace  inputdata {
    class Output : public jparams {
        int     Nterminal_;
        int     interval_;
        int     istart_;
        int     iend_;
        string  filehead_;
        string  precision_;     // FINE: also the files of high precision
        int     Dinterval_;
        bool    header_;        // ON: the names of the columns
        bool    Debug_;
    public:
        Output() : jparams() {}
        Output(const string& file, const bool& debug) : 
             jparams(file, debug) {}
        Output(const string& file, const content& cont, 
             const bool& debug = true) : 
             jparams(file, cont, debug) {}
        Output(const Output& HPs);
        ~Output() {} 
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, const bool& debug){ 
            jparams::setby(file, cont, debug);
        }
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
        const int& Nterminal()   const { return Nterminal_; }
        const int& interval()    const { return interval_; }
        const int& Dinterval()   const { return Dinterval_; }
        const int& istart()      const { return istart_; }
        const int& iend()        const { return iend_; }
        const string& filehead() const { return filehead_; }
        const string& precision() const { return precision_; }
        const bool& header()     const { return header_; }
        void operator=(const Output& Odata);
        void print() const;
    };
}
#endif

