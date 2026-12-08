#ifndef progress_included
#define progress_included

class progress {
public:
    int     Ntimes;
    double  ds;
    progress() {}
    progress(int& N, double& ds0) { Ntimes = N;  ds = ds0; }
    ~progress() {}
    void setby(int& N, double& ds0) { Ntimes = N;  ds = ds0; }
    bool doesfinish(int i) { return (i < Ntimes); }
};

#endif
