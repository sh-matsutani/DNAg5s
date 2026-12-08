//
#include "iparams.h"

namespace  input{
    class material : public iparams {
        double    mat1_[3] ;
        double    mat2_ ;
        string    state_ ;
    public:
        material(const string& file, const bool& debug ) : 
              iparams( file, debug ){}
        material(const string& file, const content& cont ) : 
               iparams( file, cont ){}
        void set(const bool debug){
            string s1 = "material" ; 
            string s2 = "mat1" ; 
            if( !pin(string("material"), string("mat1"),  mat1_,  3, debug ) ) 
                 mat1_[0] = 1.0 ;
            if( !pin(string("material"), string("mat2"),  mat2_,    debug ) ) 
                 mat2_ = 2.0 ;
            if( !pin(string("material"), string("state"), state_,   debug ) ) 
                 state_ = "ground" ;
            cout << "mat1  = " << mat1_[0]  << " " 
                               << mat1_[1]  << " "
                               << mat1_[2]  << endl ;
        }
        const double& mat1(){  return mat1_[0] ; }
        const double& mat2(){  return mat2_ ; }
        const string& state(){ return state_ ; }
        void print(){
            cout << "mat1  = " << mat1_[0] << mat1_[1] << mat1_[2]  << endl ;
            cout << "mat2  = " << mat1_  << endl ;
            cout << "state = " << state_ << endl ;
        }
    } ;

    class geometry : public iparams {
        double geom1_ ;
        int    ngeom_ ;
    public:
        geometry(const string& file, const bool& debug ) : 
               iparams( file, debug ){}
        geometry(const string& file, const content& cont ) : 
               iparams( file, cont ){}
        void set( const bool debug ){
            cout << "Here Geom " << endl;
            scope("Geom");
            scope("GEOM");
            if( !pin( "geom1", geom1_, debug ) ) geom1_ = 1.0 ;
            if( !pin( "ngeom", ngeom_, debug ) ) ngeom_ = 1 ;
        }
        const double& geom1(){ return geom1_ ; }
        const int&    ngeom(){ return ngeom_ ; }
        void print(){
            cout << "geom1  = " << geom1_  << endl ;
            cout << "ngeom  = " << ngeom_  << endl ;
        }
    };

    class openfile : public iparams {
    public:
        openfile(const string& file, const bool& debug ) :
                 iparams( file, debug ){ cout << "here openfile " << endl;}
    };
    class params {
        openfile *File_;
        material *Mat_;
        geometry *Geom_;
    public:
        params(const string& file = "data.inp",  const bool& debug = true ){
            File_ = new openfile(file, debug);
            Mat_  = new material(file, File_->cont());
            Geom_ = new geometry(file, File_->cont()) ;
        }
        ~params(){
        }
        void set( bool debug = true ){
            Mat_->set(  debug ) ;
            Geom_->set( debug ) ;
        }
        const material& Mat() { return *Mat_ ; }
        const geometry& Geom(){ return *Geom_ ; }
        void print(){
            Mat_->print()  ;
            Geom_->print() ;
        }
    };
}
