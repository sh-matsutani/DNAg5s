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
    double  Imphi_zero;  // g = 3: |Im phi| > Imphi_zero means complex
    Epsparams() : zero(0.0), s_roundoff(0.0), Imphi_zero(0.0) {}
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
    double  gapDetour;    // g = 3: distance to start a detour
    double  ratioDetour;  // g = 3: detour length / s-length to meeting
    double  dsDetourMax;  // g = 3: detour if its length < this
    double  dsHeightMin;  // g = 3: lower bound of the detour height
    int     nSubDetour;   // g = 3: Runge-Kutta steps on each leg
    dsPackparams() : ratioSub(0.0), dsSubMin(0.0), gapDetour(0.0),
                     ratioDetour(0.0), dsDetourMax(0.0), dsHeightMin(0.0),
                     nSubDetour(0) {}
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
    cmplex  g;
    cmplex  gm1;
    cmplex  gm2;
    dtPack() : g(cmplex(0.0, 0.0)), gm1(cmplex(0.0, 0.0)),
               gm2(cmplex(0.0, 0.0)) {}
    dtPack(const cmplex& g0, const cmplex& gm10, const cmplex& gm20) :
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

inline dtPack operator*(const cmplex& a, const dtPack& dt) {
    return dtPack(a * dt.g, a * dt.gm1, a * dt.gm2);
}

//-------------------------------------------------------------------
// DNAg3C: a point (exp(i phi), K) of the curve, the paper
// (the definition of f_ang),
//   K^2 = f_ang(phi) = prod_i (1 - k_i^2 sin^2 phi) / (k_1...k_g)^2.
// phi and K are complex: two points of the same arc continue to a
// complex conjugate pair after they meet (the paper, Section 3).
// K is a state variable; it is computed by the square root only in
// setby() (Kcomp()).
//-------------------------------------------------------------------
class hyperEcurve {
private:
    cmplex  phi_;
    cmplex  psii_;
    cmplex  K_;
    cmplex  dphiC_;
    double  dir_;
    cmplex  sinphi_;
    cmplex  cosphi_;
    cmplex  sinphigm1_;
    cmplex  sinphigm2_;
    cmplex  sinphigm3_;
    coeffk  k_;
    Epsparams Eps_;
public:
    hyperEcurve() : phi_(0.0, 0.0), psii_(0.0, 0.0), K_(0.0, 0.0),
                    dphiC_(0.0, 0.0), dir_(0.0),
                    sinphi_(0.0, 0.0), cosphi_(0.0, 0.0),
                    sinphigm1_(0.0, 0.0), sinphigm2_(0.0, 0.0),
                    sinphigm3_(0.0, 0.0), k_(), Eps_() {}
    hyperEcurve(const hyperEcurve& Hcurve);
    hyperEcurve(const double& phi0, const double& dir0, 
                const coeffk& k0,   const Epsparams& Eps0);
    ~hyperEcurve() {}
    void   setby(const hyperEcurve& Hcurve);
    void   setby(const double& phi0, const double& dir0,
                 const coeffk& k0,   const Epsparams& Eps0);
    void   operator=(const hyperEcurve& Hcurve);
    void   proceedby(const cmplex& dphi, const cmplex& dpsii,
                     const cmplex& dK);
    void   stateset(const cmplex& phi, const cmplex& K);
    void   Kcomp();
    void   recomp();
    const cmplex& phi()    const { return phi_;    }
    const cmplex& psii()   const { return psii_;   }
    const cmplex& phiC()   const { return phi_;    }
    const cmplex& dphiC()  const { return dphiC_;  }
    const cmplex& K()      const { return K_;      }
    const double& dir()    const { return dir_;    }
    const cmplex& sinphi() const { return sinphi_; }
    const cmplex& cosphi() const { return cosphi_; }
    cmplex fang() const;
    cmplex dfangdphi() const;
    double Kresidual() const;
    dtPack dtbyW(const cmplex& Wg) const;
    const coeffk&  k()   const { return k_; }
    const Epsparams& Eps() const { return Eps_; }
};

//-------------------------------------------------------------------
// DNAg3C: elementary functions of a complex variable
//-------------------------------------------------------------------
cmplex Sin( const cmplex& z);
cmplex Cos( const cmplex& z);
cmplex Sqrt(const cmplex& z);

#endif
