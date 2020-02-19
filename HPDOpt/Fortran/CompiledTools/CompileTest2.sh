#!/bin/tcsh
# Compile source code for test of Lagrange interpolation in HPD_Opt
#
# the f file  from HPDOpt
ifort -c ./Sources/zfnc3_new.f -o ./Sources/zfnc3.o

# the f file generated for the test
ifort -o ./Sources/tlagrangeopt.exe -shared-intel -mcmodel=medium ./Sources/zfnc3.o ./Sources/tlagrangeopt.f 
