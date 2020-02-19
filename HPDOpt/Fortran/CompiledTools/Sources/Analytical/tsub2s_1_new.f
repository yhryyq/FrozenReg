c2345678901234567890223456789032456789042345678905234567890623456789072
c
c ifort tsub2s_1_new.f -o tsub2s_1.exe
c
      dimension ix(20),ixs(20,15000),zmean(15000),zsx(15000),zsy(15000)
      open(unit=7,file='option_l.dat',status='old')
      rewind(7)
      read(7,*) n1,n2,iopt,isigv,itype
      close(7)
      open(unit=3,file='R000z1.file',status='old')
      rewind(3)
      read(3,*) nrv
      close(3)
      open(unit=2,file='ij.dat',status='old')
      open(unit=3,file='topt.ans',status='old')
      open(unit=4,file='target.dat',status='old')
      open(unit=8,file='target.ans')
      rewind(2)
      rewind(3)
      read(3,*) ncase
      rewind(4)
      rewind(8)
      if(isigv.eq.0) then
      open(unit=9,file='zsigma.dat')
      rewind(9)
      endif
      read(4,*) iptmd,target,offset
      close(4)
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
      ii=0
      write(6,*) 'Cases meeting zTarget Range :'
      write(6,*) ' ***************************************************'
      write(6,*) ' case#       z     level'
      do 42 i=1,ncase
      ysigma=0.0
      if(isigv.eq.0) read(9,*) ysigma
      read(2,*) (ix(j),j=1,nrv)
      go to (92,91),iopt
   91 continue 
      read(3,*) zmeanz
      zsigma=0.0
c      ratioz=0.0
      go to 93
   92 continue
      read(3,*) zmeanz,zsigma
c      ratioz=abs(zmeanz)/zsigma
   93 continue
c      write(6,1) (ix(j),j=1,nrv),zmean(i)
    1 format(g,16i2)
      sigma=sqrt(zsigma*zsigma+ysigma*ysigma)
      zp3=zmeanz+3.*sigma
      zm3=zmeanz-3.*sigma
      if ( iptmd - 2 ) 61,62,63
   63 continue
      if (iptmd.eq.4) then
      if(zmeanz.lt.target1.or.zmeanz.gt.target2) go to 42
      else
      if(zm3.lt.target1.or.zp3.gt.target2) go to 42
      endif
      go to 65
   62 continue
      zmean3=zp3
      if(zmean3.gt.target1) go to 42
      go to 65
   61 continue
      zmean3=zm3
      if(zmean3.lt.target2) go to 42
   65 continue
      ii=ii+1
      write(6,2) ii,zmeanz,(ix(j),j=1,nrv)
    2 format(i5,4h    ,e10.3,4h    ,16i2)
      do 75 j=1,nrv
      ixs(j,ii)=ix(j)
   75 continue
      if(ii.gt.15000) go to 45
      zmean(ii)=zmeanz      
      zsx(ii)=zsigma
      zsy(ii)=ysigma
c     ratio(ii)=ratioz
c      write(8,1) ix,iy,iz,iu,zmean(i)
   42 continue
   45 continue
      close(2)
      close(3)
      close(9)
      if(ii.gt.15000) ii=15000
      open(unit=9,file='case.dat')
      rewind(9)
      write(6,*) ' ***************************************************'
      write(8,*) ii
      if(ii.eq.0) then 
      write(9,*) ii
      go to 77
      endif
      open(unit=4,file='ddms.ans')
      rewind(4)
      do 88 i=1,ii
      write(8,1) zmean(i),(ixs(j,i),j=1,nrv)
      write(4,*) zmean(i),zsx(i),zsy(i)
      write(9,*) (ixs(j,i),j=1,nrv)
   88 continue
      close(4)
   77 continue
      close(9)
      close(8)
      stop
      end
            


