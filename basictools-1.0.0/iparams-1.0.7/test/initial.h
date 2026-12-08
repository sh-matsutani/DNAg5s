

class initial{
    geometry Geom_ ;
    material Mat_ ;
public:
    geometry* set( input::geometry Geom ){
       Geom_.geom1( Geom.geom1() ) ;
       Geom_.ngeom( Geom.ngeom() ) ;
       return &Geom_ ;
    }
    material* set( input::material Mat ){
       Mat_.mat( Mat.mat1(), Mat.mat2() ) ;
       Mat_.state( Mat.state() ) ;
       return &Mat_ ;
    }
};
