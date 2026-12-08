#ifndef jparams_INCLUDE
#define jparams_INCLUDE

namespace  input{
    class jparams : public input::iparams {
    public:
        jparams() : input::iparams() {} // { cout << "call jparams" << endl;}
        jparams(const string& file, const bool& debug = true) :
        iparams(file, debug) {}
        jparams(const string& file, const content& cont, 
                const bool& debug = true) : iparams(file, cont, debug) {}
        jparams(const jparams& jp) : iparams(jp) {}
        jparams(const iparams& ip) : iparams(ip) {}
        ~jparams(){}
        void setby(const string& file, const bool& debug) { 
            iparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, const bool& debug){ 
            iparams::setby(file, cont, debug);
        }
        void operator=(const jparams& jp) { this->iparams::operator=(jp); }
    };
}

#endif
