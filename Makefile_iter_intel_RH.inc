# Configuration file for jorek
# Version for ITER regression testing platform using intel compilers

# model directory
MODEL = model199

# Fortran compiler 
FC               = mpiifort
FFLAGS          := $(FFLAGS) -O3 -mcmodel=medium  -diag-disable=8889 -xHost -align array64byte -funroll-loops -fp-model consistent
CC = mpiicx
CXX = mpiicpx
ifeq ($(UNIT_TESTS),1)
     FFLAGS  := $(FFLAGS) -DUNIT_TESTS -DUNIT_TESTS_AFIELDS -DFUNNELED -DWORLDWAR2
     USE_BOOST = 1
     USE_TASKLOOP     = 1
endif


# Solvers dependencies
USE_HIPS         = 0
USE_BLOCK        = 1
USE_PASTIX       ?= 1
USE_PASTIX6      = 0
USE_PASTIX_MURGE = 0
USE_MUMPS        = 1
USE_FFTW         = 1
USE_HDF5         = 1
USE_IMAS         ?= 0
USE_MUSCLE       = 0
USE_STRUMPACK    ?= 1
USE_COMPLEX_PRECOND     ?= 0
USE_DIRECT_CONSTRUCTION ?= 0




# Directory containing the user-compiled libraries (e.g., MUMPS, PASTIX, ...)
LIBDIR = $(HOME)


#Scotch library
SCOTCH_HOME ?=  $(EBROOTSCOTCH)
SCOTCH_HOME ?=  $(LIBDIR)/scotch/scotch_5.1
LIB_SCOTCH   = -L$(SCOTCH_HOME)/lib -lptscotch -lptscotcherr -lscotch
INC_SCOTCH   = -I$(SCOTCH_HOME)/include

ifeq ($(USE_MUMPS),1)
     # MUMPS
     MUMPS_HOME ?=  $(LIBDIR)/MUMPS_4.8.3
     ORDLIB      = -L$(METIS_HOME)/lib -lpord -lmetis -lparmetis
     LIB_MUMPS   = $(LIB_SCOTCH) -L$(MUMPS_HOME)/lib/ -ldmumps -lmumps_common -lesmumps $(LIB_SCOTCH) $(ORDLIB)
     LIB_ZMUMPS  = -lzmumps
     INC_MUMPS   =  $(MUMPS_HOME)/include/
endif

ifeq ($(USE_PASTIX),1)
# PASTIX
PASTIX_HOME     ?=$(EBROOTPASTIX)
PASTIX_HOME     ?=  $(LIBDIR)/pastix/install/
LIB_PASTIX       = `pastix-conf --libs` #-L$(PASTIX_HOME)/lib/ -lpastix_murge -lpastix $(LIB_SCOTCH)
LIB_PASTIX_MURGE = `pastix-conf --libs_murge` #-L$(PASTIX_HOME)/lib/ -lpastix_murge -lpastix $(LIB_SCOTCH)
LIB_PASTIX_BLAS  = `pastix-conf --blas`
INC_PASTIX       = `pastix-conf --incs` #-I$(PASTIX_HOME) $(INC_SCOTCH)
endif
#HIPS
LIBHIPS   = -L$(HOME)/hips_trunk/trunk/LIB -lhips -lio $(LIBSCOTCH)
INCHIPS   = -I$(HOME)/hips_trunk/trunk/LIB

ifeq ($(USE_FFTW),1)
     #FFTW
     LIBFFTW   = -L$(FFTWDIR)/lib -lfftw3
     INC_FFTW  = -I$(FFTWDIR)/include
endif

#LAPACK
MKL       = $(MKLROOT)/lib/intel64
LIBLAPACK = -L$(MKL) -lmkl_lapack95_lp64 -lmkl_intel_lp64 -lmkl_sequential -lmkl_core -liomp5 -limf
SCALAP    = -L$(MKL) -lmkl_scalapack_lp64 -lmkl_blacs_intelmpi_lp64 

#Dierckx
LIBDIERCKX = $(LIBDIR)/Dierckx/dierckx.a

#HDF5
HDF5_HOME   ?=$(EBROOTHDF5)
HDF5INCLUDE  =$(HDF5_HOME)/include
HDF5LIB      = -L$(HDF5_HOME)/lib -lhdf5hl_fortran -lhdf5_hl -lhdf5_fortran -lhdf5 -lz

ifeq ($(USE_STRUMPACK),1)
STRUMPACKLIB = -L${EBROOTSTRUMPACK}/lib64 -lstrumpack \
               -L${EBROOTSCOTCH}/lib64 -lptscotch -lptscotcherr \
               -lscotch -lscotcherr \
               -L${EBROOTPARMETIS}/lib64 -lmetis -lparmetis \
               -L${MKLROOT}/lib/intel64 -lmkl_scalapack_lp64 \
               -lmkl_intel_lp64 -lmkl_intel_thread -lmkl_core \
               -lmkl_blacs_intelmpi_lp64
STRUMPACKINC = -I${EBROOTSTRUMPACK}/includes
endif

ifeq ($(USE_IMAS),1)
     IMASINCLUDE=`pkg-config --cflags-only-I al-fortran`
     IMASLIB=`pkg-config --libs-only-L --libs-only-l al-fortran`

     MUSCLE_INCLUDE=`pkg-config --cflags ymmsl_fortran libmuscle_mpi_fortran libmuscle ymmsl`
     MUSCLE_LIB=`pkg-config --libs ymmsl_fortran libmuscle_mpi_fortran libmuscle ymmsl`

     MUSCLE_INCLUDE=`pkg-config --cflags ymmsl_fortran libmuscle_mpi_fortran ymmsl`
     MUSCLE_LIB=`pkg-config --libs ymmsl_fortran libmuscle_mpi_fortran ymmsl`
endif


ifeq ($(UNIT_TESTS),1)
     # BOOST
     BOOST_HOME ?= $(BOOST_ROOT)
     LIB_BOOST   = -L$(BOOST_HOME)/lib -lboost_math_tr1
     INC_BOOST   = -I$(BOOST_HOME)/include
endif
$(info $(sort $(shell $(FC) --version | grep -oim 1 'intel\|gcc\|gnu' | tr A-Z a-z | sed 's/gcc/gnu/')))
$(info $(COMPILER_FAMILY))
