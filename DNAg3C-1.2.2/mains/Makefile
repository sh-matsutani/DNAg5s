MAKE = make

# For making all binaries
default:
	cd init; 	$(MAKE) -k
	cd input; 	$(MAKE) -k
	cd main; 	$(MAKE) -k
	cd test; 	$(MAKE) -k

# For cleaning
clean:
	cd init;	$(MAKE) clean
	cd input; 	$(MAKE) clean
	cd main;	$(MAKE) clean
	cd test; 	$(MAKE) clean

# For cleaning for distribution
distclean:
	cd init;	$(MAKE) distclean
	cd input; 	$(MAKE) distclean
	cd main;	$(MAKE) distclean
	cd test; 	$(MAKE) distclean

# For printing the sources (pdf in each directory)
pdf:
	cd init;			$(MAKE) pdf
	cd input;			$(MAKE) pdf
	cd main;			$(MAKE) pdf
