#include ../Makehead
include ../../../Makehead

INC = -I../src
LIB = -L../src -liparams

HDR = input_params.h 
SRC = 
OBJ = $(SRC:.cpp=.o)

all: main 

main: $(OBJ) main.o
	$(CC) $(OPT) -o $@ main.o $(LIB) $(OBJ)

main.o: input_params.h ../src/libiparams.a ../src/iparams.h

all.ps:      all.src

clean:
	rm -f  main *.o  *.exe *.src *.ps *.pdf
	rm -f  core main.dat
	rm -f  *.src *.ps *.ps~
	rm -rf html latex man

distclean:
	rm -f  main *.o *.src *.ps *.pdf
	rm -f  core
	rm -f  *.src *.ps *.ps~
	rm -rf html latex man
	rm -rf main *tmp* *dat

all.src: $(TPL) $(HDR) $(SRC) main.cpp
	connect.sh $(TPL) $(HDR) $(SRC) main.cpp | pager > all.src

# For printing:  make pdf  ->  iparams_test.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

iparams_test.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > iparams_test.src

pdf: iparams_test.src
	a2ps -o iparams_test.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 iparams_test.src
	ps2pdf -sPAPERSIZE=a3 iparams_test.ps iparams_test_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	iparams_test_A3.pdf iparams_test.pdf
	rm -f iparams_test_A3.pdf
