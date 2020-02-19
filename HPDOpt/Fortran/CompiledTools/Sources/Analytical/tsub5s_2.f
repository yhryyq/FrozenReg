c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort tsub5s_2.f -o tsub5s_2.exe
c
c Picking min. sigma & max. of |mean|/sigma within specified
c zTarget range for "with inner noise" option
      dimension zmean(3130),sigma(3130),ratio(3130),is(25,3130)
      open(unit=2,file='R000z1.file',status='old')
      open(unit=3,file='zsigma.dat',status='old')
      open(unit=4,file='target.ans',status='old')
      rewind(2)
      read(2,*) nrv
      close(2)
      rewind(3)
      rewind(4)
      read(4,*) ncase
      do 50 i=1,ncase
      read(4,*) zmean(i),(is(j,i),j=1,nrv)
      read(3,*) sigma(i)
      ratio(i)=abs(zmean(i))/sigma(i)
c      write(6,*) zmean(i),sigma(i),ratio(i)
   50 continue
      close(3)
      close(4)
      zmin=10.e+10
      zmax=-zmin
      write(6,*) 'OUTPUT :'
c      write(6,*) ' ****************************************************'
c      write(6,*) ' case#  level'
c      do 42 i=1,ncase
c      write(6,5) i,(is(j,i),j=1,nrv)
c   42 continue
c      write(6,*) ' ****************************************************'
c      write(6,*) ' '
c    5 format(i5,4h    ,25i2)
      write(6,*) ' ****************************************************'
      write(6,*) ' case#   mean       sigma  |mean|/sigma    levels'
      do 43 i=1,ncase
c      write(6,1) ix,iy,iw,zmean(i)
    1 format(2i2)
      write(6,2) i,zmean(i),sigma(i),ratio(i),(is(j,i),j=1,nrv)      
    2 format(i5,1h ,3e11.3,4h    ,11i3)
      if(zmin.gt.sigma(i)) then
      zmin = sigma(i)
      ii1=i
      endif
      if(zmax.lt.ratio(i)) then
      ii2=i
      zmax=ratio(i)
      endif
   43 continue
      write(6,*) ' '
      write(6,*) ' *** Minimum sigma at        case #',ii1,' ***'
      write(6,*) ' *** Maximum |mean|/sigma at case #',ii2,' ***'
      write(6,*) ' ****************************************************'
      stop
      end
