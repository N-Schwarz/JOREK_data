#!/bin/bash

. /etc/bashrc

module load SCOTCH/7.0.4-iimpi-2023b
module load MUMPS/5.7.2-intel-2023b-parmetis
if [[ "$USE_COMPLEX_PRECOND" == "yes"  ]]; then
    module load PaStiX/5.2.3-intel-2020b-complex
else
    module load PaStiX/5.2.3-intel-2023b
fi

module load FFTW/3.3.10-GCC-13.2.0
module load STRUMPACK/7.1.0-intel-2023b
module load HDF5/1.14.3-iimpi-2023b

if [[ -f reg_tests/dd_v4 ]]; then
    source reg_tests/dd_v4
fi
echo "CHECK VARS" $USE_IMAS $IMAS_DD4
if [[  "$USE_IMAS" == "1" ]]; then
    if [[ "$IMAS_DD4" == "yes" ]]; then
        if [[ -v DD_VERSION ]]; then
            if [[ "$DD_VERSION" == "4.1.0" ]]; then
                echo "load IMAS DD4.1.0"
                module load IMAS-Fortran/5.5.0-intel-2023b-DD-4.1.0
                module load IMAS-Python/2.1.0-intel-2023b
		module load matplotlib/3.8.2-iimkl-2023b
            else
                echo "IMAS VERSION" $DD_VERSION "does not exist"
            fi
        else
            echo "load IMAS DD4.0"
            module load IMAS-AL-Fortran/5.3.0-intel-2023b-DD-4.0.0
            module load IMAS-AL-Python/5.3.1-intel-2023b-DD-4.0.0
	    module load matplotlib/3.8.2-iimkl-2023b
        fi
    else
        module load IMAS/3.42.0-intel-2023b
    fi
fi

module list
echo "COMPILERFAMILE" $COMPILER_FAMILY
export PASTIX_HOME=$EBROOTPASTIX
export MUMPS_HOME=$EBROOTMUMPS
export METIS_HOME=$EBROOTPARMETIS
export SCOTCH_HOME=$EBROOTSCOTCH
export MKL_HOME=$EBROOTIMKL
#export HDF5_HOME=$EBROOTHDF5
export LANG=C
export JOREK_HOST=iter-hpc
export MPIRUN="mpiexec.hydra -n "
export BATCHCOMMAND="qsub"
export CXXFLAGS=-O0 # problem with stdio library on ITER http://gcc.1065356.n8.nabble.com/g-4-8-fails-with-Ox-option-td953876.html


