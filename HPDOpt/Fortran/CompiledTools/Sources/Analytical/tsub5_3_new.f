c23456789012345678902234567890323456789042345678905234567890623456789072
c ifort tsub5_3_new.f -o tsub5_3.exe
c executed with  run number
c For 3 RV, pick solutions within specified zTarget range and locating
c min. of sigma & spread and max. of |mean|/sigma & |mean|/spread
      integer   irun
      open(unit=7,file='option_a.dat',status='old')
      rewind(7)
      read(7,*) n1,n2,n3,n4,iptmm
      close(7)
      open(unit=3,file='lv5.ans',status='old')
      open(unit=4,file='target.dat',status='old')
      open(unit=5,file='R000.run',status='old')
      open(unit=9,file='case.dat')
      open(unit=8,file='in_target.ans')
      rewind(8)
      rewind(9)
      rewind(3)
      rewind(4)
      rewind(5)
      read(4,*) iptmd,target,offset
      close(4)
      read(5,*) irun
      close(5)
      if ( iptmd-2 ) 71,72,73
   73 continue
      target1=target-offset
      target2=target+offset
      go to 74
   72 continue
      target1=target
      go to 74
   71 continue
      target2=target
   74 continue
      write(8,*) ' Cases meeting zTarget constraint :'
      write(8,*) ' ****************************************************'
      write(6,*) ' ****************************************************'
      if ( iptmm .eq. 1 ) then
      call sub1_1(iptmd,target1,target2,irun)
      else
      call sub1_2(iptmd,target1,target2,irun)
      endif
c sabina  write(8,*) ' ****************************************************'
c sabina  write(6,*) ' ****************************************************'
      stop
      end
      subroutine sub1_2(iptmd,target1,target2,irun)
      dimension i1(3),i2(3),i6(3)
      equivalence (ixs,i6(1)),(iys,i6(2)),(iws,i6(3))
      character*11 chr(2)
      integer caseno
      chr(1)='mean-3sigma'
      chr(2)='mean+3sigma'
      caseno = 0
      if ( iptmd -3 ) 21,22,23
   23 continue
      write(8,*) ' case#   level     mean       sigma   |mean|/sigma'
      go to 15
   22 continue
      write(8,*) ' case#   level     mean       sigma   |mean|/sigma      
     1        z_range'
      go to 15
   21 continue
      write(8,*) ' case#   level     mean        sigma  |mean|/sigma ',
     1chr(iptmd)
   15 continue
      i=0
      ii=0
      caseno = 0
      zmin=10.e+10
      zmax=-zmin
      do 41 iw=1,5
      do 42 iy=1,5
      do 43 ix=1,5
      i=i+1
      read(3,*) ixs,iys,iws,zmean,sigma,ratio
      zp3=zmean+3.*sigma
      zm3=zmean-3.*sigma
c      write(8,1) ix,iy,iw,zmean(i)
    1 format(2i2)
      if ( iptmd - 2 ) 61,62,63
   63 continue
      if (iptmd.eq.4) then
      if(zmean.lt.target1.or.zmean.gt.target2) go to 43
      else
      if(zm3.lt.target1.or.zp3.gt.target2) go to 43
      endif
      go to 65
   62 continue
      zmean3=zp3
      if(zmean3.gt.target1) go to 43
      go to 65
   61 continue
      zmean3=zm3
      if(zmean3.lt.target2) go to 43
   65 continue
      ii=ii+1
      caseno = caseno + 1
      if ( iptmd-3 ) 51,52,53
   53 continue
c      caseno = caseno + 1
      write(8,2) caseno,ixs,iys,iws,zmean,sigma,ratio
      go to 35
   52 continue
c      caseno = caseno + 1
      write(8,3) caseno,ixs,iys,iws,zmean,sigma,ratio,
     1zm3,zp3
      go to 35
   51 continue
c      caseno = caseno + 1
      write(8,2) caseno,ixs,iys,iws,zmean,sigma,ratio,
     1zmean3
   35 continue
      write(9,*) ixs,iys,iws
    2 format(i5,4h    ,3i2,6e12.3)
    3 format(i5,4h    ,3i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   93 format(i5,4h    ,3i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
      if(zmin.gt.sigma) then
      zmin = sigma
      ii1 = caseno
cc      ii1=ii
      do 107 jj = 1,3
      i1(jj)=i6(jj)
  107 continue
      endif
      if(zmax.lt.ratio) then
      ii2 = caseno
cc      ii2=ii
      do 106 jj = 1,3
      i2(jj)=i6(jj)
  106 continue
      zmax=ratio
      endif
   43 continue
   42 continue
   41 continue
      if(caseno.eq.0) then
      write(9,*) caseno
      write(6,*) ' '
      write(6,*) ' *** No solutions ***'
      write(6,*) ' '
      else
      write(8,*) ' '
      write(8,*) ' *** Minimum sigma (= ',zmin,') at case#',ii1,' ***'
      write(8,*) ' *** Maximum |mean|/sigma (= ',zmax,') at case#',ii2,
     1' ***'
      write(6,*) ' '
      write(6,*) ' *** ',caseno,
     1 ' out of 125 cases meet zTarget constraint ***' 
      write(6,*) ' '
      write(6,771) ' *** Minimum sigma (= ', zmin,
     1 ') at the case with respective levels of ', (i1(jj),jj=1,3),
     2 ' ***'
  771 format(a22, e12.3, a40, 3i2, a5)
c sabina      write(6,77) (i1(jj),jj=1,3)
      write(6,*) ' '
      write(6,772) ' *** Maximum |mean|/sigma (= ',zmax,
     1 ') at the case with respective levels of ',(i2(jj),jj=1,3),
     2 ' *** '
  772 format(a29, e12.3, a40, 3i2, a5)
c sabina      write(6,77) (i2(jj),jj=1,3)
      write(6,*) ' '
      if(irun.lt.10) then
      write(6,6) '  *** All cases meeting zTarget constraint are stored 
     1in file named "in_target.ans.run',irun,'" ***'
      else
      write(6,7) '  *** All cases meeting zTarget constraint are stored 
     1in file named "in_target.ans.run',irun,'" ***'
      endif
  101 format(a45,i1,a5)
  102 format(a45,i2,a5)  
    6 format(a86,i1,a5) 
    7 format(a86,i2,a5)
c sabina      write(6,*) ' '
   77 format(50h                         with respective levels of,6i2)
      endif
      close(9)
      close(3)
      close(8)
      return
      end
      subroutine sub1_1(iptmd,target1,target2,irun)
      dimension i1(3),i2(3),i3(3),i4(3),i6(3)
      equivalence (ixs,i6(1)),(iys,i6(2)),(iws,i6(3))
      character*11 chr(2)
      integer caseno
      chr(1)='zmin       '
      chr(2)='zmax       '
c      caseno = 0
      if ( iptmd - 3 ) 11,12,13
   13 continue
      write(8,*) ' case#   level     mean       sigma      spread   |mea
     1n|/sigma  |mean|/spread'
      go to 15
   12 continue
      write(8,*) ' case#   level     mean       sigma      spread   |mea
     1n|/sigma |mean|/spread           z_range'
      go to 15
   11 continue
      write(8,5) chr(iptmd)
    5 format( 78h  case#   level     mean       sigma      spread   |mea
     1n|/sigma |mean|/spread ,a7)
   15 continue
      i=0
      ii=0
      caseno = 0
      zmin=10.e+10
      zmax=-zmin
      zmin1=10.e+10
      zmax1=-zmin
      do 41 iw=1,5
      do 42 iy=1,5
      do 43 ix=1,5
      i=i+1
      read(3,*) ixs,iys,iws,zmean,sigma,zm3,zp3,ratio,ratio2
      spread=zp3-zm3
c      write(8,1) ix,iy,iw,zmean(i)
    1 format(2i2)
      if ( iptmd - 2 ) 61,62,63
   63 continue
      if (iptmd.eq.4) then
      if(zmean.lt.target1.or.zmean.gt.target2) go to 43
      else
      if(zm3.lt.target1.or.zp3.gt.target2) go to 43
      endif
      go to 65
   62 continue
      zmean3=zp3
      if(zmean3.gt.target1) go to 43
      go to 65
   61 continue
      zmean3=zm3
      if(zmean3.lt.target2) go to 43
   65 continue
      ii=ii+1
      caseno = caseno + 1
      if ( iptmd-3 ) 31,32,33
   33 continue
c      caseno = caseno + 1
      write(8,2) caseno,ixs,iys,iws,zmean,sigma,spread,ratio,ratio2
      go to 35
   32 continue
c      caseno = caseno + 1
      write(8,93) caseno,ixs,iys,iws,zmean,sigma,spread,ratio,ratio2,
     1zm3,zp3
      go to 35
   31 continue
c      caseno = caseno + 1
      write(8,2) caseno,ixs,iys,iws,zmean,sigma,spread,ratio,ratio2,
     1zmean3
   35 continue
      write(9,*) ixs,iys,iws
    2 format(i5,4h    ,3i2,6e12.3)
    3 format(i5,4h    ,3i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   93 format(i5,4h    ,3i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
      if(zmin.gt.sigma) then
      zmin = sigma
      ii1 = caseno
cc      ii1=ii
      do 107 jj = 1,3
      i1(jj)=i6(jj)
  107 continue
      endif
      if(zmax.lt.ratio) then
      ii2 = caseno
cc      ii2=ii
      do 106 jj = 1,3
      i2(jj)=i6(jj)
  106 continue
      zmax=ratio
      endif
      if(zmin1.gt.spread) then
      zmin1 = spread
cc      ii3=ii
      ii3 = caseno
      do 105 ii = 1,3
      i3(ii)=i6(ii)
  105 continue
      endif
      if(zmax1.lt.ratio2) then
      ii4 = caseno
cc      ii4=ii
      do 104 ii = 1,3
      i4(ii)=i6(ii)
  104 continue
      zmax1=ratio2
      endif
   43 continue
   42 continue
   41 continue
      if(caseno.eq.0) then
      write(9,*) caseno
      write(6,*) ' '
      write(6,*) ' *** No solutions ***'
      write(6,*) ' '
      else
      write(8,*) ' '
      write(8,*) ' *** Minimum sigma (= ',zmin,') at case#',ii1,' ***'
      write(8,*) ' *** Minimum spread (= ',zmin1,') at case#',ii3,
     1' ***'
      write(8,*) ' *** Maximum |mean|/sigma (= ',zmax,') at case#',
     1ii2,' ***'
      write(8,*) ' *** Maximum |mean|/spread (= ',zmax1,') at case#',
     1ii4,' ***'
      write(6,*) ' '
      write(6,*) ' *** ',caseno,
     1 ' out of 125 cases meet zTarget constraint ***' 
      write(6,*) ' '
      write(6,771) ' *** Minimum sigma (= ', zmin,
     1 ') at the case with respective levels of ', (i1(jj),jj=1,3),
     2 ' ***'
  771 format(a22, e12.3, a40, 3i2, a5)
c sabina write(6,77) (i1(jj),jj=1,3)
      write(6,*) ' '
      write(6,773)' *** Minimum spread (= ',zmin1,
     1 ') at the case with respective levels of ', (i3(jj),jj=1,3),
     2 ' ***'
  773 format(a23, e12.3, a40, 3i2, a5)
c sabina  write(6,77) (i3(jj),jj=1,3)
      write(6,*) ' '
      write(6,772) ' *** Maximum |mean|/sigma (= ',zmax,
     1 ') at the case with respective levels of ', (i2(jj),jj=1,3),
     2 ' *** '
  772 format(a29, e12.3, a40, 3i2, a5)
c sabina      write(6,77) (i2(jj),jj=1,3)
      write(6,*) ' '
      write(6,774) ' *** Maximum |mean|/spread (= ',zmax1,
     1 ') at the case with respective levels of ', (i4(jj),jj=1,3),
     2 ' *** '
  774 format(a30, e12.3, a40, 3i2, a5)
c sabina      write(6,77) (i4(jj),jj=1,3)
      write(6,*) ' '
      if(irun.lt.10) then
      write(6,6) '  *** All cases meeting zTarget constraint are stored 
     1in file named "in_target.ans.run',irun,'" ***'
      else
      write(6,7) '  *** All cases meeting zTarget constraint are stored 
     1in file named "in_target.ans.run',irun,'" ***'
      endif
  101 format(a45,i1,a5)
  102 format(a45,i2,a5)  
    6 format(a86,i1,a5) 
    7 format(a86,i2,a5)
c sabina      write(6,*) ' '
   77 format(50h                         with respective levels of,6i2)
      endif
      close(9)
      close(3)
      close(8)
      return
      end
