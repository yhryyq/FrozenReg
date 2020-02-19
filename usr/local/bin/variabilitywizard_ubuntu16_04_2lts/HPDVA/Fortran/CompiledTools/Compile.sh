#! /bin/tcsh
# compile source files for HPDVA
#
 set j=2
 while ($j <= 9)
 ifort -O -c -o ./Objects/aszp${j}.o -Bstatic -mcmodel=medium ./Sources/aszp${j}.f
 ifort -O -c -o ./Objects/fzp${j}.o  -Bstatic -mcmodel=medium ./Sources/fzp${j}.f
 ifort -O -c -o ./Objects/szfnc${j}.o  -Bstatic -mcmodel=medium ./Sources/szfnc${j}.f
 @ j++
 end
#
ifort -O -c -o ./Objects/fprog1d-3.o -Bstatic  -mcmodel=medium ./Sources/fprog1d-3.f
ifort -O -c -o ./Objects/fprog10d-3.o -Bstatic -mcmodel=medium ./Sources/fprog10d-3.f
# for FRate
ifort -O -c -o ./Objects/prog-1-1d.o -Bstatic  -mcmodel=medium ./Sources/prog-1-1d.f
ifort -O -c -o ./Objects/prog-1-10c.o -Bstatic -mcmodel=medium ./Sources/prog-1-10c.f
# for FRate-2
ifort -O -c -o ./Objects/prog1N.o -Bstatic  -mcmodel=medium ./Sources/prog1N.f
ifort -O -c -o ./Objects/prog10N.o -Bstatic -mcmodel=medium ./Sources/prog10N.f
ifort -O -c -o ./Objects/zprog1N.o -Bstatic -mcmodel=medium ./Sources/zprog1N.f
ifort -O -c -o ./Objects/zprog10N.o -Bstatic -mcmodel=medium ./Sources/zprog10N.f
#
ifort -O -c -o ./Objects/zfprog1d-3.o  -Bstatic -mcmodel=medium ./Sources/zfprog1d-3.f
ifort -O -c -o ./Objects/zfprog10d-3.o -Bstatic -mcmodel=medium ./Sources/zfprog10d-3.f
# for FRate and FRate-2
ifort -O -c -o ./Objects/zprog-1-1d.o  -Bstatic -mcmodel=medium ./Sources/zprog-1-1d.f
ifort -O -c -o ./Objects/zprog-1-10c.o -Bstatic -mcmodel=medium ./Sources/zprog-1-10c.f
#
# the 3 pzs
ifort -O -c -o ./Objects/pzs.o  -Bstatic -mcmodel=medium ./Sources/pzs.f
# utilities for FRate-2
ifort -O -c -o ./Objects/sxutil.o  -Bstatic -mcmodel=medium ./Sources/sxutil.f
#
ifort -O -c -o ./Objects/FRsmin.o -Bstatic -mcmodel=medium ./Sources/FRsmin.f
ifort -O -c -o ./Objects/fzpa.o   -Bstatic -mcmodel=medium ./Sources/fzpa.f
#
# for zdata conversion 
 ifort -O -c -o ./Objects/polylab_1.o -Bstatic -mcmodel=medium ./Sources/polylab_1.f
 ifort -O -c -o ./Objects/polylab_2.o -Bstatic -mcmodel=medium ./Sources/polylab_2.f
 ifort -O -c -o ./Objects/polylab_3.o -Bstatic -mcmodel=medium ./Sources/polylab_3.f
 ifort -O -c -o ./Objects/polylab_4.o -Bstatic -mcmodel=medium ./Sources/polylab_4.f
 ifort -O -c -o ./Objects/polylab_5.o -Bstatic -mcmodel=medium ./Sources/polylab_5.f
 ifort -O -c -o ./Objects/polylab_6.o -Bstatic -mcmodel=medium ./Sources/polylab_6.f
 ifort -O -c -o ./Objects/polylab_7.o -Bstatic -mcmodel=medium ./Sources/polylab_7.f
 ifort -O -c -o ./Objects/polylab_8.o -Bstatic -mcmodel=medium ./Sources/polylab_8.f
 ifort -O -c -o ./Objects/polylab_9.o -Bstatic -mcmodel=medium ./Sources/polylab_9.f

 ifort  -O -c -o ./Objects/Linear.o -Bstatic -mcmodel=medium ./Sources/Linear.f
#
# Redefine sensitivity with a function used in all the sensitivity calculations
ifort  -O -c -o ./Objects/sendef.o -Bstatic -mcmodel=medium ./Sources/sendef.f
#
ifort  -O -c -o ./Objects/sensit.o -Bstatic -mcmodel=medium ./Sources/sensit.f
ifort  -O -c -o ./Objects/sensitiv.o -Bstatic -mcmodel=medium ./Sources/sensitiv.f
ifort  -O -c -o ./Objects/sensitiv2.o -Bstatic -mcmodel=medium ./Sources/sensitiv2.f
#
ifort  -O -c -o ./Objects/zsensit.o -Bstatic -mcmodel=medium ./Sources/zsensit.f
ifort  -O -c -o ./Objects/zsensit2.o -Bstatic -mcmodel=medium ./Sources/zsensit2.f
ifort  -O -c -o ./Objects/zsensitiv.o -Bstatic -mcmodel=medium ./Sources/zsensitiv.f
ifort  -O -c -o ./Objects/zsensitiv2.o -Bstatic -mcmodel=medium ./Sources/zsensitiv2.f
ifort  -O -c -o ./Objects/simul.o -Bstatic -mcmodel=medium ./Sources/simul.f
ifort  -O -c -o ./Objects/zsimul.o -Bstatic -mcmodel=medium ./Sources/zsimul.f
#
ifort  -O -c -o ./Objects/smin.o  -Bstatic -mcmodel=medium ./Sources/smin.f
#
 set j=2
 while ($j <= 10)
 ifort -O -c -o ./Objects/denf${j}.o   -Bstatic -mcmodel=medium ./Sources/denf${j}.f
 ifort -O -c -o ./Objects/sprog${j}.o  -Bstatic -mcmodel=medium ./Sources/sprog${j}.f
  @ j++
 end
#
#  for FRate-2
set j=2
 while ($j <= 9)
 ifort -O -c -o ./Objects/sprogs${j}.o  -Bstatic -mcmodel=medium ./Sources/sprogs${j}.f
  @ j++
 end
#
 set j=1
 while ($j <= 9)
 ifort -O -c -o ./Objects/zfnc${j}.o -Bstatic -mcmodel=medium ./Sources/zfnc${j}.f
 @ j++
 end
#
#  for fzfunc1-2 
  ifort  -O -c -o ./Objects/fzfnc1-2.o -Bstatic -mcmodel=medium ./Sources/fzfnc1-2.f 
#
set j=1
set i=1
while ($j <= 9)
 while ($i <= $j)
  ifort  -O -c -o ./Objects/fzfnc${j}-${i}.o -Bstatic -mcmodel=medium ./Sources/fzfnc${j}-${i}.f 
#
  ifort  -O -o ./Objects/z${j}xtr${i}.exe -Bstatic -mcmodel=medium ./Sources/z${j}xtr${i}.f ./Objects/zfnc${j}.o
  @ i++
 end
set i=1
@ j++
end
#
ifort  -O -c -o ./Objects/dqsf.o -Bstatic -mcmodel=medium ./Sources/dqsf.f
#
ifort  -O -o ./Objects/pearsonfit.exe -Bstatic -mcmodel=medium ./Objects/dqsf.o ./Sources/pearsonfit_15.f
ifort  -O -o ./Objects/rdhist5.exe    -Bstatic -mcmodel=medium ./Sources/rdhist5.f
ifort  -O -o ./Objects/momentfit.exe -Bstatic  -mcmodel=medium ./Objects/dqsf.o ./Sources/momentfit_15.f
ifort  -O -o ./Objects/LinCpk.exe    -Bstatic  -mcmodel=medium ./Sources/LinCpk.f
ifort  -O -o ./Objects/LinFR.exe     -Bstatic  -mcmodel=medium ./Sources/LinFR.f
ifort  -O -o ./Objects/LinzFR.exe    -Bstatic  -mcmodel=medium ./Sources/LinzFR.f
ifort  -O -c -o ./Objects/Linz.o     -Bstatic  -mcmodel=medium ./Sources/Linz.f
ifort  -O -c -o ./Objects/SLinz.o    -Bstatic  -mcmodel=medium ./Sources/Linz.f
#
