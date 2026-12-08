#include ../Makehead
include ../../../Makehead

INC = -I../src -I../../definition
LIB = -L../src -lbasicutils

HDR = 
SRC = 
OBJ = $(SRC:.cpp=.o)

all: main 

main: $(OBJ) main.o
	$(CC) $(OPT) -o $@ main.o $(LIB) $(OBJ)

main.o: main.cpp ../src/libbasicutils.a ../src/dft.h

all.ps:      all.src

clean:
	rm -f  main.exe *.o  *.exe *.src *.ps *.pdf
	rm -f  core main.dat
	rm -f  core *csv
	rm -f  *.src *.ps *.ps~
	rm -rf html latex man

distclean:
	rm -f  main.exe *.o *.src *.ps *.pdf
	rm -f  core *csv
	rm -f  core
	rm -f  *.src *.ps *.ps~
	rm -rf html latex man
	rm -rf main *tmp* *dat

all.src: $(TPL) $(HDR) $(SRC) main.cpp
	connect.sh $(TPL) $(HDR) $(SRC) main.cpp | pager > all.src

# For printing:  make pdf  ->  basicutils_test.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

basicutils_test.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > basicutils_test.src

pdf: basicutils_test.src
	a2ps -o basicutils_test.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 basicutils_test.src
	ps2pdf -sPAPERSIZE=a3 basicutils_test.ps basicutils_test_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	basicutils_test_A3.pdf basicutils_test.pdf
	rm -f basicutils_test_A3.pdf
