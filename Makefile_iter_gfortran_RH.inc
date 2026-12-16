# Configuration file for jorek
# Version for ITER regression testing platform using intel compilers

# model directory
MODEL = model303

# Fortran compiler 
FC     = mpif90
CC     = mpicc
CXX    = g++

FFLAGS_OMP       = -fopenmp 
FFLAGS           = -g -Og 
FFLAGS          := $(FFLAGS) -fdefault-real-8 -fdefault-double-8
FFLAGS           := $(FFLAGS) -Wno-unused-parameter -Wno-conversion -Wno-maybe-uninitialized -Wno-unused-dummy-argument
FFLAGS           := $(FFLAGS) -Wno-compare-reals -Wno-c-binding-type 
FFLAGS          := $(FFLAGS) -ffree-line-length-none
FFLAGS          := $(FFLAGS) -x f95-cpp-input
## TODO find equivalents of this ifort options
#FFLAGS          := $(FFLAGS) -traceback -xT -align 

FFLAGS_FIXEDFORM = $(FFLAGS) -ffixed-form  -fbounds-check $(FFLAGS_OMP) 
FFLAGS_NOBOUNDS  = $(FFLAGS) -ffixed-form                 $(FFLAGS_OMP) 
FFLAGS          := $(FFLAGS)               -fbounds-check $(FFLAGS_OMP) 

#FFLAGS_NO_OMP   = -fpp -O2 -xT -align
FFLAGS          := $(FFLAGS) -DMURGE_INTERFACE_MAJOR_VERSION=1 -DMURGE_INTERFACE_MINOR_VERSION=0 -DUSE_BLOCK -DUNIT_TESTS

# Solvers dependencies
USE_HIPS         = 0
USE_PASTIX       = 1
USE_PASTIX6      = 0
USE_PASTIX_MURGE = 0
USE_MUMPS        = 1
USE_FFTW         = 1
USE_HDF5         = 1
USE_IMAS         = 0
USE_MUSCLE       = 0

# Directory containing the user-compiled libraries (e.g., MUMPS, PASTIX, ...)
LIBDIR = $(HOME)

#Scotch library
SCOTCH_HOME ?=  $(EBROOTSCOTCH)
#SCOTCH_HOME ?=  $(LIBDIR)/scotch/scotch_5.1
LIB_SCOTCH   = -L$(SCOTCH_HOME)/lib -lptscotch -lptscotcherr -lscotch
INC_SCOTCH   = -I$(SCOTCH_HOME)/include

MUMPS_HOME ?= $(EBROOTMUMPS)
PARMETIS_HOME ?= $(EBROOTPARMETIS)
METIS_HOME ?= $(EBROOTMETIS)
LIB_MUMPS  = -L$(MUMPS_HOME)/lib -ldmumps -lmumps_common
LIB_MUMPS += -L$(SCOTCH_HOME)/lib -lptesmumps -lesmumps -lptscotch -lptscotcherrexit -lscotch -lscotcherrexit
LIB_MUMPS += -L$(METIS_HOME)/lib -lmetis
LIB_MUMPS += -L$(PARMETIS_HOME)/lib -lparmetis 
LIB_MUMPS += -lscalapack `pkg-config --libs openblas`
LIB_ZMUMPS = -lzmumps
INC_MUMPS  = $(MUMPS_HOME)/include/
INC_MUMPS_EXTRA = `pastix-conf --incs` # for murge
ORDLIB     = -lpord

# PASTIX
PASTIX_HOME     ?=$(EBROOTPASTIX)
#PASTIX_HOME     ?=  $(LIBDIR)/pastix/install/

LIB_PASTIX       = `pastix-conf --libs` #-L$(PASTIX_HOME)/lib/ -lpastix_murge -lpastix $(LIB_SCOTCH)
LIB_PASTIX_MURGE = `pastix-conf --libs_murge` #-L$(PASTIX_HOME)/lib/ -lpastix_murge -lpastix $(LIB_SCOTCH)
LIB_PASTIX_BLAS  = `pastix-conf --blas`
INC_PASTIX       = `pastix-conf --incs` #-I$(PASTIX_HOME) $(INC_SCOTCH)

#HIPS
LIBHIPS   = -L$(HOME)/hips_trunk/trunk/LIB -lhips -lio $(LIBSCOTCH)
INCHIPS   = -I$(HOME)/hips_trunk/trunk/LIB

#FFTW
FFTWDIR ?= $(EBROOTFFTW)
LIBFFTW   = -L$(FFTWDIR)/lib -lfftw3
INC_FFTW  = -I$(FFTWDIR)/include


#Dierckx
LIBDIERCKX = $(LIBDIR)/Dierckx/dierckx.a

#HDF5
HDF5_HOME   ?=$(EBROOTHDF5)
HDF5INCLUDE  =$(HDF5_HOME)/include
HDF5LIB      = -L$(HDF5_HOME)/lib -lhdf5hl_fortran -lhdf5_hl -lhdf5_fortran -lhdf5 -lz

IMASINCLUDE=`pkg-config --cflags-only-I al-fortran`
IMASLIB=`pkg-config --libs-only-L --libs-only-l al-fortran`

MUSCLE_INCLUDE=`pkg-config --cflags ymmsl_fortran libmuscle_mpi_fortran libmuscle ymmsl`
MUSCLE_LIB=`pkg-config --libs ymmsl_fortran libmuscle_mpi_fortran libmuscle ymmsl`

MUSCLE_INCLUDE=`pkg-config --cflags ymmsl_fortran libmuscle_mpi_fortran ymmsl`
MUSCLE_LIB=`pkg-config --libs ymmsl_fortran libmuscle_mpi_fortran ymmsl`
