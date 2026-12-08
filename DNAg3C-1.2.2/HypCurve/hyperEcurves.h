#ifndef hyperEcurves_included
#define hyperEcurves_included

//-------------------------------------------------------------------
// DNAg3C: d o / ds for o = phi_j, psii_j, K_j and t of the point j
//-------------------------------------------------------------------
class dods {
public:
    vector<cmplex>  phi;
    vector<cmplex>  psii;
    vector<cmplex>  K;
    vector<dtPack>  t;
    dods() : phi(), psii(), K(), t() {}
    ~dods() {}
    void resize(const int& g);
};

//-------------------------------------------------------------------
// DNAg3C: the point (P_1, ..., P_g) of S^g X and its s-flow.
//
// For any g:  the WBD equation of the paper,
//     d phi_j / ds = 2 K_j Wg_j,   d K_j / ds = h(phi_j) Wg_j,
//     d phi_j / dft = 2 K_j Wgm1_j  (the gauge part, psii_j),
// with Wg_j = cW_{j,g} and Wgm1_j = cW_{j,g-1} of the paper,
// is integrated by the classical Runge-Kutta method in complex
// arithmetic (as in DNAg5R-1.0.1).
//
// For g = 3 only:  two points on the same arc meet (MPAG 2024).
// The meeting point is passed by a detour in complex s, and after
// each step the configuration is projected to the real structure:
// all points on the circle, or a complex conjugate pair
// phi_b = conj(phi_a) (modulo pi), K_b = conj(K_a), and the third
// point on the circle (the paper, Section 3).
// j and i of the paper are jX and iX in the code.
//-------------------------------------------------------------------
class hyperEcurves {
public:
    static const int      genus_Detourable = 3; // g of the meeting
private:
    int                   genus_;
    vector<hyperEcurve>   X_;
    coeffk                k_;
    Epsparams             Eps_;
    dsPackparams          dsPack_;
    vector<cmplex>        Wg_;
    vector<cmplex>        Wgm1_;
    vector<double>        dphijr_;
    vector<double>        dphiji_;
    vector<dtPack>        dtj_;
    cmplex                phiC_;
    cmplex                dphiC_;
    cmplex                ddphiC_;
    cmplex                dphiCds_;
    dtPack                dt_;
    int                   nsub_;
    int                   ndetour_;
    int                   npair_;
public:
    hyperEcurves() : genus_(0), X_(), k_(), Eps_(), dsPack_(),
             phiC_(0.0, 0.0), dphiC_(0.0, 0.0), ddphiC_(0.0, 0.0), 
             dphiCds_(0.0, 0.0), dt_(),
             nsub_(1), ndetour_(0), npair_(0) {}
    hyperEcurves(const hyperEcurves& SgX);
    ~hyperEcurves() {}
    void setby(const hyperEcurves& SgX);
    void setby(const vector<hyperEcurve>& Xs,
               const cmplex& phiC, const cmplex& dphiC,
               const cmplex& ddphiC, const dsPackparams& dsPack0);
    void operator=(const hyperEcurves& SgX);
    void updatedby(const hyperEcurves& SgXold, double& ds);

    const int&    g()         const { return genus_; }
    const hyperEcurve& X(const int& ig) const { return X_[ig - 1]; }
          hyperEcurve& X(const int& ig)       { return X_[ig - 1]; }
    const vector<hyperEcurve>& X() const { return X_; }
    const cmplex& phiC()      const { return phiC_; }
    const cmplex& dphiC()     const { return dphiC_; }
    const cmplex& ddphiC()    const { return ddphiC_; }
    const cmplex& dphiCds()   const { return dphiCds_; }
    const dtPack& dt()        const { return dt_; }
    const double& dphijr(const int& ie) const { return dphijr_[ie - 1]; }
    const double& dphiji(const int& ie) const { return dphiji_[ie - 1]; }
    const dtPack& dtj(   const int& ie) const { return dtj_[ie - 1]; }
    const cmplex& Wg(  const int& ie) const { return Wg_[  ie - 1]; }
    const cmplex& Wgm1(const int& ie) const { return Wgm1_[ie - 1]; }
    const int&    nsub()      const { return nsub_; }
    const int&    ndetour()   const { return ndetour_; }
    const int&    npair()     const { return npair_; }
    const Epsparams&    Eps()    const { return Eps_; }
    const dsPackparams& dsPack() const { return dsPack_; }
    double Kresidualmax() const;

    void recomp();
    void W_recomp();
    void dods_recomp(dods& V) const;
    void stage_setby(const vector<hyperEcurve>& Xold, const dods& V,
                     const cmplex& dsSub);
    void rk4stepby(const vector<hyperEcurve>& Xold, const cmplex& dsSub,
                   vector<dtPack>& dtSum);
    void dphiCds_recomp();
    double substepsize(const double& dsSubMax) const;

    // g = 3 only: the meeting of two points
    bool   samearc(const int& iXa, const int& iXb) const;
    double closestpair(int& iXa, int& iXb) const;
    double dstomeeting(const int& iXa, const int& iXb,
                       const double& dist) const;
    void   detour(const double& dsDetour, const double& dsHeight,
                  vector<dtPack>& dtSum);
    double symmetrize();
};

#endif
