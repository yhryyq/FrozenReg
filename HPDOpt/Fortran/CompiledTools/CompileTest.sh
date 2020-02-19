#!/bin/tcsh
# Compile source code for test of Lagrange interpolation in HPD_Opt
#
# the f files copied from HPDVA
ifort -c ./Sources/zfnc3.f -o ./Sources/zfnc3.o
ifort -c ./Sources/zfnc2.f -o ./Sources/zfnc2.o

# the f files generated for the tests
ifort -o ./Sources/tlagrange3.exe -shared-intel -mcmodel=medium ./Sources/zfnc3.o ./Sources/tlagrange3.f 
ifort -o ./Sources/tlagrange2.exe -shared-intel -mcmodel=medium ./Sources/zfnc2.o ./Sources/tlagrange2.f 
