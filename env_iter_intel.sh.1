#!/bin/bash

# ---------------------------------------------------------------
# ------------------- for CentOS 8 --------------------------
# ---------------------------------------------------------------
if [ ${bamboo_capability_CentOS} == "8" ]; then

. /usr/share/Modules/init/sh
module use /work/imas/etc/modules/all

module load intel/2020b
module load impi/2019.9.304-iccifort-2020.4.304
module load mkl-service/2.3.0-intel-2020b
module load HDF5/1.10.7-iimpi-2020b
module load FFTW/3.3.8-intel-2020b
module load MUMPS/5.3.5-intel-2020b-metis
if [[ ${USE_COMPLEX_PRECOND} == "yes"  ]]; then
    module load PaStiX/5.2.3-intel-2020b-complex
else
    module load PaStiX/5.2.3-intel-2020b
fi
module load SCOTCH/6.1.0-iimpi-2020b 
module load ParMETIS/4.0.3-iimpi-2020b
if [[ ${USE_STRUMPACK} == "1"  ]]; then
    module load STRUMPACK/6.1.0-intel-2020b
fi

if [[ ${USE_IMAS} == "1" ]]; then
    module load IMAS/3.41.0-4.11.10-2020b
fi

export PASTIX_HOME=$EBROOTPASTIX
export MUMPS_HOME=$EBROOTMUMPS
export METIS_HOME=$EBROOTPARMETIS
export SCOTCH_HOME=$EBROOTSCOTCH
export LANG=C
export JOREK_HOST=iter-hpc
export compilethreads=4
export MAKEFLAGS="-j$compilethreads"
export PRERUN="export OMP_NUM_THREADS=4"
export MPIRUN="mpirun -np "
export BATCHCOMMAND="qsub"
export CXXFLAGS=-O0 # problem with stdio library on ITER http://gcc.1065356.n8.nabble.com/g-4-8-fails-with-Ox-option-td953876.html

#export http_proxy=10.10.240.146:8080
#export https_proxy=10.10.240.146:8080

# ---------------------------------------------------------------
# ------------------- for CentOS 7 --------------------------
# ---------------------------------------------------------------
else

eval `tclsh /work/imas/opt/modules-tcl/modulecmd.tcl $(basename $SHELL) autoinit`

module purge

module use /work/imas/etc/modules/all

module load cURL/7.58.0-GCCcore-6.4.0
module load MUMPS/5.1.2-intel-2018a-metis
module load PaStiX/5.2.3-intel-2018a
module load FFTW/3.3.7-intel-2018a
module load HDF5/1.10.1-intel-2018a

export PASTIX_HOME=$EBROOTPASTIX
export MUMPS_HOME=$EBROOTMUMPS
export METIS_HOME=$EBROOTPARMETIS
export SCOTCH_HOME=$EBROOTSCOTCH
export LANG=C
export JOREK_HOST=iter-hpc
export compilethreads=4
export MAKEFLAGS="-j$compilethreads"
export PRERUN="export OMP_NUM_THREADS=4"
export MPIRUN="mpirun -np "
export BATCHCOMMAND="qsub"
export CXXFLAGS=-O0 # problem with stdio library on ITER http://gcc.1065356.n8.nabble.com/g-4-8-fails-with-Ox-option-td953876.html

export http_proxy=10.10.240.146:8080
export https_proxy=10.10.240.146:8080

fi
