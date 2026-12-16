#!/bin/bash
#eval `tclsh /work/imas/opt/modules-tcl/modulecmd.tcl $(basename $SHELL) autoinit`

. /usr/share/Modules/init/sh
module purge

#module use /work/imas/opt/EasyBuild/modules/all
#module use /work/imas/etc/modules/all

module use /work/imas/etc/modules/all

# There is an issue with PaStiX/5.2.3, use an older version
module load foss/2020b
module load PaStiX/5.2.3-foss-2020b
module load MUMPS/5.3.5-foss-2020b-metis
module load HDF5/1.10.7-gompi-2020b

export LANG=C
export JOREK_HOST=iter-hpc
export compilethreads=4
export MAKEFLAGS="-j$compilethreads"
export PRERUN="export OMP_NUM_THREADS=4"
export MPIRUN="mpirun -np "
export BATCHCOMMAND="qsub"

export MPIRUN='mpirun --allow-run-as-root -n'
