
class geometry{
    double geom1_;
    int    ngeom_;
public :
    geometry(){
        geom1_ = 1.0;
        ngeom_ = 10;
    }
    ~geometry(){ }
    void geom1( const double d ){
        geom1_ = d;
    }
    void ngeom( const int i ){
        ngeom_ = i;
    }
    void print(){
       cout << "geom1_ = " << geom1_ << endl;
       cout << "ngeom_ = " << ngeom_ << endl;
    }
};

