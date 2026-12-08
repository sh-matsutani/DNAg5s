MAKE = make

all:
	cd iparams;		$(MAKE) -k
	cd basicutils;		$(MAKE) -k


clean:
	cd iparams;		$(MAKE) clean
	cd basicutils;		$(MAKE) clean
	cd definition;		$(MAKE) clean

distclean:
	cd iparams;		$(MAKE) distclean
	cd basicutils;		$(MAKE) distclean
	cd definition;		$(MAKE) distclean
	rm -f include/*
	rm -f lib/*

# For printing the sources (pdf in each directory)
pdf:
	cd iparams;			$(MAKE) pdf
	cd basicutils;			$(MAKE) pdf
	cd definition;			$(MAKE) pdf
