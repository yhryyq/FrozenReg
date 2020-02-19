c2345678901234567890223456789032456789042345678905234567890623456789072
c
c ifort tsub2s.f -o tsub2s.exe
c
c Fortran program for searching solutions within specified zTarget range
c
      dimension ix(20),ixs(20,5000),zmean(5000),zs(5000)
      CHARACTER F1*(*), F2*21, F3*(*) 
      character*21 i2s
c     Items F1, F2, F3 hold the three parts of a format specification. 
c     F1 and F3 are constants, F2 is a variable. 
      PARAMETER (F1 = 'i5,4h    ,')
      PARAMETER (F3 = '4h    ,e10.3') 
      i2s='i2,i2,i2,i2,i2,i2,i2,'
      open(unit=7,file='option_l.dat',status='old')
      rewind(7)
      read(7,*) n1,n2,n3,isigv,itype
      close(7)
      open(unit=3,file='R000z1.file',status='old')
      rewind(3)
      read(3,*) nrv
      close(3)
      F2 = i2s(1:3*nrv) 
      open(unit=2,file='ij.dat',status='old')
      open(unit=3,file='topt.ans',status='old')
      open(unit=4,file='target.dat',status='old')
      open(unit=8,file='target.ans')
      open(unit=9,file='zsigma.dat')
      rewind(2)
      rewind(3)
      read(3,*) ncase
      rewind(4)
      rewind(8)
      rewind(9)
      read(4,*) target,offset
      close(4)
      target1=target-offset
      target2=target+offset
      ii=0
c      write(6,*) 'Cases within zTarget Range :'
cc     write(6,*) ' ***************************************************'
c     write(6,*) ' case#       z     level'
      write(6,*) ' ***************************************************'
      do 42 i=1,ncase
      read(2,*) (ix(j),j=1,nrv)
      go to (92,91),isigv+1
   91 continue 
      read(3,*) zmeanz
      zsigma=0.0
      ratioz=0.0
      go to 93
   92 continue
      read(3,*) zmeanz,zsigma
c      ratioz=abs(zmeanz)/zsigma
   93 continue
c      write(6,1) (ix(j),j=1,nrv),zmean(i)
    1 format(g,16i2)
      if(zmeanz.lt.target1.or.zmeanz.gt.target2) go to 42
      ii=ii+1
      write(6,22) ii, (ix(j),j=1,nrv), zmeanz
   22 format(1x,i5,6x,<nrv>i2,5x,e12.3)
      do 61 j=1,nrv
      ixs(j,ii)=ix(j)
   61 continue
      zmean(ii)=zmeanz
      if(isigv.eq.0) then
      zs(ii)=zsigma
c     ratio(ii)=ratioz
      endif
c      write(8,1) ix,iy,iz,iu,zmean(i)
   42 continue
      close(2)
      close(3)
      write(6,*) ' ***************************************************'
      write(8,*) ii
      if(ii.eq.0) go to 77
      do 88 i=1,ii
      write(8,1) zmean(i),(ixs(j,i),j=1,nrv)
      if ( isigv .eq. 0 ) write(9,*) zs(i)
   88 continue
   77 continue
      close(8)
      close(9)
      stop
      end
            

