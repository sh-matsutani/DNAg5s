#ifndef iparams_included
#define iparams_included
namespace input{

class content{
    string  text_;
    string  subtext_;
public:
    content() : text_(), subtext_() {}
    content(const string& text, const string& subtext){
        text_    = text;
        subtext_ = subtext;
    }
    content(const content& cont){
        text_    = cont.text_;
        subtext_ = cont.subtext_;
    }
    ~content(){
        //delete text_;
        //delete subtext_;
    }
    void set(const string text, const string subtext){
        text_    = text;
        subtext_ = subtext;
    }
    void set(const content& cont){
        text_    = cont.text_;
        subtext_ = cont.subtext_;
    }
    const string& text()    const { return text_; }
          string& text()          { return text_; }
    const string& subtext() const { return subtext_; }
          string& subtext()       { return subtext_; }
    void operator=(const content& cont){
        text_    = cont.text_;
        subtext_ = cont.subtext_;
    }
};
  
class iparams{
protected:
    string    file_;
    content   cont_;
    bool      debug_;
public:
    iparams() : file_(), cont_(), 
              debug_(false) { }
         //cout << "call iparams " << endl; }
    iparams(const string& file, const bool& debug = false) : cont_() {
        file_    = file;
	debug_   = debug;
        get(debug);
        erase();
        print(debug);
    }
    iparams(const string& file, const content& cont, const bool& debug = false){
        file_ = file;
	debug_   = debug;
        cont_.set(cont);
    }
    iparams(const iparams& ip){
        file_     = ip.file_;
        //cont_.set(ip.cont_);
        cont_     = ip.cont_;
	debug_    = ip.debug_;
    }
    ~iparams(){
    }
    void setby(const string& file, const bool& debug = false) {
        file_    = file;
	debug_   = debug;
        get(debug);
        erase();
        print(debug);
    }
    void setby(const string& file, const content& cont,
               const bool& debug = false) {
        file_     = file;
	debug_    = debug;
        cont_.set(cont);
    }
    void iset(const content& cont) {
        cont_.set(cont);
    }
    bool scope(const string& str) {
        if (debug_) cout << "//////scope/////////////"  << str << endl;
        bool flag = scope(cont_.text(), str, cont_.subtext());
        cont_.text() = cont_.subtext();
        return flag;
    }
    string& text()    { return cont_.text(); }
    string& subtext() { return cont_.subtext(); }
    content cont(){ return cont_; }
    void print(){
        cout << "/////////////////////////////////////////////////" 
             <<  endl;
        cout << cont_.text() << endl;
        cout << "/////////////////////////////////////////////////"
             <<  endl;
    }
    void operator=(const iparams& ip){
        file_     = ip.file_;
        cont_.set(ip.cont_);
        //cont_     = ip.cont_;
	debug_    = ip.debug_;
    }
    void operator=(const content& cont){
        //cont_     = cont;
        cont_.set(cont);
    }
    bool Pin(const string& s, string &so, const bool& debug) const;
    template <typename T>
    bool pin(const string& s, T &num, const bool& debug) const;
    template <typename T>
    bool pin(const string& s, T *num, const int& nnums, const bool& debug)
             const;
    template <typename T>
    bool pin(const string& str, const string& s, T &num, const bool& debug);
    template <typename T>
    bool pin(const string& str, const string& s, T *num, const int& nnums, 
                                                         const bool& debug);
protected:
    void get(const bool& debug = false);
private:
    bool erase();
    void print(const bool& debug);
    bool scope0(const string& str);
    bool scope(const string& text, const string& str, string& subtext);
    int  word(const string& s, vector<string>& num, const string& text) const;
    int  sentence(const string& s, string& sent, const string& text) const;
};

}
#endif
