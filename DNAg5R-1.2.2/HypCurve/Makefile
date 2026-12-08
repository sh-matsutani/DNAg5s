include ../../Makehead

HDR  = hyperEcurve.h hyperEcurves.h
SRC  = hyperEcurve.cpp hyperEcurves.cpp
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

INC = -I../../basictools/definition/ -I../../basictools/basicutils/src/ 


libhyperEcurve.a : $(OBJ) 
	$(AR) $@  $(OBJ)


hyperEcurve.o     : hyperEcurve.h
hyperEcurves.o    : hyperEcurves.h

clean:
	rm -f *.o *.po *.a core* *.src *.ps *.pdf

distclean:
	rm -f *.o *.po *.a core* *tmp* .*swp *.src *.ps *.pdf

# For printing:  make pdf  ->  HypCurve.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

HypCurve.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > HypCurve.src

pdf: HypCurve.src
	a2ps -o HypCurve.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 HypCurve.src
	ps2pdf -sPAPERSIZE=a3 HypCurve.ps HypCurve_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	HypCurve_A3.pdf HypCurve.pdf
	rm -f HypCurve_A3.pdf
