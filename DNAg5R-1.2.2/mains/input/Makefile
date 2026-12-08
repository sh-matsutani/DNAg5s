include ../../../Makehead
include ../Makehead

HDR = jparams.h input_Hparams.h input_Epsparams.h input_dsPackparams.h \
      input_InitCond.h input_Output.h input_params.h
SRC = $(HDR:.h=.cpp)
OBJ = $(HDR:.h=.o)

libinput_params.a: $(OBJ) $(HDR) 
	ar -cr libinput_params.a $(OBJ) 



clean:
	rm -f  *.exe *.o *.a *.src *.ps *.pdf
	rm -f  core *.stackdump
	rm -f  *.src *.ps *.ps~ *.eps *.eps~
	rm -f  *.bak
	rm -f  */core */*.stackdump */*.dat */*.out
	rm -f  *.dat
	rm -f  *.mtv
	rm -f  *.o *.exe
	rm -f  core *.stackdump
	rm -f  *.src *.ps *.ps~
	rm -f  *.bak
	rm -f  tmp*
	rm -rf html latex man rtf

distclean: clean

# For printing:  make pdf  ->  input.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

input.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > input.src

pdf: input.src
	a2ps -o input.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 input.src
	ps2pdf -sPAPERSIZE=a3 input.ps input_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	input_A3.pdf input.pdf
	rm -f input_A3.pdf
