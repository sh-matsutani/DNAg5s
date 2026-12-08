../../DNAg5R/mains/main/DNAg5R.exe data.inp > data.log

Input files of DNAg5R (Runge-Kutta method) used in the paper.

Models A, B and C:
  Model A   g3A_RK_m64.inp       g = 3, ds = ell/64000
  Model B   g5N23_RK_m1024.inp   g = 5, ds = ell/1024000
  Model C   g5N57_RK_m1024.inp   g = 5, ds = ell/1024000

Models E--K (Discussion):
  Model E   44-5-1C2.inp
  Model F   S31-1.inp
  Model G   S31.inp
  Model H   N20.inp
  Model I   12-2.inp
  Model J   fam15.inp            open curve, ell = 150
  Model K   fam23.inp            open curve, ell = 150

Accuracy (closure Delta Z against ds), ds = ell/(1000 m):
  Model A   g3A_RK_m1, m2, m4, m8, m64
  Model B   g5N23_RK_m16, m32, m64, m128, m1024
  Model C   g5N57_RK_m16, m32, m64, m128, m1024
