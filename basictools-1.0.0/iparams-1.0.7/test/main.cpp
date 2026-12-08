#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

#include "input_params.h"
#include "geometry.h"
#include "material.h"
#include "initial.h"

int main()
{
///////////// Input data ////////////////
    cout << "input data 00" << endl;
    input::params Inp( "data.inp" );
    Inp.set();
    cout << "input data" << endl;
    cout << endl;

//////////// Initialize Data //////////////////
    initial Init;
    cout << "Init" << endl;
    cout << endl;
   //////////// Initialize Geom //////////////////
    geometry *Geom;
    Geom = Init.set( Inp.Geom() );
    Geom->print();
    cout << "Init Geom" << endl;
    cout << endl;
   //////////// Initialize Mat //////////////////
    material *Mat;
    Mat = Init.set( Inp.Mat() );
    Mat->print();
    cout << "Init Mat" << endl;
    cout << endl;

//////////// Compute  //////////////////
}
