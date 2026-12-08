#ifndef hyperEcurve_included
#define hyperEcurve_included

class coeffk {
private:
    int             genus_;
    vector<double>  o_;
    vector<double>  pm_;
    vector<double>  pmk2_;
    vector<double>  phib_;
    double  k1g_;
    double  phip_;
    double  phim_;
    int     ibp_;
    int     ibm_;
    int     type_;
public:
    coeffk() : genus_(), o_(), pm_(), pmk2_(), k1g_(), phip_(0.0), phim_(0.0), 
               ibp_(), ibm_(), type_(0) {}
    coeffk(const coeffk& kk);
    coeffk(const vector<double>& kk, const vector<double>& pm,
           const vector<double>& phib,
           const int&  ibst,   const int&    ibed, 
           const int&  type);
    ~coeffk() {}
    double phi_ratio(const double& ratio) const;
    void setby(const coeffk& kk);
    void setby(const vector<double>& kk, const vector<double>& pm,
               const vector<double>& phib,
               const int& ibst, const int&    ibed, 
               const int& type);
    void operator=(const coeffk& kk);
    void pmk2_setby(const vector<double>& kk, const vector<double>& pm);
    void k1g_setby(const vector<double>& kk);
    const double& operator()(const int& i) const { return o_[i - 1]; }
          double& operator()(const int& i)       { return o_[i - 1]; }
    const double& o(const int& i) const { return o_[i - 1]; }
          double& o(const int& i)       { return o_[i - 1]; }
    const double& pmk2(const int& i) const { return pmk2_[i - 1]; }
          double& pmk2(const int& i)       { return pmk2_[i - 1]; }
    const double& pm(const int& i) const { return pm_[i - 1]; }
          double& pm(const int& i)       { return pm_[i - 1]; }
    const double& phib(const int& i) const { return phib_[i - 1]; }
          double& phib(const int& i)       { return phib_[i - 1]; }
    const int&    genus() const { return genus_; }
          int&    genus()       { return genus_; }
    const int&    g()     const { return genus_; }
          int&    g()           { return genus_; }
          int     gmi(const int& i) const { return genus_ - i; }
    const double& phip()  const { return phip_; }
          double& phip()        { return phip_; }
    const double& phim()  const { return phim_; }
          double& phim()        { return phim_; }
    const double& k1g()   const { return k1g_; }
          double& k1g()         { return k1g_; }
    const int& ibp()  const { return ibp_; }
          int& ibp()        { return ibp_; }
    const int& ibm()  const { return ibm_; }
          int& ibm()        { return ibm_; }
    const int& type() const { return type_; }
          int& type()       { return type_; }
};

//-------------------------------------------------------------------
// Epsparams: small numbers for comparison (thresholds), carried as
// Eps_ (the input class Epsparams has the same names).
//-------------------------------------------------------------------
class Epsparams {
public:
    double  zero;        // lower bound of fang against the square root
                         // of a negative number
    double  s_roundoff;  // relative roundoff of s: ds (1 - s_roundoff)
    Epsparams() : zero(0.0), s_roundoff(0.0) {}
    Epsparams(const Epsparams& Eps);
    ~Epsparams() {}
    void setby(const Epsparams& Eps);
    void operator=(const Epsparams& Eps);
};

//-------------------------------------------------------------------
// dsPackparams: parameters of the steps in s, carried as dsPack_
// (the input class dsPackparams has the same names).  The output
// step ds itself is held by progress.
//-------------------------------------------------------------------
class dsPackparams {
public:
    double  ratioSub;     // dsSub <= ratioSub gap / |dphi/ds|
    double  dsSubMin;     // lower bound of dsSub
    dsPackparams() : ratioSub(0.0), dsSubMin(0.0) {}
    dsPackparams(const dsPackparams& dsPack);
    ~dsPackparams() {}
    void setby(const dsPackparams& dsPack);
    void operator=(const dsPackparams& dsPack);
};

//-------------------------------------------------------------------
// dtPack: the increments (dt_g, dt_{g-1}, dt_{g-2}) of the paper
// (or their sums or derivatives), read as dt.g, dt.gm1, dt.gm2.
//-------------------------------------------------------------------
class dtPack {
public:
    double  g;
    double  gm1;
    double  gm2;
    dtPack() : g(0.0), gm1(0.0), gm2(0.0) {}
    dtPack(const double& g0, const double& gm10, const double& gm20) :
           g(g0), gm1(gm10), gm2(gm20) {}
    dtPack(const dtPack& dt) : g(dt.g), gm1(dt.gm1), gm2(dt.gm2) {}
    ~dtPack() {}
    void operator=(const dtPack& dt) {
        g    = dt.g;
        gm1  = dt.gm1;
        gm2  = dt.gm2;
    }
    void operator+=(const dtPack& dt) {
        g   += dt.g;
        gm1 += dt.gm1;
        gm2 += dt.gm2;
    }
    dtPack operator+(const dtPack& dt) const {
        return dtPack(g + dt.g, gm1 + dt.gm1, gm2 + dt.gm2);
    }
    dtPack operator/(const double& a) const {
        return dtPack(g / a, gm1 / a, gm2 / a);
    }
};

inline dtPack operator*(const double& a, const dtPack& dt) {
    return dtPack(a * dt.g, a * dt.gm1, a * dt.gm2);
}

//-------------------------------------------------------------------
// hyperEcurve: a point (phi, K) on the curve of the paper
// (the definition of f_ang),
//   K^2 = f_ang(phi) = prod_i (1 + pm_i k_i^2 sin^2 phi) / (k_1...k_g)^2.
// DNAg5R: K is a state variable advanced together with phi; it is
// computed from the square root only once, in setby() (Kcomp()).
// K passes through zero at a branch point and changes its sign.
//-------------------------------------------------------------------
class hyperEcurve {
private:
    double    phi_;        // phi
    double    phii_;       // the gauge part (imaginary part) of phi
    cmplex    dphiC_;      // the last increment of (phi, phii)
    double    K_;
    double    dir_;        // the sign of K
    double    sinphi_;
    double    cosphi_;
    double    sinphigm1_;  // sin^{g-1} phi
    double    sinphigm2_;  // sin^{g-2} phi
    double    sinphigm3_;  // sin^{g-3} phi
    coeffk    k_;
    Epsparams Eps_;
public:
    hyperEcurve() : phi_(0.0), phii_(0.0), dphiC_(0.0, 0.0), K_(0.0), 
                    dir_(0.0), sinphi_(0.0), cosphi_(0.0), 
                    sinphigm1_(0.0), sinphigm2_(0.0), sinphigm3_(0.0),
                    k_(), Eps_() {}
    hyperEcurve(const hyperEcurve& Hcurve);
    hyperEcurve(const double& phi0, const double& dir0, 
                const coeffk& k0,   const Epsparams& Eps0);
    ~hyperEcurve() {}
    void   setby(const hyperEcurve& Hcurve);
    void   setby(const double& phi0, const double& dir0,
                 const coeffk& k0,   const Epsparams& Eps0);
    void   operator=(const hyperEcurve& Hcurve);
    void   proceedby(const cmplex& dphiC, const double& dK);
    void   recomp();
    void   Kcomp();
    double fang() const;
    double dfangdphi() const;
    double Kresidual() const;
    dtPack dtbyW(const double& Wg) const;
    const double& phi()    const { return phi_;    }
    const double& phii()   const { return phii_;   }
          cmplex  phiC()   const { return cmplex(phi_, phii_); }
    const cmplex& dphiC()  const { return dphiC_;  }
    const double& K()      const { return K_;      }
    const double& dir()    const { return dir_;    }
    const double& sinphi() const { return sinphi_; }
    const double& cosphi() const { return cosphi_; }
    const coeffk&    k()   const { return k_;   }
    const Epsparams& Eps() const { return Eps_; }
};

#endif
