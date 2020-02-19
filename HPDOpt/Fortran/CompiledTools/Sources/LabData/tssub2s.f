c2345678901234567890223456789032456789042345678905234567890623456789072
c
c ifort tssub2s.f -o tssub2s.exe
c
c Fortran program for generating zsigma2.dat whether or not
c  it meets target.  Used for display after distributions are
c  specified.
c  when Lab1, there is no zsigma2.dat.  That is it is empty
c  when Lab2, it has what is in the second column of topt.ans
c        so why bother?
c
      dimension ix(20),ixs(20,5000),zmean(5000),zs(5000)
      open(unit=7,file='option_l.dat',status='old')
      rewind(7)
      read(7,*) n1,n2,n3,isigv,itype
      close(7)
      open(unit=3,file='R000z1.file',status='old')
      rewind(3)
      read(3,*) nrv
      close(3)
      open(unit=2,file='ij.dat',status='old')
      open(unit=3,file='topt.ans',status='old')
      open(unit=4,file='target.dat',status='old')
      open(unit=8,file='target2.ans')
      open(unit=9,file='zsigma2.dat')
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
c      write(6,*) ' Cases that meet the zTarget Range :'
cc     write(6,*) ' ***************************************************'
c      write(6,*) ' case#       z     level'
      call wrtlab1(nrv,0,6)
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
   93 continue
    1 format(g,16i2)
cc      if(zmeanz.lt.target1.or.zmeanz.gt.target2) go to 42
      ii=ii+1
cc      write(6,2) ii,zmeanz,(ix(j),j=1,nrv)
cc      write(6,22) ii, (ix(j),j=1,nrv), zmeanz
cc   22 format(1x,i5,6x,<nrv>i2,5x,e12.3)
cc    2 format(i5,4h    ,e10.3,16i2)
      do 61 j=1,nrv
      ixs(j,ii)=ix(j)
   61 continue
      zmean(ii)=zmeanz
      if(isigv.eq.0) then
      zs(ii)=zsigma
      endif
   42 continue
      close(2)
      close(3)
cc      write(6,*) ' ***************************************************'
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


