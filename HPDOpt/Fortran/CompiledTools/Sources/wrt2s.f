      subroutine wrt3(nt,nrv,is,zmean,sigma,ratio,ix,ncase,id,ip)
      dimension is(1),zmean(1),sigma(1),ratio(1)
      dimension ix(10,1)
   62 format(1x,i3,6x,<nrv>i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
      do 52 i=1,nt
      ii=i
      if(id.eq.-1) ii = ncase+1-i
      ic=is(ii)
      zp3=zmean(ic)+3.*sigma(ic)
      zm3=zmean(ic)-3.*sigma(ic)
      write(ip,62) i,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
   52 continue
      return
      end

      subroutine wrt4(nt,nrv,is,zmean,dds,ds,sigma,ratio,ix,ncase,id,ip)
      dimension is(1),zmean(1),sigma(1),ratio(1),dds(1),ds(1)
      dimension ix(10,1)
    2 format(1x,i3,6x,<nrv>i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
      do 52 i=1,nt
      ii=i
      if(id.eq.-1) ii = ncase+1-i
      ic=is(ii)
      zp3=zmean(ic)+3.*sigma(ic)
      zm3=zmean(ic)-3.*sigma(ic)
      write(ip,2) i,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
   52 continue
      return
      end
