#! /bin/tcsh
# compile sensit files for HPDVA
#
#
# Redefine sensitivity with a function used in all the sensitivity calculations
ifort  -O -c -o ./Objects/sendef.o -shared-intel -mcmodel=medium ./Sources/sendef.f
#
ifort  -O -c -o ./Objects/sensit.o -shared-intel -mcmodel=medium ./Sources/sensit.f
ifort  -O -c -o ./Objects/sensitiv.o -shared-intel -mcmodel=medium ./Sources/sensitiv.f
ifort  -O -c -o ./Objects/sensitiv2.o -shared-intel -mcmodel=medium ./Sources/sensitiv2.f
#
ifort  -O -c -o ./Objects/zsensit.o -shared-intel -mcmodel=medium ./Sources/zsensit.f
ifort  -O -c -o ./Objects/zsensit2.o -shared-intel -mcmodel=medium ./Sources/zsensit2.f
ifort  -O -c -o ./Objects/zsensitiv.o -shared-intel -mcmodel=medium ./Sources/zsensitiv.f
ifort  -O -c -o ./Objects/zsensitiv2.o -shared-intel -mcmodel=medium ./Sources/zsensitiv2.f
#
ifort  -O -o ./Objects/LinCpk.exe    -shared-intel  -mcmodel=medium ./Sources/LinCpk.f
ifort  -O -o ./Objects/LinFR.exe     -shared-intel  -mcmodel=medium ./Sources/LinFR.f
ifort  -O -o ./Objects/LinzFR.exe    -shared-intel  -mcmodel=medium ./Sources/LinzFR.f
ifort  -O -c -o ./Objects/Linz.o     -shared-intel  -mcmodel=medium ./Sources/Linz.f
ifort  -O -c -o ./Objects/SLinz.o    -shared-intel  -mcmodel=medium ./Sources/Linz.f
#
