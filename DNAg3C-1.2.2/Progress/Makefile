include ../../Makehead

HDR  = progress.h
SRC  = progress.cpp
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

INC = -I../../basictools/definition/ -I../../basictools/basicutils/src/ \
      -I../HypCurve/ -I../ElasCurve/ 


libprogress.a : $(OBJ) 
	$(AR) $@  $(OBJ)


progress.o     : progress.h

clean:
	rm -f *.o *.po *.a core* *.src *.ps *.pdf

distclean:
	rm -f *.o *.po *.a core* *tmp* .*swp *.src *.ps *.pdf

# For printing:  make pdf  ->  Progress.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

Progress.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > Progress.src

pdf: Progress.src
	a2ps -o Progress.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 Progress.src
	ps2pdf -sPAPERSIZE=a3 Progress.ps Progress_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	Progress_A3.pdf Progress.pdf
	rm -f Progress_A3.pdf
