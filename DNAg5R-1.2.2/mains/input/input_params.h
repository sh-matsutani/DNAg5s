#ifndef input_params_included
#define input_params_included

namespace  inputdata  {
    class openfile : public jparams {
    public:
        openfile(const string& file, const bool& debug) 
           : jparams( file, debug ){}
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
    };
    class params {
        openfile       *File_;
        Hparams        *HPs_;
        Epsparams      *EPs_;
        dsPackparams   *DPs_;
        InitCond       *ICs_;
        Output         *OPs_;
    public:
        params()  {}
        params(string& file, const bool& debug = true ){
            File_ = new openfile(file, debug);
            HPs_  = new Hparams(   file, File_->cont(), debug);
            EPs_  = new Epsparams(file, File_->cont(), debug);
            DPs_  = new dsPackparams(file, File_->cont(), debug);
            ICs_  = new InitCond(file, File_->cont(), debug);
            OPs_  = new Output(file, File_->cont(), debug);
        }
        ~params(){
            delete File_;
            delete HPs_;
            delete EPs_;
            delete DPs_;
            delete ICs_;
            delete OPs_;
        }
        void setby(const string& file,  const bool& debug = true ){
            cout << "params set by" << file << endl;
            File_ = new openfile( file, debug );
            cout << "Files " << endl;
            HPs_ = new Hparams(     file, File_->cont(), debug);
            cout << "HPs!!!" << endl;
            EPs_  = new Epsparams( file, File_->cont(), debug);
            cout << "Epsparams" << endl;
            DPs_  = new dsPackparams( file, File_->cont(), debug);
            cout << "dsPackparams" << endl;
            ICs_  = new InitCond( file, File_->cont(), debug);
            cout << "InitCond" << endl;
            OPs_  = new Output( file, File_->cont(), debug);
            cout << "Output" << endl;
        }
        void set(bool debug = true) {
            HPs_->set(debug);
            EPs_->set(debug);
            DPs_->set(debug);
            ICs_->set(debug);
            OPs_->set(debug);
        }
        const Hparams&    HPs() const { return *HPs_; }
        const Epsparams&    EPs() const { return *EPs_; }
        const dsPackparams& DPs() const { return *DPs_; }
        const InitCond&   ICs() const { return *ICs_; }
        const Output&     OPs() const { return *OPs_; }
        void print() const {
            HPs_->print();
            EPs_->print();
            DPs_->print();
            ICs_->print();
            OPs_->print();
        }
    };
}
#endif
