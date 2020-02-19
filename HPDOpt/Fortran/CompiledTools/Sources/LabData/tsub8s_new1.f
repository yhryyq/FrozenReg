c23456789012345678902234567890323456789042345678905234567890623456789072
c ifort tsub8s_new.f -o tsub8s.exe
      integer*2 ix
      dimension sigmas(15700),sigma(15700),ratio(15700),dds(15700)
     1,ix(6,15700),is(15700),ir(15700),ratios(15700),zmean(15700)
     2,ds(15700),iss(15700),irs(15700),sds(15700),dd1(15700)
     3,d1(15700),zmin1(15700),zmax1(15700),sdds(15700)
      open(unit=7,file='option_l.dat',status='old')
      rewind(7)
      read(7,*) n1,n2,n3,isigv,n4,iptmm
      close(7)
      open(unit=4,file='lv5.ans',status='old')
      open(unit=8,file='R000z1.file',status='old')
      rewind(8)
      read(8,*) nrv
      close(8)
      rewind(4)
      i15=10
      if(nrv.eq.1) i15=5
      n=0
      zminmin=10.e+10
      zmaxmin=zminmin
      zminmax=-zminmin
      zmaxmax=zminmax
      zm=zminmin
      zp=zminmax
   51 continue
      n=n+1
      if(isigv.ne.0 .and. iptmm.eq.1) then
      read(4,*,end=69) (ix(i,n),i=1,nrv),zmean(n),dd1(n),d1(n),sigmas(n)
     1,zmin1(n),zmax1(n),ratios(n),sdds(n)
      dds(n)=sdds(n)
      ds(n)=zmax1(n)-zmin1(n)
      sds(n)=ds(n)
      irs(n)=n
      iss(n)=n
      xzmin=zmin1(n)
      xzmax=zmax1(n)
      else
      read(4,*,end=69) (ix(i,n),i=1,nrv),zmean(n),dd1(n),d1(n),sigmas(n)
     1,ratios(n)
      xzmin=zmean(n)-3.*sigmas(n)
      xzmax=zmean(n)+3.*sigmas(n)
      endif
      sigma(n)=sigmas(n)
      ratio(n)=ratios(n)
      is(n)=n
      ir(n)=n
      if (zminmin.gt.xzmin) zminmin=xzmin
      if (zminmax.lt.xzmin) zminmax=xzmin
      if (zmaxmin.gt.xzmax) zmaxmin=xzmax
      if (zmaxmax.lt.xzmax) zmaxmax=xzmax
      if (zm.gt.zmean(n)) zm=zmean(n)
      if (zp.lt.zmean(n)) zp=zmean(n)
      go to 51
   69 continue
      ncase=n-1
c     sabina setting i15 to ncase to save all solutions
      i15 = ncase
      do 50 i=2,ncase
      call pick1(i,sigmas,is)
      call pick2(i,ratios,ir)
      if(isigv.ne.0 .and. iptmm.eq.1) then
      call pick1(i,sds,iss)
      call pick2(i,sdds,irs)
      endif
   50 continue
      close(4)
      close(9)
      zmin=10.e+10
      zmax=-zmin
      write(6,*) ' '
c      write(6,*) ' 5 levels analysis & solutions :'
       write(6,*) ' 5 levels analysis & solutions -
     1 these have NOT addressed meeting Target :'
      write(6,*) ' '
c      write(6,*) ' ****************************************************'
c      write(6,*) ' level      mean        xsigz       ysigz       sigmaz
c     1  |mean|/sigmaz'
      do 43 i=1,ncase
c      write(6,1) ix,iy,iw,zmean(i)
    1 format(2i2)
c      write(6,2) i,zmean(i),dds(i),ds(i),sigma(i),ratio(i)      
    2 format(2x,2i2,5e12.3,4h   (,e11.3,1h,,e11.3,2h ))
    3 format(3i2,5e12.3,4h   (,e11.3,1h,,e11.3,2h ))
    4 format(4i2,5e12.3,4h   (,e11.3,1h,,e11.3,2h ))
    5 format(5i2,5e12.3,4h   (,e11.3,1h,,e11.3,2h ))
    6 format(6i2,5e12.3,4h   (,e11.3,1h,,e11.3,2h ))
    8 format(2x,i2,5e12.3,4h   (,e12.3,1h,,e11.3,2h ))
   62 format(2x,2i2,7e12.3,4h   (,e11.3,1h,,e11.3,2h ))
   63 format(3i2,7e12.3,4h   (,e11.3,1h,,e11.3,2h ))
   64 format(4i2,7e12.3,4h   (,e11.3,1h,,e11.3,2h ))
   65 format(5i2,7e12.3,4h   (,e11.3,1h,,e11.3,2h ))
   66 format(6i2,7e12.3,4h   (,e11.3,1h,,e11.3,2h ))
   67 format(2x,i2,7e12.3,4h   (,e12.3,1h,,e11.3,2h ))
      if(zmin.gt.sigma(i)) then
      zmin = sigma(i)
      ii1=i
      endif
      if(zmax.lt.ratio(i)) then
      ii2=i
      zmax=ratio(i)
      endif
   43 continue
      write(6,*) i15,' ordered solutions for small sigma'
c      write(6,*) ' ****************************************************'
c      write(6,*) ' case#   levels'
c      do 55 i=1,15
c      ic=is(i)
c      write(6,3)  i,(ix(j,ic),j=1,nrv)
c    3 format(i5,4h    ,25i2)
c   55 continue
c      write(6,*) ' ****************************************************'
c      write(6,*) ' '
      write(6,*) ' ****************************************************'
      call wrt1(nrv,isigv,iptmm)
      do 52 i=1,i15
      ic=is(i)
      if(isigv.ne.0 .and. iptmm.eq.1) then
      zp3=zmax1(ic)
      zm3=zmin1(ic)
      else
      zp3=zmean(ic)+3.*sigmas(i)
      zm3=zmean(ic)-3.*sigmas(i)
      endif
      go to (112,12,13,14,15,16),nrv
  112 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,67) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,8) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i),
     1ratio(ic),zm3,zp3
      endif
      go to 52
   12 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,62) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,2) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i),
     1ratio(ic),zm3,zp3
      endif
      go to 52
   13 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,63) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,3) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i),
     1ratio(ic),zm3,zp3
      endif
      go to 52
   14 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,64) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,4) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i),
     1ratio(ic),zm3,zp3
      endif
      go to 52
   15 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,65) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,5) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i),
     1ratio(ic),zm3,zp3
      endif
      go to 52
   16 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,66) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,6) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigmas(i),
     1ratio(ic),zm3,zp3
      endif
   52 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,*) ' ****************************************************'
      write(6,*) ' '
      write(6,*) i15,' ordered solutions for small spread'
c      write(6,*) ' ****************************************************'
c      write(6,*) ' case#   levels'
c      do 55 i=1,15
c      ic=is(i)
c      write(6,3)  i,(ix(j,ic),j=1,nrv)
c    3 format(i5,4h    ,25i2)
c   55 continue
c      write(6,*) ' ****************************************************'
c      write(6,*) ' '
      write(6,*) ' ****************************************************'
      call wrt1(nrv,isigv,iptmm)
      do 58 i=1,i15
      ic=iss(i)
      if(iptmm.eq.1) then
      zp3=zmax1(ic)
      zm3=zmin1(ic)
      else
      zp3=zmean(ic)+3.*sigma(ic)
      zm3=zmean(ic)-3.*sigma(ic)
      endif
      go to (182,82,83,84,85,86),nrv
  182 continue
      write(6,67) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic),
     1sds(i),ratio(ic),dds(ic),zm3,zp3
      go to 58
   82 continue
      write(6,62) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic),
     1sds(i),ratio(ic),dds(ic),zm3,zp3
      go to 58
   83 continue
      write(6,63) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic),
     1sds(i),ratio(ic),dds(ic),zm3,zp3
      go to 58
   84 continue
      write(6,64) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic),
     1sds(i),ratio(ic),dds(ic),zm3,zp3
      go to 58
   85 continue
      write(6,65) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic),
     1sds(i),ratio(ic),dds(ic),zm3,zp3
      go to 58
   86 continue
      write(6,66) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic),
     1sds(i),ratio(ic),dds(ic),zm3,zp3
   58 continue
      endif
      write(6,*) ' ****************************************************'
      write(6,*) ' '
      write(6,*) i15,' ordered solutions for large |mean|/sigma'
c      write(6,*) ' ****************************************************'
c      write(6,*) ' case#   levels'
c      do 56 i=1,15
c      ic=ir(i)
c      write(6,3)  i,(ix(j,ic),j=1,nrv)
c   56 continue
c      write(6,*) ' ****************************************************'
c      write(6,*) ' '
      write(6,*) ' ****************************************************'
      call wrt1(nrv,isigv,iptmm)
      do 53 i=1,i15
      ic=ir(i)
      if(isigv.ne.0 .and. iptmm.eq.1) then
      zp3=zmax1(ic)
      zm3=zmin1(ic)
      else
      zp3=zmean(ic)+3.*sigma(ic)
      zm3=zmean(ic)-3.*sigma(ic) 
      endif     
      go to (122,22,23,24,25,26),nrv
  122 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,67) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,8) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ratios(i),zm3,zp3
      endif
      go to 53
   22 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,62) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,2) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ratios(i),zm3,zp3
      endif
      go to 53
   23 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,63) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,3) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ratios(i),zm3,zp3
      endif
      go to 53
   24 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,64) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,4) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ratios(i),zm3,zp3
      endif
      go to 53
   25 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,65) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,5) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ratios(i),zm3,zp3
      endif
      go to 53
   26 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,66) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratios(i),dds(ic),zm3,zp3
      else
      write(6,6) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ratios(i),zm3,zp3
      endif
   53 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,*) ' ****************************************************'
      write(6,*) ' '
      write(6,*) i15,' ordered solutions for large |mean|/spread'
c      write(6,*) ' ****************************************************'
c      write(6,*) ' case#   levels'
c      do 56 i=1,15
c      ic=irs(i)
c      write(6,3)  i,(ix(j,ic),j=1,nrv)
c   56 continue
c      write(6,*) ' ****************************************************'
c      write(6,*) ' '
      write(6,*) ' ****************************************************'
      call wrt1(nrv,isigv,iptmm)
      do 59 i=1,i15
      ic=irs(i)
      if(iptmm.eq.1) then
      zp3=zmax1(ic)
      zm3=zmin1(ic)
      else
      zp3=zmean(ic)+3.*sigma(ic)
      zm3=zmean(ic)-3.*sigma(ic)
      endif
      go to (132,32,33,34,35,36),nrv
  132 continue
      write(6,67) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratio(ic),sdds(i),zm3,zp3
      go to 59
   32 continue
      write(6,62) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratio(ic),sdds(i),zm3,zp3
      go to 59
   33 continue
      write(6,63) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratio(ic),sdds(i),zm3,zp3
      go to 59
   34 continue
      write(6,64) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratio(ic),sdds(i),zm3,zp3
      go to 59
   35 continue
      write(6,65) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratio(ic),sdds(i),zm3,zp3
      go to 59
   36 continue
      write(6,66) (ix(j,ic),j=1,nrv),zmean(ic),dd1(ic),d1(ic),sigma(ic)
     1,ds(ic),ratio(ic),sdds(i),zm3,zp3
   59 continue
      endif
      open(unit=9,file='ckbd.dat')
      rewind(9)
      write(9,*) zm,zp
      write(9,*) zminmin,zminmax
      write(9,*) zmaxmin,zmaxmax
      close(9)
      write(6,*) ' ****************************************************'
      write(6,*) ' '      
      write(6,*) '  For 5 level gridpoints in the Design region'
      write(6,*) '    Mean of z lies in (  ' ,zm,',',zp,'  )'
cc      if(isigv.ne.0 .and. iptmm.eq.1) then
c      write(6,*) '    zmin bound lies in (  ' ,zminmin,
      write(6,*) '    zmin lies in (  ' ,zminmin,
     1            ',',zminmax,'  )'
c      write(6,*) '    zmax bound lies in (  ' ,zmaxmin,
      write(6,*) '    zmax lies in (  ' ,zmaxmin,
     1            ',',zmaxmax,'  )'
cc      else
c      write(6,*) '    Mean - 3 sigmaz bound lies in (  ' ,zminmin,
cc      write(6,*) '    Mean - 3 sigma lies in (  ' ,zminmin,
cc     1            ',',zminmax,'  )'
c      write(6,*) '    Mean + 3 sigmaz bound lies in (  ' ,zmaxmin,
cc      write(6,*) '    Mean + 3 sigma lies in (  ' ,zmaxmin,
cc     1            ',',zmaxmax,'  )'
cc      endif
      write(6,*) ' '
c      write(6,*) ' *** Minimum sigma at        case #',ii1,' ***'
c     write(6,*) ' *** Maximum |mean|/sigma at case #',ii2,' ***'
      write(6,*) ' ****************************************************'
      write(6,*) ' '
      stop
      end
      subroutine pick1(i,sigma,is)
      dimension sigma(1),is(1)
      sigmai=sigma(i)
c      write(6,*) ' i= ',i,' sigma = ',sigmai
      do 10 j=1,i-1
      if(sigmai.ge.sigma(j)) go to 10
c      write(6,*) ' j = ',j,' sigma = ',sigma(j)
      do 11 k=j,i-1
      ii=i-(k-j)
      sigma(ii)=sigma(ii-1)
      is(ii)=is(ii-1)
   11 continue
      sigma(j)=sigmai
      is(j)=i
      go to 12
   10 continue
   12 continue
c      write(6,*) (sigma(j),j=1,i)
c      write(6,*) ' sigma ',(is(j),j=1,i)
      return
      end
      subroutine pick2(i,sigma,is)
      dimension sigma(1),is(1)
      sigmai=sigma(i)
c      write(6,*) ' i= ',i,' ratio = ',sigmai
      do 10 j=1,i-1
      if(sigmai.le.sigma(j)) go to 10
c      write(6,*) ' j = ',j,' ratio = ',sigma(j)
      do 11 k=j,i-1
      ii=i-(k-j)
      sigma(ii)=sigma(ii-1)
      is(ii)=is(ii-1)
   11 continue
      sigma(j)=sigmai
      is(j)=i
      go to 12
   10 continue
   12 continue
c      write(6,*) (sigma(j),j=1,i)
c      write(6,*) ' ratio ',(is(j),j=1,i)
      return
      end
      subroutine wrt1(nrv,isigv,iptmm)
      go to (172,72,73,74,75,76),nrv
  172 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1000) ' level  mean        xsigz       ysigz       sigmaz    
     1 spread |mean|/sigmaz  |mean|/spread          z_range'
1000  format(a108)
      else
      write(6,1001) ' level  mean        xsigz       ysigz       sigmaz
     1  |mean|/sigmaz           z_range'
1001  format(a84)
      endif
      go to 79
   72 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1002) ' level  mean        xsigz       ysigz       sigmaz    
     1 spread |mean|/sigmaz  |mean|/spread          z_range'
1002  format(a108)
      else
      write(6,1003) ' level  mean        xsigz       ysigz       sigmaz
     1  |mean|/sigmaz           z_range'
1003  format(a84)
      endif
      go to 79
   73 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1004) ' level  mean        xsigz       ysigz       sigmaz    
     1 spread |mean|/sigmaz  |mean|/spread          z_range'
1004  format(a108)
      else
      write(6,1005) ' level  mean        xsigz       ysigz       sigmaz
     1  |mean|/sigmaz           z_range'
1005  format(a84)
      endif
      go to 79
   74 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1006) ' level  mean        xsigz       ysigz       sigmaz    
     1 spread |mean|/sigmaz  |mean|/spread          z_range'
1006  format(a108)
      else
      write(6,1007) ' level  mean        xsigz       ysigz       sigmaz
     1  |mean|/sigmaz           z_range'
1007  format(a84)
      endif
      go to 79
   75 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1008) ' level  mean        xsigz       ysigz       sigmaz    
     1 spread |mean|/sigmaz  |mean|/spread          z_range'
1008  format(a108)
      else
      write(6,1009) ' level  mean        xsigz       ysigz       sigmaz
     1  |mean|/sigmaz           z_range'
1009  format(a84)
      endif
      go to 79
   76 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1010) ' level  mean        xsigz       ysigz       sigmaz    
     1 spread |mean|/sigmaz  |mean|/spread          z_range'
1010  format(a108)
      else
      write(6,1011) ' level  mean        xsigz       ysigz       sigmaz
     1  |mean|/sigmaz           z_range'
1011  format(a84)
      endif
   79 continue
      return
      end
