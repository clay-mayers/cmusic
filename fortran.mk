# Included by the Makefiles whose programs link with Fortran code.
# Asks gfortran where its runtime library lives, so no path is hardcoded.
GFORTLIB := $(dir $(shell gfortran -print-file-name=libgfortran.$(if $(filter Darwin,$(shell uname)),dylib,so)))
