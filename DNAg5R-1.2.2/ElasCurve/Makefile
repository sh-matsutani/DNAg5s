include ../../Makehead

HDR  = elascurve.h
SRC  = elascurve.cpp
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

INC = -I../../basictools/definition/ -I../../basictools/basicutils/src/ \
      -I../HypCurve/ 


libelascurve.a : $(OBJ) 
	$(AR) $@  $(OBJ)


elascurve.o     : elascurve.h

clean:
	rm -f *.o *.po *.a core* *.src *.ps *.pdf

distclean:
	rm -f *.o *.po *.a core* *tmp* .*swp *.src *.ps *.pdf

# For printing:  make pdf  ->  ElasCurve.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

ElasCurve.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > ElasCurve.src

pdf: ElasCurve.src
	a2ps -o ElasCurve.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 ElasCurve.src
	ps2pdf -sPAPERSIZE=a3 ElasCurve.ps ElasCurve_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	ElasCurve_A3.pdf ElasCurve.pdf
	rm -f ElasCurve_A3.pdf
