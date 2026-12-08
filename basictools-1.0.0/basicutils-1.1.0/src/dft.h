#ifndef dft_included
#define dft_included

class dft {
    int            nd_; 
    vector<double> cos_;
    vector<double> sin_;
    vector<double> fr_;
    vector<double> fi_;
  public:
    dft() : nd_(0), cos_(), sin_(), fr_(), fi_() {}
    ~dft() {}
    dft(const int& nd);
    dft(const dft& DFT);
    void setby(const int& nd);
    void init( const int& nd);
    vector<double> r(const vector<double>& d);
    vector<double> i(const vector<double>& d);
    vector<double> abs( const vector<double>& d);
    vector<double> abs2(const vector<double>& d);
    vector<double> inv_r(const vector<double>& dr, 
                           const vector<double>& di);
    vector<double> inv_i(const vector<double>& d,
                         const vector<double>& di);
    vector<double> inv_abs(const vector<double>& fr,
                           const vector<double>& fi);
    vector<double> inv_abs2(const vector<double>& fr,
                            const vector<double>& fi);
    void operator()(const vector<double>& d);
    void inv(       const vector<double>& fr, 
                    const vector<double>& fi);
    vector<double> r() const { return fr_; } 
    vector<double> i() const { return fi_; }
    vector<double> abs()   const; 
    vector<double> abs2()  const; 
    vector<double> phase() const; 
  private:
    void forward(const vector<double>& di); 
    void inverse(const vector<double>& fr, 
                 const vector<double>& fi);
    void fresh();
};

#endif
