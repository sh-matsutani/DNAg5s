#ifndef elascurve_included
#define elascurve_included

//-------------------------------------------------------------------
// elascurve: the curve Z(s) = X + i Y with the tangent angle
// psi = phiC.x = 2 (phi_1 + ... + phi_g) and the curve Z of the paper,
// and t of the paper along s.
//-------------------------------------------------------------------
class elascurve {
public:
    double  s;
    dtPack  t;          // t_g, t_{g-1}, t_{g-2} (from s = 0)
    dtPack  dtds;       // their derivatives in s
    cmplex  phiC;
    cmplex  dphiCds;
    double  X;
    double  Y;
    double  sinphi;
    double  cosphi;
    elascurve() : s(0.0), t(), dtds(), 
                  phiC(0.0, 0.0), dphiCds(0.0, 0.0), 
                  X(0.0), Y(0.0), sinphi(0.0), cosphi(0.0) {}
    elascurve(const elascurve& Ecurve);
    elascurve(const double& s0,
              const cmplex& phiC0,  const cmplex& dphiC0,
              const double& X0,     const double& Y0);
    ~elascurve() {}
    void   setby(const elascurve& Ecurve);
    void   setby(const double& s0,
                 const cmplex& phiC0,  const cmplex& dphiC0,
                 const double& X0,     const double& Y0);
    void   operator=(const elascurve& Ecurve);
    void   proceedby(const cmplex& dphiC, const double& ds,
                     const hyperEcurves&  SgX);
    void   recomp();
};

#endif
