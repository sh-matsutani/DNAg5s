#include <iostream>
#include <fstream>
//#include <strstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

#include "iparams.h" 
using namespace input;


//-----------------------------------------------------------------------------
//  Explicit instanciation of pin
//-----------------------------------------------------------------------------
template bool iparams::pin(const string& s, double& num, const bool& debug)
         const;
template bool iparams::pin(const string& s, int&    num, const bool& debug)
         const;
template bool iparams::pin(const string& s, float&  num, const bool& debug)
         const;
template bool iparams::pin(const string& s, char&   num, const bool& debug)
         const;
template bool iparams::pin(const string& s, string& num, const bool& debug)
         const;
//template bool iparams::pin(const string& s, region& num, const bool& debug)
//         const;
//---
template bool iparams::pin(const string& s, double* num, const int& nnums, 
                                                    const bool& debug ) const;
template bool iparams::pin(const string& s, int*    num, const int& nnums, 
                                                    const bool& debug ) const;
template bool iparams::pin(const string& s, float*  num, const int& nnums, 
                                                    const bool& debug ) const;
template bool iparams::pin(const string& s, char*   num, const int& nnums, 
                                                    const bool& debug ) const;
template bool iparams::pin(const string& s, string* num, const int& nnums, 
                                                    const bool& debug ) const;
//template bool iparams::pin(const string& s, region* num, const int& nnums, 
//                                                    const bool& debug ) const;
//---
template bool iparams::pin(const string& str, 
                           const string& s, double  &num, const bool& debug);
template bool iparams::pin(const string& str, 
                           const string& s, int     &num, const bool& debug);
template bool iparams::pin(const string& str, 
                           const string& s, float   &num, const bool& debug);
template bool iparams::pin(const string& str, 
                           const string& s, char    &num, const bool& debug);
template bool iparams::pin(const string& str, 
                           const string& s, string  &num, const bool& debug);
//template bool iparams::pin(const string& str, 
//                           const string& s, region  &num, const bool& debug);
//---
template bool iparams::pin(const string& str, const string& s, 
                           double* num, const int& nnums, const bool& debug);
template bool iparams::pin(const string& str, const string& s, 
                           int*    num, const int& nnums, const bool& debug);
template bool iparams::pin(const string& str, const string& s, 
                           float*  num, const int& nnums, const bool& debug);
template bool iparams::pin(const string& str, const string& s, 
                           char*   num, const int& nnums, const bool& debug);
template bool iparams::pin(const string& str, const string& s, 
                           string* num, const int& nnums, const bool& debug);
//template bool iparams::pin(const string& str, const string& s, 
//                           region* num, const int& nnums, const bool& debug);
//-----------------------------------------------------------------------------

template <typename T>
bool iparams::pin(const string& s, T &num, const bool& debug ) const { 
    vector<string>  snum;
    int gettingnnums = this->word( s, snum, cont_.text() );
    if (1 != gettingnnums) {
        return false;
    }
    char* st;
    st = new char[snum[0].size()];
//  strstream ios(st, snum[0].size(), ios::in | ios::out );
    stringstream ios(ios::in | ios::out );
    ios << snum[0];
    ios >> num;
    if (debug){
        cout.setf( ios::scientific );
        cout << s << " = " << num << " " << endl;
    }
    delete [] st;
    return true;
}


template <typename T>
bool iparams::pin(const string& s, T* num, const int& nnums, 
                                           const bool& debug ) const { 
    vector<string>  snum;
    int gettingnnums = this->word( s, snum, cont_.text() );
    if (nnums != gettingnnums) {
        return false;
    }
    for (int inum = 0; inum < nnums; ++ inum ) { 
        char* st;
        st = new char[snum[inum].size()];
//      strstream *iostr;
        stringstream *iostr;
//      iostr = new strstream(st, snum[inum].size(), ios::in | ios::out );
        iostr = new stringstream(ios::in | ios::out );
        *iostr << snum[inum];
        *iostr >> num[inum];
//        cout << "Here " << s << " " << inum << " " << num[inum] << endl;
        delete iostr;
        delete [] st;
    }
    if (debug) {
        cout.setf( ios::scientific );
        for ( int inum = 0; inum << nnums; ++ inum ) { 
             cout << s << " = " << num[inum] << " " << endl;
        }
    }
    return true;
}



template <typename T>
bool iparams::pin(const string& str, 
                  const string& s, T &num, const bool& debug) { 
    this->scope( str ); 
    vector<string>   snum;
    int gettingnnums = this->word( s, snum, cont_.subtext() );
    if (1 != gettingnnums) {
    }
    char* st;
    st = new char[snum[0].size()];
//  strstream ios(st, snum[0].size(), ios::in | ios::out );
    stringstream ios(ios::in | ios::out );
    ios << snum[0];
    ios >> num;
    if( debug ){
        cout.setf( ios::scientific );
        cout << s << " = " << num << " " << endl;
    }
    delete [] st; // 2006.09.04
    return true;
}

template <typename T>
bool iparams::pin(const string& str, const string& s, 
                  T* num, const int& nnums, const bool& debug)  { 
    this->scope(str); 
    vector<string>  snum;
    int gettingnnums = this->word( s, snum, cont_.subtext() );
    if (nnums != gettingnnums) {
        return false;
    }
    if (debug) cout << s << " =";
    for ( int inum = 0; inum < nnums; ++ inum ) { 
        char* st;
        st = new char[snum[inum].size()];
//      strstream *iostr;
        stringstream *iostr;
//      iostr = new strstream(st, snum[inum].size(),  ios::in | ios::out );
        iostr = new stringstream(ios::in | ios::out );
        *iostr << snum[inum];
        *iostr >> num[inum];
        if (debug)
             cout << " "<<  num[inum] << ", ";
        delete iostr;
        delete [] st;
    }
    if (debug) cout << endl;
    return true;
}


bool iparams::Pin(const string& s, string& so, const bool& debug) const { 
    if (!( sentence(s, so, cont_.text() ))) return false;
    return true;
}
