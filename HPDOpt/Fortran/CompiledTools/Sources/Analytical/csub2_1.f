c23456789012345678902234567890323456789042345678905234567890623456789072
c  ifort csub2_1.f zfnc1.o chk1.o -o csub2_1.exe
c For 2 RV, computing 3 level analysis and then 5 level solution &
c range of mean
      character*10 iptmm
      dimension xyz(5,8),sigma5(5),spread5(5),nixx(8)
     1,value(9),dx(1),pnt(1),mean(9),sigma(9),spread(9),value2(9)
     2,zab(1),zbc(1),zca(1),zlow(1),zmid(1),zhigh(1),nixv(8)
      real mean
c     zmin range
      real zmin1, zmin2
c     zmax range
      real zmax1, zmax2
      call getarg(1,iptmm)
      open(unit=2,file='xlv3.dat',status='old')
      open(unit=3,file='dopt.ans',status='old')
      open(unit=9,file='zrange.ans')
      rewind(2)
      rewind(3)
      rewind(9)
      nv=1
    6 continue
      read(2,*,end=5) xyz(2,nv),dummy,xyz(1,nv)
      nv=nv+1
      go to 6
    5 continue
      close(2)
      nv=nv-1
c      write(6,*) ' nv = ',nv
       write(6,*) ' 3 levels analysis :'
       if ( iptmm.eq.'2' ) then
       write(6,*) '    mean       sigma   |mean|/sigma'
       else
       write(6,*) '    mean       sigma      spread   |mean|/sigma
     1 |mean|/spread'
       endif
      xlow=1.e+10
      xhigh=-xlow
      sigl=xlow
      sigh=xhigh
      ratl=xlow
      rath=xhigh
      spdrl=xlow
      spdrh=xhigh
      spdl=xlow
      spdh=xhigh
      zmin1 = xlow
      zmin2 = xhigh
      zmax1 = xlow
      zmax2 = xhigh
c      do 50 i=1,3**nv
      do 50 i=1,3
      read(3,*) mean(i),sigma(i),spread(i)
      value(i)=abs(mean(i))/sigma(i)
      valuelow = mean(i) - 3.0 * sigma(i)
      valuehigh = mean(i) + 3.0 * sigma(i)
      if(iptmm.eq.'1') then
      value2(i)=abs(mean(i))/spread(i)
      write(6,2) mean(i),sigma(i),spread(i),value(i),value2(i)
      else
      write(6,2) mean(i),sigma(i),value(i)
      endif
    2 format(5e12.4)
      if(xlow.gt.mean(i)) xlow=mean(i)
      if(xhigh.lt.mean(i)) xhigh=mean(i)
      if(sigl.gt.sigma(i)) sigl=sigma(i)
      if(sigh.lt.sigma(i)) sigh=sigma(i)
      if(ratl.gt.value(i)) ratl=value(i)
      if(rath.lt.value(i)) rath=value(i)
      if(iptmm.eq.'2') go to 50
      if(spdrl.gt.value2(i)) spdrl=value2(i)
      if(spdrh.lt.value2(i)) spdrh=value2(i)
      if(spdl.gt.spread(i)) spdl=spread(i)
      if(spdh.lt.spread(i)) spdh=spread(i)
      if(iptmm.eq. '1') then
c     spread case
c     test for zmin range  
      if(zmin1.gt.zmin(i)) zmin1 = zmin(i) 
      if(zmin2.lt.zmin(i)) zmin2 = zmin(i)
c     test for zmax range
      if(zmax1.gt.zmax(i)) zmax1 = zmax(i) 
      if(zmax2.lt.zmax(i)) zmax2 = zmax(i)
       else
c      sigma case
c     test for zmin range  
      if(zmin1.gt.valuelow) zmin1 = valuelow 
      if(zmin2.lt.valuelow) zmin2 = valuelow
c     test for zmax range
      if(zmax1.gt.valuehigh) zmax1 = valuehigh 
      if(zmax2.lt.valuehigh) zmax2 = valuehigh
        endif
   50 continue
      close(3)
      open(unit=8,file='lv3.ans')
      rewind(8)
      write(8,*) ' 3 levels analysis :'
      write(8,*) '*****************************************************'
      write(8,*) ' '
      write(8,*) ' Mean of z lies in (',xlow,',',xhigh,')'
      write(8,*) ' '
      if(iptmm.eq. '1') then
      write(8,*) ' zmin lies in (',zmin1,',',zmin2,')'
      write(8,*) ' '
      write(8,*) ' zmax lies in (',zmax1,',',zmax2,')'
      else
      write(8,*) ' Mean - 3 sigma lies in (',zmin1,',',zmin2,')'
      write(8,*) ' '
      write(8,*) ' Mean + 3 sigma lies in (',zmax1,',',zmax2,')'
      endif
      write(8,*) ' '
      write(8,*) '*****************************************************'
      close(8)
      do 40 i=1,nv
      dx(i)=0.5*(xyz(2,i)-xyz(1,i))
c      write(6,*) xyz(2,i),xyz(1,i),dx(i)
	zab(i)=-dx(i)
	zbc(i)=-dx(i)
	zca(i)=2.0*dx(i)
        zlow(i)=xyz(1,i)
        zhigh(i)=xyz(2,i)
        zmid(i)=zlow(i)+dx(i)
        dx(i)=0.5*dx(i)
   40 continue
c      open(unit=9,file='sigma.dat')
c      open(unit=8,file='msigma.dat')
c      rewind(9)
c      rewind(8)
       write(6,*) ' '
c       write(6,*) ' 5 levels analysis & solution :'
       write(6,*) ' 5 levels analysis & solutions -
     1 these have NOT addressed meeting Target :'
       if ( iptmm.eq.'1') then
       write(6,*) '        mean       sigma      spread   |mean|/sigma |m
     1ean|/spread'
       else
       write(6,*) '        mean       sigma   |mean|/sigma'
       endif
       zmin1=1.e+10
c      zmax5=-zmin1
c      zmin3=zmin1
c      zmax4=-zmin1
      negx=0
      negv=0
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z2=zfnc1(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
      sigma5(ix)=z2
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      endif
      if(iptmm.eq.'2') go to 33
      z1=zfnc1(zab,zbc,zca,zhigh,zmid,zlow,spread,pnt)
      spread5(ix)=z1
      if(z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      endif
   33 continue
c      write(6,*) ' negx =',negx,' negv =',negv
      call chk(negx,nixx,sigma5)
      if(iptmm.eq.'1')
     1 call chk(negv,nixv,spread5)
      xmin=zmin1
      xmax=-xmin
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc1(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      z2=sigma5(ix)
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
       if(iptmm.eq.'1') then
      z3=spread5(ix)
      z5=abs(z1)/z3
      write(6,1) ix,z1,z2,z3,z4,z5
      else
      write(6,1) ix,z1,z2,z4
      endif
    1 format(i2,5e12.4)
   43 continue
c      write(6,*) ' '
c      write(6,*) ' *** Next, you have the option to input a zTarget rang
c     1e.   ***'
c      write(6,*) '     The range of the value of z in your Design Region
c     1'
c      write(6,*) '           is between',xmin,' and ',xmax,';'
c      write(6,*) '        the zTarget range SHOULD BE INSIDE this interv
c    1al.'
c     close(8)
      write(9,*) xmin,xmax
      close(9)
      stop
      end



