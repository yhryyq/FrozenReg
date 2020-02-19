#!/bin/tcsh
# Compile source codes in HPD_Opt
#
ifort -O -o ./Objects/zsimu1.exe -shared-intel -mcmodel=medium ./Sources/zsimu1.f
ifort -c    ./Sources/ddsub1.f -o ./Objects/ddsub1.o
ifort -c    ./Sources/ddmean2_35.f -o  ./Objects/ddmean2_35.o
ifort -O -o ./Objects/ddmean1_35d.exe -shared-intel -mcmodel=medium ./Sources/ddmean1_35d.f ./Objects/ddsub1.o
ifort -O -o ./Objects/dmean2_35d.exe  -shared-intel -mcmodel=medium ./Sources/dmean2_35d.f
ifort -O -o ./Objects/ddmean2_1_3n.exe -shared-intel -mcmodel=medium ./Sources/ddmean2_1_3n.f ./Objects/ddsub1.o
ifort -O -o ./Objects/ddmean2_1_3d.exe -shared-intel -mcmodel=medium ./Sources/ddmean2_1_3d.f ./Objects/ddsub1.o
ifort -O -o ./Objects/ddmean2_1_5d.exe -shared-intel -mcmodel=medium ./Sources/ddmean2_1_5d.f ./Objects/ddsub1.o
ifort -O -o ./Objects/ddmean1_35.exe  -shared-intel -mcmodel=medium ./Sources/ddmean1_35.f   ./Objects/ddsub1.o
ifort -O -o ./Objects/sddmean1_35.exe  -shared-intel -mcmodel=medium ./Sources/sddmean1_35.f   ./Objects/ddsub1.o

ifort -c ./Sources/wrt1s.f -o ./Objects/wrt1s.o
ifort -c ./Sources/wrt2s.f -o ./Objects/wrt2s.o
ifort -O -o ./Objects/Analytical/tsub2s.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub2s.f ./Objects/wrttitle.o

ifort -O -o ./Objects/tsub6s.exe ./Sources/tsub6s.f
ifort -O -o ./Objects/tssub6s.exe ./Sources/tssub6s.f
ifort -O -o ./Objects/Analytical/tsub5s_1.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub5s_1.f
ifort -O -o ./Objects/Analytical/tsub5s_2.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub5s_2.f
ifort -O -o ./Objects/Analytical/tsub6s_1.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub6s_1_new.f ./Objects/wrt1s.o
ifort -O -o ./Objects/tsub7s_5.exe -shared-intel -mcmodel=medium ./Sources/tsub7s_5_new.f ./Objects/wrt1s.o ./Objects/wrt2s.o
ifort -O -o ./Objects/Analytical/tsub2s_1.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub2s_1_new.f ./Objects/wrttitle.o
# For Lab data
ifort -O -c ./Sources/zfprog10d-3.f  -o ./Objects/zfprog10d-3.o
ifort -c ./Sources/zfnc2_new.f -o ./Objects/zfnc2.o

#  Replace ifort -c ./Sources/zfnc3_new.f -o ./Objects/zfnc3.o
ifort -c ./Sources/zfnc3_new.f -o ./Objects/zfnc3.o
#ifort -c ./Sources/zfnc3.f -o ./Objects/zfnc3.o
ifort -c ./Sources/zfnc4_new.f -o ./Objects/zfnc4.o
ifort -c ./Sources/zfnc5_new.f -o ./Objects/zfnc5.o
ifort -c ./Sources/zfnc6_new.f -o ./Objects/zfnc6.o
ifort -c ./Sources/tzmain1_35.f -o ./Objects/tzmain1_35.o
ifort -c ./Sources/tzmain2_35.f -o ./Objects/tzmain2_35.o
ifort -c ./Sources/minsig.f     -o ./Objects/minsig.o
#
ifort -o ./Objects/LabData/zsimu1.exe -shared-intel -mcmodel=medium ./Sources/LabData/zsimu1.f
#
ifort -c ./Sources/LabData/wrtlab1.f   -o ./Objects/LabData/wrtlab1.o
ifort -o ./Objects/LabData/tsub2s.exe  -shared-intel -mcmodel=medium  ./Sources/LabData/tsub2s.f ./Objects/LabData/wrtlab1.o
ifort -o ./Objects/LabData/tssub2s.exe  -shared-intel -mcmodel=medium  ./Sources/LabData/tssub2s.f ./Objects/LabData/wrtlab1.o
ifort -o ./Objects/LabData/tsub2s_1.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub2s_1_new.f ./Objects/LabData/wrtlab1.o
#
ifort -c ./Sources/wrttitle.f   -o ./Objects/wrttitle.o
#
ifort -o ./Objects/LabData/tsub2_2.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub2_2.f ./Objects/zfnc2.o ./Objects/wrttitle.o
ifort -o ./Objects/LabData/tssub2_2.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub2_2.f ./Objects/zfnc2.o ./Objects/wrttitle.o
ifort -o ./Objects/LabData/tsub2_3.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub2_3.f ./Objects/zfnc3.o ./Objects/wrttitle.o
ifort -o ./Objects/LabData/tssub2_3.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub2_3.f ./Objects/zfnc3.o ./Objects/wrttitle.o
ifort -o ./Objects/LabData/tsub2_4.exe  -shared-intel -mcmodel=medium ./Sources/LabData/tsub2_4.f ./Objects/zfnc4.o ./Objects/wrttitle.o
ifort -o ./Objects/LabData/tssub2_4.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub2_4.f ./Objects/zfnc4.o ./Objects/wrttitle.o
ifort -o ./Objects/LabData/tsub2_5.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub2_5.f ./Objects/zfnc5.o ./Objects/wrttitle.o
ifort -o ./Objects/LabData/tssub2_5.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub2_5.f ./Objects/zfnc5.o ./Objects/wrttitle.o
ifort -o ./Objects/LabData/tsub2_6.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub2_6.f ./Objects/zfnc6.o ./Objects/wrttitle.o
ifort -o ./Objects/LabData/tssub2_6.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub2_6.f ./Objects/zfnc6.o ./Objects/wrttitle.o
#
ifort -c ./Sources/csub2_s1.f -o ./Objects/csub2_s1.o

ifort -o ./Objects/LabData/csub2_2.exe -shared-intel -mcmodel=medium ./Sources/LabData/csub2_2_new1.f ./Objects/zfnc2.o ./Objects/csub2_s1.o
ifort -o ./Objects/LabData/csub2_3.exe -shared-intel -mcmodel=medium ./Sources/LabData/csub2_3_new1.f ./Objects/zfnc3.o ./Objects/csub2_s1.o
ifort -o ./Objects/LabData/csub2_4.exe -shared-intel -mcmodel=medium ./Sources/LabData/csub2_4_new1.f ./Objects/zfnc4.o ./Objects/csub2_s1.o
ifort -o ./Objects/LabData/csub2_5.exe -shared-intel -mcmodel=medium ./Sources/LabData/csub2_5_new1.f ./Objects/zfnc5.o ./Objects/csub2_s1.o
ifort -o ./Objects/LabData/csub2_6.exe -shared-intel -mcmodel=medium ./Sources/LabData/csub2_6_new1.f ./Objects/zfnc6.o ./Objects/csub2_s1.o

# inner noise - not used
ifort -o ./Objects/LabData/tssub5s_2.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub5s_2.f

#
ifort -o ./Objects/LabData/tsub6s_1.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub6s_1_new.f ./Objects/wrt1s.o 
ifort -o ./Objects/LabData/tsub8s.exe -shared-intel -mcmodel=medium  ./Sources/LabData/tsub8s_new1.f
#  version for 10 cases to display
ifort -o ./Objects/LabData/tsub8s_1z.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub8s_1z.f
#
ifort -o ./Objects/LabData/tsub5_2.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub5_2_new1.f
ifort -o ./Objects/LabData/tssub5_2.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub5_2.f


ifort -o ./Objects/LabData/tsub5_3.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub5_3_new1.f
ifort -o ./Objects/LabData/tssub5_3.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub5_3.f

ifort -o ./Objects/LabData/tsub5_4.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub5_4_new1.f
ifort -o ./Objects/LabData/tssub5_4.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub5_4.f

ifort -o ./Objects/LabData/tsub5_5.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub5_5_new1.f
ifort -o ./Objects/LabData/tssub5_5.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub5_5.f

ifort -o ./Objects/LabData/tsub5_6.exe -shared-intel -mcmodel=medium ./Sources/LabData/tsub5_6_new1.f
ifort -o ./Objects/LabData/tssub5_6.exe -shared-intel -mcmodel=medium ./Sources/LabData/tssub5_6.f

#
ifort -o ./Objects/plot_new.exe -shared-intel -mcmodel=medium ./Sources/plot_new.f
#   generate x25s.ans for the spreads
ifort -o ./Objects/plot_spread.exe -shared-intel -mcmodel=medium ./Sources/plot_spread.f
ifort -o ./Objects/data2.exe  -shared-intel -mcmodel=medium  ./Sources/data2.f  
#  for Analytical
ifort -O -c ./Sources/fprog10d-3.f -o ./Objects/fprog10d-3.o
ifort -O -c ./Sources/smin.f       -o ./Objects/smin.o
ifort -O -c ./Sources/zdenf1.f     -o ./Objects/zdenf1.o
ifort -O -c ./Sources/zdenf2.f     -o ./Objects/zdenf2.o
ifort -O -c ./Sources/zdenf3.f     -o ./Objects/zdenf3.o
ifort -O -c ./Sources/zdenf4.f     -o ./Objects/zdenf5.o
ifort -O -c ./Sources/zdenf5.f     -o ./Objects/zdenf5.o
ifort -O -c ./Sources/zdenf6.f     -o ./Objects/zdenf6.o
ifort -O -c ./Sources/zdenf7.f     -o ./Objects/zdenf7.o
ifort -O -c ./Sources/zdenf8.f     -o ./Objects/zdenf8.o 
ifort -O -c ./Sources/zdenf9.f     -o ./Objects/zdenf9.o
ifort -O -c ./Sources/sdenf1.f     -o ./Objects/sdenf1.o
ifort -O -c ./Sources/sdenf2.f     -o ./Objects/sdenf2.o
ifort -O -c ./Sources/sdenf3.f     -o ./Objects/sdenf3.o
ifort -O -c ./Sources/sdenf4.f     -o ./Objects/sdenf4.o
ifort -O -c ./Sources/sdenf5.f     -o ./Objects/sdenf5.o
ifort -O -c ./Sources/sdenf6.f     -o ./Objects/sdenf6.o
ifort -O -c ./Sources/sdenf7.f     -o ./Objects/sdenf7.o
ifort -O -c ./Sources/sdenf8.f     -o ./Objects/sdenf8.o
ifort -O -c ./Sources/sdenf9.f     -o ./Objects/sdenf9.o
#
ifort -c ./Sources/chk1.f -o ./Objects/chk1.o
ifort -c ./Sources/chk2.f -o ./Objects/chk2.o
ifort -c ./Sources/chk3.f -o ./Objects/chk3.o
ifort -c ./Sources/chk4.f -o ./Objects/chk4.o
ifort -c ./Sources/chk5.f -o ./Objects/chk5.o
ifort -c ./Sources/chk6.f -o ./Objects/chk6.o
#
ifort -c ./Sources/csub2s.f -o ./Objects/csub2s.o
ifort -o ./Objects/Analytical/csub2_2.exe -shared-intel -mcmodel=medium ./Sources/Analytical/csub2_2_new1.f ./Objects/zfnc2.o ./Objects/chk2.o ./Objects/csub2s.o
ifort -o ./Objects/Analytical/csub2_3.exe -shared-intel -mcmodel=medium ./Sources/Analytical/csub2_3_new1.f ./Objects/zfnc3.o ./Objects/chk3.o ./Objects/csub2s.o
ifort -o ./Objects/Analytical/csub2_4.exe -shared-intel -mcmodel=medium ./Sources/Analytical/csub2_4_new1.f ./Objects/zfnc4.o ./Objects/chk4.o ./Objects/csub2s.o
ifort -o ./Objects/Analytical/csub2_5.exe -shared-intel -mcmodel=medium ./Sources/Analytical/csub2_5_new1.f ./Objects/zfnc5.o ./Objects/chk5.o ./Objects/csub2s.o
ifort -o ./Objects/Analytical/csub2_6.exe -shared-intel -mcmodel=medium  ./Sources/Analytical/csub2_6_new1.f ./Objects/zfnc6.o ./Objects/chk6.o ./Objects/csub2s.o
ifort -o ./Objects/Analytical/tsub2_1.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub2_1.f ./Objects/wrttitle.o
ifort -o ./Objects/Analytical/tsub2_2.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub2_2.f ./Objects/wrttitle.o
ifort -o ./Objects/Analytical/tsub2_3.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub2_3.f ./Objects/wrttitle.o
ifort -o ./Objects/Analytical/tsub2_4.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub2_4.f ./Objects/wrttitle.o
ifort -o ./Objects/Analytical/tsub2_5.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub2_5.f ./Objects/wrttitle.o
ifort -o ./Objects/Analytical/tsub2_6.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub2_6.f ./Objects/wrttitle.o
ifort -o ./Objects/Analytical/tsub8s.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub8s_new1.f
# sabina add version for 10 cases to display
ifort -o ./Objects/Analytical/tsub8s_1.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub8s_1.f
ifort -o ./Objects/Analytical/tsub5_1.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub5_1_new.f
ifort -o ./Objects/Analytical/tsub5_2.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub5_2_new.f
ifort -o ./Objects/Analytical/tsub5_3.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub5_3_new.f
ifort -o ./Objects/Analytical/tsub5_4.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub5_4_new.f
ifort -o ./Objects/Analytical/tsub5_5.exe -shared-intel -mcmodel=medium ./Sources/Analytical/tsub5_5_new.f
ifort -o ./Objects/Analytical/tsub5_6.exe -shared-intel -mcmodel=medium  ./Sources/Analytical/tsub5_6_new.f
#
ifort -c ./Sources/tzmain.f -o ./Objects/tzmain.o
#
