#! /bin/tcsh
# compile source files for HPDVA
#
 set j=2
 while ($j <= 9)
 gfortran  -c -o ./Objects/aszp${j}.o  ./Sources/aszp${j}.f
 gfortran -c -o ./Objects/fzp${j}.o   ./Sources/fzp${j}.f
 gfortran -c -o ./Objects/szfnc${j}.o   ./Sources/szfnc${j}.f
 @ j++
 end
#
gfortran -O -c -o ./Objects/fprog1d-3.o  ./Sources/fprog1d-3.f
gfortran -O -c -o ./Objects/fprog10d-3.o  ./Sources/fprog10d-3.f
gfortran -O -c -o ./Objects/prog-1-1d.o  ./Sources/prog-1-1d.f
gfortran -O -c -o ./Objects/prog-1-10c.o  ./Sources/prog-1-10c.f
#
gfortran -O -c -o ./Objects/zfprog1d-3.o   ./Sources/zfprog1d-3.f
gfortran -O -c -o ./Objects/zfprog10d-3.o  ./Sources/zfprog10d-3.f
gfortran -O -c -o ./Objects/zprog-1-1d.o   ./Sources/zprog-1-1d.f
gfortran -O -c -o ./Objects/zprog-1-10c.o  ./Sources/zprog-1-10c.f
#
gfortran -O -c -o ./Objects/FRsmin.o  ./Sources/FRsmin.f
gfortran -O -c -o ./Objects/fzpa.o    ./Sources/fzpa.f
#
 gfortran  -O -c -o ./Objects/Linear.o  ./Sources/Linear.f
#
# Redefine sensitivity with a function used in all the sensitivity calculations
gfortran  -O -c -o ./Objects/sendef.o   ./Sources/sendef.f
#
gfortran  -O -c -o ./Objects/sensit.o  ./Sources/sensit.f
gfortran  -O -c -o ./Objects/sensitiv.o   ./Sources/sensitiv.f
gfortran  -O -c -o ./Objects/sensitiv2.o  -mcmodel=medium ./Sources/sensitiv2.f
#
gfortran  -O -c -o ./Objects/zsensit.o  ./Sources/zsensit.f
gfortran  -O -c -o ./Objects/zsensit2.o  ./Sources/zsensit2.f
gfortran  -O -c -o ./Objects/zsensitiv.o  ./Sources/zsensitiv.f
gfortran  -O -c -o ./Objects/zsensitiv2.o  ./Sources/zsensitiv2.f
gfortran  -O -c -o ./Objects/simul.o  ./Sources/simul.f
gfortran  -O -c -o ./Objects/zsimul.o  ./Sources/zsimul.f
#
gfortran  -O -c -o ./Objects/smin.o  -shared-intel -mcmodel=medium ./Sources/smin.f
#
 set j=2
 while ($j <= 10)
 gfortran -O -c -o ./Objects/denf${j}.o    ./Sources/denf${j}.f
 gfortran -O -c -o ./Objects/sprog${j}.o   ./Sources/sprog${j}.f
  @ j++
 end
#
 set j=1
 while ($j <= 9)
 gfortran -O -c -o ./Objects/zfnc${j}.o  ./Sources/zfnc${j}.f
 @ j++
 end
#
set j=1
set i=1
while ($j <= 9)
 while ($i <= $j)
  gfortran  -O -c -o ./Objects/fzfnc${j}-${i}.o  ./Sources/fzfnc${j}-${i}.f 
#
  gfortran  -O -o ./Objects/z${j}xtr${i}.exe  ./Sources/z${j}xtr${i}.f ./Objects/zfnc${j}.o
  @ i++
 end
set i=1
@ j++
end
#
gfortran  -O -c -o ./Objects/dqsf.o ./Sources/dqsf.f
#
gfortran  -O -o ./Objects/pearsonfit.exe  ./Objects/dqsf.o ./Sources/pearsonfit_15.f
gfortran  -O -o ./Objects/rdhist5.exe     ./Sources/rdhist5.f
gfortran  -O -o ./Objects/momentfit.exe  ./Objects/dqsf.o ./Sources/momentfit_15.f
gfortran  -O -o ./Objects/LinCpk.exe     ./Sources/LinCpk.f
gfortran  -O -o ./Objects/LinFR.exe      ./Sources/LinFR.f
gfortran  -O -o ./Objects/LinzFR.exe     ./Sources/LinzFR.f
gfortran  -O -c -o ./Objects/Linz.o      ./Sources/Linz.f
gfortran  -O -c -o ./Objects/SLinz.o     ./Sources/Linz.f
#
