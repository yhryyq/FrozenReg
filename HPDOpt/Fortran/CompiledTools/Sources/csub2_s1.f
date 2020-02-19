      subroutine sub1_1(iv,nv,mean,sigma,zmin,zmax,spread,value,value2
     1                  ,xsigma,vsigma)
      dimension mean(1),sigma(1),zmin(1),zmax(1),spread(1),value(1)
     1,value2(1),xsigma(1),vsigma(1)
      real mean, valuelow, valuehigh
c     zmin range
      real zmin1, zmin2
c     zmax range
      real zmax1, zmax2
      xlow=1.e+10
      xhigh=-xlow
      sigl=xlow
      sigh=xhigh
      ratl=xlow
      rath=xhigh
      spdl=xlow
      spdh=xhigh
      spdrl=xlow
      spdrh=xhigh
      zmin1 = xlow
      zmin2 = xhigh
      zmax1 = xlow
      zmax2 = xhigh
      do 50 i=1,3**nv
      read(3,*) mean(i),xsigma(i),zmin(i),zmax(i)
      spread(i)=zmax(i)-zmin(i)
      value2(i)=(mean(i)/spread(i))**2
      vsigma(i)=0.0
      if(iv.eq.0) read(4,*) vsigma(i)
      sigma(i)=sqrt(xsigma(i)**2+vsigma(i)**2)
      value(i)=abs(mean(i))/sigma(i)
c      value2(i)=(mean(i)/spread(i))**2
      write(6,2) mean(i),xsigma(i),vsigma(i),sigma(i),spread(i),value(i)
     1,value2(i)
    2 format(5e12.4,2e13.4)
      if(xlow.gt.mean(i)) xlow=mean(i)
      if(xhigh.lt.mean(i)) xhigh=mean(i)
      if(sigl.gt.sigma(i)) sigl=sigma(i)
      if(sigh.lt.sigma(i)) sigh=sigma(i)
      if(ratl.gt.value(i)) ratl=value(i)
      if(rath.lt.value(i)) rath=value(i)
      if(spdrl.gt.value2(i)) spdrl=value2(i)
      if(spdrh.lt.value2(i)) spdrh=value2(i)
      if(spdl.gt.spread(i)) spdl=spread(i)
      if(spdh.lt.spread(i)) spdh=spread(i)
c     test for zmin range  
      if(zmin1.gt.zmin(i)) zmin1 = zmin(i) 
      if(zmin2.lt.zmin(i)) zmin2 = zmin(i)
c     test for zmax range
      if(zmax1.gt.zmax(i)) zmax1 = zmax(i) 
      if(zmax2.lt.zmax(i)) zmax2 = zmax(i)
   50 continue
      close(3)
      open(unit=8,file='lv3.ans')
      rewind(8)
      write(8,*) ' 3 levels analysis :'
      write(8,*) '*****************************************************'
      write(8,*) ' '
      write(8,*) ' mean of z lies in (',xlow,',',xhigh,')'
      write(8,*) ' '
c      write(8,*) ' sigma of z lies in (',sigl,',',sigh,')'
       write(8,*) ' zmin lies in (',zmin1,',',zmin2,')'
      write(8,*) ' '
c      write(8,*) ' spread of z lies in (',spdl,',',spdh,')'
      write(8,*) ' zmax lies in (',zmax1,',',zmax2,')'
      write(8,*) ' '
c       write(8,*) ' Value of |mean|/sigma lies in (',ratl,',',rath,')'
c      write(8,*) ' '
c      write(8,*) ' Value of |mean|/spread lies in (',spdrl,',',spdrh,')'
c      write(8,*) ' '
      write(8,*) '*****************************************************'
      close(8)
      return
      end
      subroutine sub1_2(iv,nv,mean,sigma,value,xsigma,vsigma)
      dimension mean(1),sigma(1),value(1),xsigma(1),vsigma(1)
      real mean, valuelow, valuehigh
c     range for z-3sigma
      real zmin1, zmin2
c     range for z+3sigma
      real zmax1, zmax2
      xlow=1.e+10
      xhigh=-xlow
      sigl=xlow
      sigh=xhigh
      ratl=xlow
      rath=xhigh
      zmin1 = xlow
      zmin2 = xhigh
      zmax1 = xlow
      zmax2 = xhigh
      do 50 i=1,3**nv
      read(3,*) mean(i),xsigma(i)
      vsigma(i)=0.0
      if(iv.eq.0) read(4,*) vsigma(i)
      sigma(i)=sqrt(xsigma(i)**2+vsigma(i)**2)
      value(i)=abs(mean(i))/sigma(i)
      valuelow  = mean(i) - 3.0 * sigma(i)
      valuehigh = mean(i) + 3.0 * sigma(i)
c      value2(i)=(mean(i)/spread(i))**2
      write(6,2) mean(i),xsigma(i),vsigma(i),sigma(i),value(i)
    2 format(4e12.4,e13.4)
      if(xlow.gt.mean(i)) xlow=mean(i)
      if(xhigh.lt.mean(i)) xhigh=mean(i)
      if(sigl.gt.sigma(i)) sigl=sigma(i)
      if(sigh.lt.sigma(i)) sigh=sigma(i)
      if(ratl.gt.value(i)) ratl=value(i)
      if(rath.lt.value(i)) rath=value(i)
c     test for zmin range  
      if(zmin1.gt.valuelow) zmin1 = valuelow 
      if(zmin2.lt.valuelow) zmin2 = valuelow
c     test for zmax range
      if(zmax1.gt.valuehigh) zmax1 = valuehigh 
      if(zmax2.lt.valuehigh) zmax2 = valuehigh
   50 continue
      close(3)
      open(unit=8,file='lv3.ans')
      rewind(8)
      write(8,*) ' 3 levels analysis :'
      write(8,*) '*****************************************************'
      write(8,*) ' '
      write(8,*) ' Mean of z lies in (',xlow,',',xhigh,')'
      write(8,*) ' '
c      write(8,*) ' sigma of z lies in (',sigl,',',sigh,')'
      write(8,*) ' Mean - 3 sigma lies in (',zmin1,',',zmin2,')'
      write(8,*) ' '
c      write(8,*) ' Value of |mean|/sigma lies in (',ratl,',',rath,')'
      write(8,*) ' Mean + 3 sigma lies in (',zmax1,',',zmax2,')'
      write(8,*) ' '
      write(8,*) '*****************************************************'
      close(8)
      return
      end
