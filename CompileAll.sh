#! /bin/tcsh 
# compile Fortran  for all the HPD tools
#
# for HPD_M
 cd ./HPDM/Fortran/CompiledTools
 ./Compile.sh
# for HPD_Opt
 cd ../../../HPDOpt/Fortran/CompiledTools
 ./Compile.sh
#cd ../../../HPDOpt/CSource/CompiledTools
# ./Compile.sh
# for HPD_VA
 cd ../../../HPDVA/Fortran/CompiledTools
 ./Compile.sh

