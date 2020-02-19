c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort tsub6s.f -o tsub6s.exe
c
c Picking mini. of sigma and maxi. of mean/sigma for cases within 
c specified zTarget
      dimension zmean(3130),sigma(3130),ratio(3130)
     1,ds(3130),dds(3130),ix(11,3130)
      open(unit=2,file='option_l.dat',status='old')
      if ( optmm .eq. 0 ) open(unit=3,file='zsigma.dat',status='old')
      open(unit=4,file='ddms.ans',status='old')
      open(unit=8,file='R000z1.file',status='old')
      rewind(8)
      read(8,*) nrv
      close(8)
      open(unit=8,file='target.ans',status='old')
      rewind(8)
      read(8,*) ncase
      do 100 i =1,ncase
      read(8,*) z,(ix(j,i),j=1,nrv)
  100 continue
      close(8)
      open(unit=8,file='target.dat',status='old')
      rewind(8)
      read(8,*) tm,dtm
      close(8)
      bdl=tm-dtm
      bdh=tm+dtm
      rewind(2)
      read(2,*) n1,n2,optdd,optmm
      close(2)
      if ( optmm .eq. 0 ) rewind(3)
      rewind(4)
      read(4,*) ncase
      do 50 i=1,ncase
      read(4,*) zmean(i),dds(i)
      ds(i)=0.0
      if ( optmm .eq. 0 ) read(3,*) ds(i)
      sigma(i)=sqrt(dds(i)*dds(i)+ds(i)*ds(i))
      ratio(i)=abs(zmean(i))/sigma(i)
c      write(6,*) zmean(i),sigma(i),ratio(i)
   50 continue
      if ( optmm .eq. 0 ) close(3)
      close(4)
      zmin=10.e+10
      zmax=-zmin
      zmin1=zmin
      zmax1=zmax
      ii3=0
      ii4=0
      write(6,*) 'OUTPUT :'
      write(6,*) ' ****************************************************'
      if ( optmm.eq.0 ) then
      write(6,*) ' case#   levels    mean        xsigz       ysigz      
     1   sigmaz  |mean|/sigmaz'
      else
      write(6,*) ' case#   levels   mean       sigma  |mean|/sigma'
      endif
      do 43 i=1,ncase
c      write(6,1) ix,iy,iw,zmean(i)
c    1 format(2i2)
      if(optmm.eq.0) then
cc      write(6,2) i,zmean(i),dds(i),ds(i),sigma(i),ratio(i)
cc      sabina
      write(6,55) i,(ix(j,i),j=1,nrv),zmean(i),dds(i),ds(i),sigma(i),
     1ratio(i)
       else
cc      write(6,5) i,zmean(i),sigma(i),ratio(i),(ix(j,i),j=1,nrv)
      write(6,62) i,(ix(j,i),j=1,nrv),zmean(i),sigma(i),
     1ratio(i)
      endif
   62 format(1x,i5,6x,<nrv>i2,3e12.3)
   55 format(1x,i5,6x,<nrv>i2,5e12.3) 
cc    2 format(i5,4h    ,5e12.3)
cc    5 format(i5,1h ,3e11.3,4h    ,11i3)
      if(zmin.gt.sigma(i)) then
      zmin = sigma(i)
      ii1=i
        if ( zmean(i).gt.bdl.and.zmean(i).lt.bdh) then
        ii3=i
        zmin1=zmin
        endif
      endif
      if(zmax.lt.ratio(i)) then
      ii2=i
      zmax=ratio(i)
        if ( zmean(i).gt.bdl.and.zmean(i).lt.bdh) then
        ii4=i
        zmax1=zmax
        endif
      endif
   43 continue
      write(6,*) ' '
      write(6,*) ' Solution from above cases (where means now might not 
     1be in specified z bounds)'
      write(6,*) ' *** Minimum sigma at        case #',ii1,' ***'
      write(6,*) ' *** Maximum |mean|/sigma at case #',ii2,' ***'
      write(6,*) ' '
      if(ii3.eq.0.and.ii4.eq.0) then
      write(6,*) ' From above, NO solution exists since means ARE NOT IN
     1 specified z bounds;'
      write(6,*) ' please use "no zTarget" option.'
      else
      write(6,*) ' Solution from above cases where means ARE IN specifie
     1d bounds'
        if(ii3.ne.0)
     1write(6,*) ' *** Minimum sigma at        case #',ii3,' ***'
        if(ii4.ne.0)
     1write(6,*) ' *** Maximum |mean|/sigma at case #',ii4,' ***'
      endif
      write(6,*) ' ****************************************************'
      stop
      end
