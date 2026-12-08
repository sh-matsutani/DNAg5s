
class material{
    double   mat_;
    string   state_;
public :
    material(){
        mat_   = 1.0;
        state_ = "ground";
    }
    ~material(){ }
    void mat( const double m1, const double m2 ){
        mat_ = m1 + 0.5 * m2;
    }
    void state( const string s ){
        state_ = s;
    }
    void print(){
       cout << "mat_   = " << mat_ << endl;
       cout << "state_ = " << state_ << endl;
    }
};


