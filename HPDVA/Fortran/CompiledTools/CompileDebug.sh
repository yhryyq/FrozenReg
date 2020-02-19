#! /bin/tcsh
# compile source files for HPDVA with symbols for debugger '-debug' option
#
 set j=2
 while ($j <= 9)
ifort -debug all -check all -O0 -c  -o ./Objects/aszp${j}.o -shared-intel -mcmodel=medium ./Sources/aszp${j}.f
ifort -debug all -check all -O0 -c  -o ./Objects/fzp${j}.o  -shared-intel -mcmodel=medium ./Sources/fzp${j}.f
ifort -debug all -check all -O0 -c  -o ./Objects/szfnc${j}.o  -shared-intel -mcmodel=medium ./Sources/szfnc${j}.f
 @ j++
 end
#
ifort -debug all -check all -O0 -c -o ./Objects/fprog1d-3.o -shared-intel  -mcmodel=medium ./Sources/fprog1d-3.f
ifort -debug all -check all -O0 -c -o ./Objects/fprog10d-3.o -shared-intel -mcmodel=medium ./Sources/fprog10d-3.f
# for FRate
ifort -debug all -check all -O0 -c -o ./Objects/prog-1-1d.o -shared-intel  -mcmodel=medium ./Sources/prog-1-1d.f
ifort -debug all -check all -O0 -c -o ./Objects/prog-1-10c.o -shared-intel -mcmodel=medium ./Sources/prog-1-10c.f
#
# for FRate-2
ifort -debug all -check all -O0 -c -o ./Objects/prog1N.o -shared-intel  -mcmodel=medium ./Sources/prog1N.f
ifort -debug all -check all -O0 -c -o ./Objects/prog10N.o -shared-intel -mcmodel=medium ./Sources/prog10N.f
ifort -debug all -check all -O0 -c -o ./Objects/zprog1N.o -shared-intel -mcmodel=medium ./Sources/zprog1N.f
ifort -debug all -check all -O0 -c -o ./Objects/zprog10N.o -shared-intel -mcmodel=medium ./Sources/zprog10N.f
#
ifort -debug all -check all -O0 -c -o ./Objects/zfprog1d-3.o  -shared-intel -mcmodel=medium ./Sources/zfprog1d-3.f
ifort -debug all -check all -O0 -c -o ./Objects/zfprog10d-3.o -shared-intel -mcmodel=medium ./Sources/zfprog10d-3.f
# for FRate and FRate-2
ifort -debug all -check all -O0 -c -o ./Objects/zprog-1-1d.o  -shared-intel -mcmodel=medium ./Sources/zprog-1-1d.f
ifort -debug all -check all -O0 -c -o ./Objects/zprog-1-10c.o -shared-intel -mcmodel=medium ./Sources/zprog-1-10c.f
#
# the 3 pzs
ifort -debug all -check all -O0 -c -o ./Objects/pzs.o  -shared-intel -mcmodel=medium ./Sources/pzs.f
# utilities for FRate-2
ifort -debug all -check all -O0 -c -o ./Objects/sxutil.o  -shared-intel -mcmodel=medium ./Sources/sxutil.f
#
ifort -debug all -check all -O0 -c -o ./Objects/FRsmin.o -shared-intel -mcmodel=medium ./Sources/FRsmin.f
ifort -debug all -check all -O0 -c -o ./Objects/fzpa.o   -shared-intel -mcmodel=medium ./Sources/fzpa.f
#
# for zdata conversion 
 ifort -debug all -check all -O0 -c -o ./Objects/polylab_1.o -shared-intel -mcmodel=medium ./Sources/polylab_1.f
 ifort -debug all -check all -O0 -c -o ./Objects/polylab_2.o -shared-intel -mcmodel=medium ./Sources/polylab_2.f
 ifort -debug all -check all -O0 -c -o ./Objects/polylab_3.o -shared-intel -mcmodel=medium ./Sources/polylab_3.f
 ifort -debug all -check all -O0 -c -o ./Objects/polylab_4.o -shared-intel -mcmodel=medium ./Sources/polylab_4.f
 ifort -debug all -check all -O0 -c -o ./Objects/polylab_5.o -shared-intel -mcmodel=medium ./Sources/polylab_5.f
 ifort -debug all -check all -O0 -c -o ./Objects/polylab_6.o -shared-intel -mcmodel=medium ./Sources/polylab_6.f
 ifort -debug all -check all -O0 -c -o ./Objects/polylab_7.o -shared-intel -mcmodel=medium ./Sources/polylab_7.f
 ifort -debug all -check all -O0 -c -o ./Objects/polylab_8.o -shared-intel -mcmodel=medium ./Sources/polylab_8.f
 ifort -debug all -check all -O0 -c -o ./Objects/polylab_9.o -shared-intel -mcmodel=medium ./Sources/polylab_9.f

#
ifort -debug all -check all -O0 -c -o ./Objects/zfprog1d-3.o  -shared-intel -mcmodel=medium ./Sources/zfprog1d-3.f
ifort -debug all -check all -O0 -c -o ./Objects/zfprog10d-3.o -shared-intel -mcmodel=medium ./Sources/zfprog10d-3.f
ifort -debug all -check all -O0 -c -o ./Objects/zprog-1-1d.o  -shared-intel -mcmodel=medium ./Sources/zprog-1-1d.f
ifort -debug all -check all -O0 -c -o ./Objects/zprog-1-10c.o -shared-intel -mcmodel=medium ./Sources/zprog-1-10c.f
#
ifort -debug all -check all -O0 -c -o ./Objects/FRsmin.o -shared-intel -mcmodel=medium ./Sources/FRsmin.f
ifort -debug all -check all -O0 -c -o ./Objects/fzpa.o   -shared-intel -mcmodel=medium ./Sources/fzpa.f
#
ifort -debug all -check all -O0 -c -o ./Objects/Linear.o -shared-intel -mcmodel=medium ./Sources/Linear.f
#
# Redefine sensitivity with a function used in all the sensitivity calculations
ifort -debug all -check all -O0 -c -o ./Objects/sendef.o -shared-intel -mcmodel=medium ./Sources/sendef.f
#
ifort -debug all -check all -O0 -c -o ./Objects/sensit.o -shared-intel -mcmodel=medium ./Sources/sensit.f
ifort -debug all -check all -O0 -c -o ./Objects/sensitiv.o -shared-intel -mcmodel=medium ./Sources/sensitiv.f
ifort -debug all -check all -O0 -c -o ./Objects/sensitiv2.o -shared-intel -mcmodel=medium ./Sources/sensitiv2.f
#
ifort -debug all -check all -O0 -c -o ./Objects/zsensit.o -shared-intel -mcmodel=medium ./Sources/zsensit.f
ifort -debug all -check all -O0 -c -o ./Objects/zsensit2.o -shared-intel -mcmodel=medium ./Sources/zsensit2.f
ifort -debug all -check all -O0 -c -o ./Objects/zsensitiv.o -shared-intel -mcmodel=medium ./Sources/zsensitiv.f
ifort -debug all -check all -O0 -c -o ./Objects/zsensitiv2.o -shared-intel -mcmodel=medium ./Sources/zsensitiv2.f
ifort -debug all -check all -O0 -c -o ./Objects/simul.o -shared-intel -mcmodel=medium ./Sources/simul.f
ifort -debug all -check all -O0 -c -o ./Objects/zsimul.o -shared-intel -mcmodel=medium ./Sources/zsimul.f
#
ifort -debug all -check all -O0 -c -o ./Objects/smin.o  -shared-intel -mcmodel=medium ./Sources/smin.f
#
#
#  for fzfunc1-2 
  ifort -debug all -check all -O0 -c -o ./Objects/fzfnc1-2.o -shared-intel -mcmodel=medium ./Sources/fzfnc1-2.f 
#
 set j=2
 while ($j <= 10)
 ifort -debug all -check all -O0 -c -o ./Objects/denf${j}.o   -shared-intel -mcmodel=medium ./Sources/denf${j}.f
 ifort -debug all -check all -O0 -c -o ./Objects/sprog${j}.o  -shared-intel -mcmodel=medium ./Sources/sprog${j}.f
  @ j++
 end
#
#  for FRate-2
set j=2
 while ($j <= 9)
ifort -debug all -check all -O0 -c -o ./Objects/sprogs${j}.o  -shared-intel -mcmodel=medium ./Sources/sprogs${j}.f
  @ j++
 end
#
 set j=1
 while ($j <= 9)
ifort -debug all -check all -O0 -c -o ./Objects/zfnc${j}.o -shared-intel -mcmodel=medium ./Sources/zfnc${j}.f
 @ j++
 end
#
#  for fzfunc1-2 
ifort -debug all -check all -O0 -c -o ./Objects/fzfnc1-2.o -shared-intel -mcmodel=medium ./Sources/fzfnc1-2.f 
#
set j=1
set i=1
while ($j <= 9)
 while ($i <= $j)
ifort -debug all -check all -O0 -c -o ./Objects/fzfnc${j}-${i}.o -shared-intel -mcmodel=medium ./Sources/fzfnc${j}-${i}.f 
#
ifort -debug all -check all -O0 -o ./Objects/z${j}xtr${i}.exe -shared-intel -mcmodel=medium ./Sources/z${j}xtr${i}.f ./Objects/zfnc${j}.o
  @ i++
 end
set i=1
@ j++
end
#
ifort -debug all -check all -O0 -c -o ./Objects/dqsf.o -shared-intel -mcmodel=medium ./Sources/dqsf.f
#
ifort -debug all -check all -O0 -o  ./Objects/pearsonfit.exe -shared-intel -mcmodel=medium ./Objects/dqsf.o ./Sources/pearsonfit_15.f
ifort -debug all -check all -O0 -o  ./Objects/rdhist5.exe    -shared-intel -mcmodel=medium ./Sources/rdhist5.f
ifort -debug all -check all -O0 -o  ./Objects/momentfit.exe -shared-intel  -mcmodel=medium ./Objects/dqsf.o ./Sources/momentfit_15.f
ifort -debug all -check all -O0 -o ./Objects/LinCpk.exe    -shared-intel  -mcmodel=medium ./Sources/LinCpk.f
ifort -debug all -check all -O0 -o ./Objects/LinFR.exe     -shared-intel  -mcmodel=medium ./Sources/LinFR.f
ifort -debug all -check all -O0 -o ./Objects/LinzFR.exe    -shared-intel  -mcmodel=medium ./Sources/LinzFR.f
ifort -debug all -check all -O0 -c -o ./Objects/Linz.o     -shared-intel  -mcmodel=medium ./Sources/Linz.f
ifort -debug all -check all -O0 -c -o ./Objects/SLinz.o    -shared-intel  -mcmodel=medium ./Sources/Linz.f
#
