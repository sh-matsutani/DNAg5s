include ../../../Makehead

HDR  = iparams.h 
SRC  = iparams.cpp  pin.cpp
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)


all: libiparams.a

libiparams.a: $(OBJ)
	$(AR) $@ $(OBJ)
#	cp -f *.h ../../include
#	cp -f $@ ../../lib

clean:
	rm -f  *.o *.a core* *.src *.ps *.pdf

distclean:
	rm -f  *.o *.a core* tmp* *.src *.ps *.pdf

# For printing:  make pdf  ->  iparams.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

iparams.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > iparams.src

pdf: iparams.src
	a2ps -o iparams.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 iparams.src
	ps2pdf -sPAPERSIZE=a3 iparams.ps iparams_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	iparams_A3.pdf iparams.pdf
	rm -f iparams_A3.pdf
