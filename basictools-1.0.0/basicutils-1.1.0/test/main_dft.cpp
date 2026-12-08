#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

#include "definition.h"
#include "dft.h"

int main()
{
    FILE *iop;
    iop = fopen("cout2.csv", "w");

    vector<double> fr(100);
    for (int i = 0; i < 100; i ++) {
        fr[i] = 3.0 * exp(-(i-40) * (i-40) / 600.0) 
                * cos(2.0*PI*(i-60) / 20)
                + 2.0 * sin(2.0*PI*(i-60) / 7);
        if (i == 30) fr[i] = 2.0;
        if (i == 40) fr[i] = 2.0;
        if (i == 70) fr[i] = 7.0;
    }
    dft DFT;
    DFT.init(100);
    DFT(fr);
    vector<double> ir(100);
    vector<double> ii(100);
    vector<double> abs(100);
    vector<double> abs2(100);
    vector<double> phs(100);
    ir   = DFT.r();
    ii   = DFT.i();
    abs  = DFT.abs();
    abs2 = DFT.abs2();
    phs  = DFT.phase();

    DFT.inv(ir, ii);
    vector<double> iir(100);
    vector<double> iii(100);
    vector<double> iabs(100);
    vector<double> iabs2(100);
    vector<double> iphs(100);
    iir   = DFT.r();
    iii   = DFT.i();
    iabs  = DFT.abs();
    iabs2 = DFT.abs2();
    iphs  = DFT.phase();

    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", fr[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", ir[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", ii[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", abs[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", abs2[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", phs[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", iir[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", iii[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", iabs[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", iabs2[i]);
    fprintf(iop, "\n");
    for (int i = 0; i < 100; i ++) fprintf(iop, "%le, ", iphs[i]);
    fprintf(iop, "\n");

    fclose(iop);
}
