include ../../../Makehead
include ../Makehead

HDR = 
SRC = setHEcurves.cpp \
      setEcurve.cpp  \
      setProgress.cpp \
      setOutput.cpp \

OBJ = $(SRC:.cpp=.o)


libinit.a: $(OBJ) $(HDR) 
	ar -cr libinit.a $(OBJ) 

all: $(OBJ)  

clean:
	rm -f  level *.src *.ps *.pdf
	rm -f  level xcellview
	rm -f  *.dat
	rm -f  *.mtv
	rm -f  *.o *.exe
	rm -f  *.a 
	rm -f  core *.stackdump
	rm -f  *.src *.ps *.ps~
	rm -f  *.bak
	rm -f  tmp*
	rm -rf html latex man rtf

distclean: clean

mainclean: 
	rm -f level setphi levelX setphiX setbeamX

# For printing:  make pdf  ->  init.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

init.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > init.src

pdf: init.src
	a2ps -o init.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 init.src
	ps2pdf -sPAPERSIZE=a3 init.ps init_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	init_A3.pdf init.pdf
	rm -f init_A3.pdf
