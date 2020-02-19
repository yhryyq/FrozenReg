c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort tsub5s_1.f -o tsub5s_1.exe
c
      dimension zmean(3130),sigma(3130),ratio(3130),is(25,3130)
      open(unit=2,file='R000z1.file',status='old')
c      open(unit=3,file='zsigma.dat',status='old')
      open(unit=4,file='target.ans',status='old')
      rewind(2)
      read(2,*) nrv
      close(2)
c      rewind(3)
      rewind(4)
      read(4,*) ncase
      do 50 i=1,ncase
      read(4,*) zmean(i),(is(j,i),j=1,nrv)
c      read(3,*) sigma(i)
c      ratio(i)=abs(zmean(i))/sigma(i)
c      write(6,*) zmean(i),sigma(i),ratio(i)
   50 continue
c      close(3)
      close(4)
      zmin=10.e+10
      zmax=-zmin
      write(6,*) 'Cases within zTarget Range :'
      write(6,*) ' ****************************************************'
      write(6,*) ' case#       z     level'
      do 42 i=1,ncase
      write(6,5) i,zmean(i),(is(j,i),j=1,nrv)
   42 continue
      write(6,*) ' ****************************************************'
      write(6,*) ' '
    5 format(i5,4h    ,e10.3,25i2)
      stop
      end
            


