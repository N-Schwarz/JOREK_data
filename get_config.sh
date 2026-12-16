#!/bin/bash
echo "${bamboo_capability_CentOS}"
echo "${bamboo_capability_RedHat}"
if [[ -z "$JOREK_COMPILER" ]]; then
    JOREK_COMPILER="INTEL"
fi
if [ ! -z "${bamboo_capability_CentOS}" ]; then
    if [[ "$JOREK_COMPILER" == "INTEL" ]]; then
        env_file='env_iter_intel.sh'
        mak_file='Makefile_iter_intel_CS8.inc'
    elif [[ "$JOREK_COMPILER" == "GFORTRAN" ]]; then
        env_file='env_iter_gfortran.sh'
        mak_file='Makefile_iter_gfortran.inc'
    else
        echo "COMPILER not known" "$JOREK_COMPILER"
        exit 1
    fi
elif [ ! -z "${bamboo_capability_RedHat}" ]; then
    echo "REDHAT config"
    if [[ "$JOREK_COMPILER" == "INTEL" ]]; then
        env_file='env_iter_intel_RH_2026.sh'
        mak_file='Makefile_iter_intel_RH.inc'
    elif [[ "$JOREK_COMPILER" == "GFORTRAN" ]]; then
        env_file='env_iter_gfortran_RH.sh'
        mak_file='Makefile_iter_gfortran_RH.inc'
    else
        echo "COMPILER not known" "$JOREK_COMPILER"
        exit 1
    fi
else
    echo "Configuration not known"
    exit 1
fi
  
