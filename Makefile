MAKE = make

# For making all binaries
default:
	cd basictools; 				$(MAKE) -k
	cd DNAg5;				$(MAKE) -k
	cd DNAg5R;				$(MAKE) -k
	cd DNAg3C;				$(MAKE) -k

# For cleaning
clean:
	cd basictools; 				$(MAKE) clean
	cd DNAg5;				$(MAKE) clean
	cd DNAg5R;				$(MAKE) clean
	cd DNAg3C;				$(MAKE) clean

# For distcleaning
distclean:
	cd basictools; 				$(MAKE) distclean
	cd DNAg5;				$(MAKE) distclean
	cd DNAg5R;				$(MAKE) distclean
	cd DNAg3C;				$(MAKE) distclean

# For printing the sources (pdf in each directory)
pdf:
	cd basictools;			$(MAKE) pdf
	cd DNAg5;			$(MAKE) pdf
	cd DNAg5R;			$(MAKE) pdf
	cd DNAg3C;			$(MAKE) pdf
