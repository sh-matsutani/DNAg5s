#ifndef output_included
#define output_included

//------------------------------------------------------------------
// output: the files  filehead I.csv, II.csv, III.csv, IV.csv
// (digitNormal digits, as %le), and with precision = FINE also
// filehead Ip.csv, IIp.csv, IIIp.csv, IVp.csv (digitFine digits,
// which reproduce the double values exactly).
// With header = ON, the names of the columns are written in the
// line before the first row of each file.
// finish() writes filehead V.csv: the global values of the run
// (ell, DeltaZ, index(dpsi), Deltapsi, Deltadpsids,
// Kresidualmax), as "name, value".
//------------------------------------------------------------------
const int digitNormal = 6;
const int digitFine   = 16;

class output {
public:
    int     Ntimes;
    int     interval;
    int     ist;
    int     ied;
    int     cont;
    double  sst;
    dtPack  tst;        // t at istart
    string  filename;
    bool    isFine;     // precision = FINE
    bool    isHeader;   // header = ON
    ofstream  oI;
    ofstream  oII;
    ofstream  oIII;
    ofstream  oIV;
    ofstream  oIp;
    ofstream  oIIp;
    ofstream  oIIIp;
    ofstream  oIVp;
    output() {}
    output(int& N, int& interval, int& ist, int& ied, string& fname,
           string& precision, bool& header);
    ~output() {}
    void setby(int& N, int& interval, int& ist, int& ied,
               string& fname, string& precision, bool& header);
    void operator()(int istep, hyperEcurves& Hcurves,
                                elascurve&    Ecurve);
    void printfileI(ostream& os, int istep, hyperEcurves& HC,
                                            elascurve&    EC);
    void printfileII(ostream& os, int istep, hyperEcurves& HC,
                                             elascurve&    EC);
    void printfileIII(ostream& os, int istep, hyperEcurves& HC,
                                              elascurve&    EC);
    void printfileIV(ostream& os, int istep, hyperEcurves& HC,
                                             elascurve&    EC);
    void printheaderI(ostream& os, int genus);
    void printheaderII(ostream& os, int genus);
    void printheaderIII(ostream& os, int genus);
    void printheaderIV(ostream& os, int genus);
    void printfileV(ostream& os);
    void finish();
    void fpclose();
private:
    // the global values, updated at every step in [ist, ied]
    bool    started_;       // the values at the start are set
    bool    headerDone_;    // the header lines are written
    double  sStart_;
    double  psiStart_;
    double  XStart_;
    double  YStart_;
    double  sLast_;
    double  psiLast_;
    double  XLast_;
    double  YLast_;
    double  dpsidsStart_;   // dpsi/ds at the start
    double  dpsidsLast_;    // dpsi/ds at the last step
    double  Kresmax_;       // max of Kresidualmax over the steps
    void updateGlobals(hyperEcurves& HC, elascurve& EC);
    void printheaders(int genus);
};

#endif
