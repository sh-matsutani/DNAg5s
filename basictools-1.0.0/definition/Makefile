# definition.h only: for printing

clean:
	rm -f *.src *.ps *.pdf

distclean: clean

# For printing:  make pdf  ->  definition.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

definition.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > definition.src

pdf: definition.src
	a2ps -o definition.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 definition.src
	ps2pdf -sPAPERSIZE=a3 definition.ps definition_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	definition_A3.pdf definition.pdf
	rm -f definition_A3.pdf
