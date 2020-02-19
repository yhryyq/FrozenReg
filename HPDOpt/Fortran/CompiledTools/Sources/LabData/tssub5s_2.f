c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort tssub5s_2.f -o tssub5s_2.exe
c
c Picking min. sigma & max. of |mean|/sigma within specified
c zTarget range for "with inner noise" option
      dimension zmean(3130),sigma(3130),ratio(3130),is(25,3130)
      open(unit=2,file='R000z1.file',status='old')
      open(unit=3,file='zsigma2.dat',status='old')
      open(unit=4,file='target2.ans',status='old')
      open(unit=5,file='target.dat',status='old')
      rewind(2)
      read(2,*) nrv
      close(2)
      rewind(3)
      rewind(4)
      rewind(5)
c     Read the target range information to get the lower and upper bound
      read(5,*) target,offset
      close(5)
      target1=target-offset
      target2=target+offset
      read(4,*) ncase
      do 50 i=1,ncase
      read(4,*) zmean(i),(is(j,i),j=1,nrv)
      read(3,*) sigma(i)
      ratio(i)=abs(zmean(i))/sigma(i)
   50 continue
      close(3)
      close(4)
      zmin=10.e+10
      zmax=-zmin
c     Number of zmeans that pass the test for the target range
      ii = 0
      write(6,*) 'OUTPUT :'
      write(6,*) ' ****************************************************'
      write(6,*) ' case#   mean       sigma  |mean|/sigma    levels'
      do 43 i=1,ncase
c     The test
      if(zmean(i).lt.target1.or.zmean(i).gt.target2) go to 43
      ii = ii + 1
    1 format(2i2)
      write(6,2) ii,zmean(i),sigma(i),ratio(i),(is(j,i),j=1,nrv)      
    2 format(i5,1h ,3e11.3,4h    ,11i3)
      if(zmin.gt.sigma(i)) then
      zmin = sigma(i)
      ii1=ii
      endif
      if(zmax.lt.ratio(i)) then
      ii2=ii
      zmax=ratio(i)
      endif
   43 continue
      write(6,*) ' '
      write(6,*) ' *** Minimum sigma at        case #',ii1,' ***'
      write(6,*) ' *** Maximum |mean|/sigma at case #',ii2,' ***'
      write(6,*) ' ****************************************************'
      stop
      end
