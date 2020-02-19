#! /bin/tcsh 
# compile source files for HPD_M
#
# for Pearson
 ifort -O -o ./Objects/rdhist5.exe -shared-intel -mcmodel=medium ./Sources/rdhist5.f
 ifort -O -o ./Objects/hist.exe -shared-intel -mcmodel=medium ./Sources/hist.f
 ifort -O -o ./Objects/pearsonfit_new.exe -shared-intel -mcmodel=medium ./Sources/dqsf.f ./Sources/pearsonfit_15.f
 #   c files
 gcc -Wall -c ./Sources/theMain.c  -o ./Objects/theMain.o
 gcc -Wall -Wextra -o ./Objects/zsimu ./Sources/zsimu.c
# for Sensit subroutine to generate formula, links with a Sensit R000.f to form zdata.exe
 ifort -c ./Sources/zsimu2.f -o ./Objects/zsimu2.o

