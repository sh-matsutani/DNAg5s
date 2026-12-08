#ifndef hyperEcurves_included
#define hyperEcurves_included

//-------------------------------------------------------------------
// dods: d o / ds for o = phi_j, phii_j, K_j and t of the point j
//-------------------------------------------------------------------
class dods {
public:
    vector<double>  phir;
    vector<double>  phii;
    vector<double>  K;
    vector<dtPack>  t;
    dods() : phir(), phii(), K(), t() {}
    ~dods() {}
    void resize(const int& g);
};

//-------------------------------------------------------------------
// hyperEcurves: the g points (phi_j, K_j), j = 1, ..., g, on the
// curve, moved by the Weierstrass-Baker-Dubrovin-type equation
// of the paper:
//   dphi_j/ds = 2 K_j Wg_j,   dK_j/ds = h(phi_j) Wg_j,
//   Wg_j = cW_{j,g}
//        = cos(sum_{i != j} phi_i) / prod_{i != j} sin(phi_j - phi_i)
// (j and i of the paper are jX and iX in the code).
// DNAg5R: the classical Runge-Kutta method with substeps; no
// turning rule.
//-------------------------------------------------------------------
class hyperEcurves {
public:
    int                   genus_;
    vector<hyperEcurve>   X_;
    vector<double>        Wg_;         // cW_{j,g}
    vector<double>        Wgm1_;       // cW_{j,g-1}
    vector<double>        dphijr_;     // increment of phi_j
    vector<double>        dphiji_;     // increment of the gauge part
    vector<double>        dKj_;        // increment of K_j
    vector<dtPack>        dtj_;        // dt of the point j
    int                   nsub_;       // number of the substeps
    cmplex                phiC_;       // sum_j (phi_j, phii_j)
    cmplex                dphiC_;      // its increment
    cmplex                ddphiC_;     // the previous increment
    cmplex                dphiCds_;    // sum_j d(phi_j, phii_j)/ds
    dtPack                dt_;         // sum_j dt of the point j
    coeffk                k_;
    Epsparams             Eps_;
    dsPackparams          dsPack_;
    hyperEcurves() : genus_(0), X_(), nsub_(1),
             phiC_(0.0, 0.0), dphiC_(0.0, 0.0), ddphiC_(0.0, 0.0), 
             dphiCds_(0.0, 0.0), dt_(), k_(), Eps_(), dsPack_() {}
    hyperEcurves(const hyperEcurves&  SgX);
    ~hyperEcurves() {}
    void setby(const hyperEcurves&  SgX);
    void setby(const vector<hyperEcurve>& X,
               const cmplex&      phi0,
               const cmplex&      dphi0,
               const cmplex&      ddphi0,
               const dsPackparams& dsPack0);
    void operator=(const hyperEcurves&  SgX);
    const vector<hyperEcurve>& X() const { return X_; }
    const hyperEcurve& X(const int& i) const { return X_[i - 1]; }
          hyperEcurve& X(const int& i)       { return X_[i - 1]; }
    const int&    genus()     const { return genus_; }
    const int&    g()         const { return genus_; }
    const coeffk& k()         const { return k_; }
    const cmplex& phiC()      const { return phiC_; }
    const cmplex& dphiC()     const { return dphiC_; }
    const cmplex& ddphiC()    const { return ddphiC_; }
    const cmplex& dphiCds()   const { return dphiCds_; }
    const dtPack& dt()        const { return dt_; }
    const int&    nsub()      const { return nsub_; }
    const double&  Wg(  const int& ie) const { return Wg_[  ie - 1]; }
          double&  Wg(  const int& ie)       { return Wg_[  ie - 1]; }
    const double&  Wgm1(const int& ie) const { return Wgm1_[ie - 1]; }
          double&  Wgm1(const int& ie)       { return Wgm1_[ie - 1]; }
    const double&  dphijr(const int& ie) const { return dphijr_[ie - 1]; }
          double&  dphijr(const int& ie)       { return dphijr_[ie - 1]; }
    const double&  dphiji(const int& ie) const { return dphiji_[ie - 1]; }
          double&  dphiji(const int& ie)       { return dphiji_[ie - 1]; }
    const double&  dKj(const int& ie) const { return dKj_[ie - 1]; }
          double&  dKj(const int& ie)       { return dKj_[ie - 1]; }
    const dtPack&  dtj(const int& ie) const { return dtj_[ie - 1]; }
          dtPack&  dtj(const int& ie)       { return dtj_[ie - 1]; }
    const Epsparams&    Eps()    const { return Eps_; }
    const dsPackparams& dsPack() const { return dsPack_; }
    void   updatedby(const hyperEcurves& SgXold, double& ds);
    double substepsize(const double& dsSubMax) const;
    void   rk4stepby(const vector<hyperEcurve>& Xold, const double& dsSub);
    void   stage_setby(const vector<hyperEcurve>& Xold, 
                       const dods& V, const double& dsSub);
    void   recomp();
    void   W_recomp();
    void   dods_recomp(dods& V) const;
    void   dphiCds_recomp();
    double Kresidualmax() const;
};

#endif
