c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort tsub7s_5_new.f wrt1s.o wrt2s.o -o tsub7s_5.exe
c
c Sort out the top 10 min. of sigma & max. of |mean|/sigma from the 3
c or 5 level combos
      dimension zmean(400000),sigma(400000),ratio(400000)
     1,ds(400000),dds(400000),ix(10,400000),is(400000),ir(400000)
      open(unit=2,file='option_l.dat',status='old')
      open(unit=9,file='ij.dat',status='old')
      open(unit=4,file='topt.ans',status='old')
      open(unit=8,file='R000z1.file',status='old')
      open(unit=7,file='lv5.ans')
      rewind(7)
      rewind(8)
      read(8,*) nrv
      close(8)
c     sabina to save all sorted ans in tsub8s.ans
c     first 10 are stored in tsub7_5s.ans as before via unit 6
      open(unit=8,file='tsub8sx.ans')
      rewind(3)
      rewind(2)
      read(2,*) n1,n2,optdd,optmm
      close(2)
      if ( optmm .eq. 0 ) then
      open(unit=3,file='zsigma.dat',status='old')
      rewind(3)
      endif
      rewind(4)
      read(4,*) ncase
      do 51 i=1,ncase
      is(i)=i
      ir(i)=i
   51 continue
      zminmin=10.e+10
      zmaxmin=zminmin
      zminmax=-zminmin
      zmaxmax=zminmax
      zm=zminmin
      zp=zminmax
      do 50 i=1,ncase
      read(9,*) (ix(j,i),j=1,nrv)
      read(4,*) zmean(i),dds(i)
      ysigma=0.0
      if ( optmm .eq. 0 ) read(3,*) ysigma
      if(ysigma.lt.0.0) ysigma=0.0
      ds(i)=ysigma
      sigma(i)=sqrt(dds(i)*dds(i)+ysigma*ysigma)
      ratio(i)=abs(zmean(i))/sigma(i)
      xzmin=zmean(i)-3.*sigma(i)
      xzmax=zmean(i)+3.*sigma(i)
      if (optmm.eq.0) then
      write(7,1000) (ix(j,i),j=1,nrv),zmean(i),dds(i),ysigma,sigma(i),
     1ratio(i)
 1000 format(2x,<nrv>i2,5e12.3 )
      else
      write(7,1001) (ix(j,i),j=1,nrv),zmean(i),sigma(i),ratio(i)
 1001 format(2x,<nrv>i2,3e12.3 )
      endif
      if (zminmin.gt.xzmin) zminmin=xzmin
      if (zminmax.lt.xzmin) zminmax=xzmin
      if (zmaxmin.gt.xzmax) zmaxmin=xzmax
      if (zmaxmax.lt.xzmax) zmaxmax=xzmax
      if (zm.gt.zmean(i)) zm=zmean(i)
      if (zp.lt.zmean(i)) zp=zmean(i)
   50 continue
      close(7)
      call indexx(ncase,sigma,is)
      nt=0
      do 65 i=1,ncase
      ic=is(i)
      if(sigma(ic).gt.1.01e-10) go to 65
      nt=nt+1
   65 continue
c     change to 10, Sabina
c      if(nt.lt.15) then
cc    now changing nt to ncase to save all
cc      if(nt.lt.10) then
cc      nt=10
cc      if(nt.gt.ncase) nt=ncase
c     sabina
cc    add variable iint which is used for the 10
      iint = 10
      if (iint .gt. ncase) iint = ncase
      nt = ncase
      call indexx(ncase,ratio,ir)
c      endif
      if ( optmm .eq. 0 ) close(3)
      close(4)
      close(9)
      level=ix(ncase,1)
c     for write to unit 6
      ip=6
c     for write to unit 8
      iip = 8
      zmin=10.e+10
      zmax=-zmin
c     sabina eliminating line above title
c      write(6,*) ' '
      if(level.ne.3) write(6,*) ' 5 levels analysis & solutions -
     1 these have NOT addressed meeting Target :'
      if(level.ne.3) write(8,*) ' 5 levels analysis & solutions -
     1 these have NOT addressed meeting Target :'
      if(level.eq.3) write(6,*) ' 3 levels analysis & solutions :'
c for blank line after title
      write(6,*) ' '
      do 43 i=1,ncase
    1 format(2i2)
      if(zmin.gt.sigma(i)) then
      zmin = sigma(i)
      ii1=i
      endif
      if(zmax.lt.ratio(i)) then
      ii2=i
      zmax=ratio(i)
      endif
   43 continue
      write(6,*) iint,' ordered solutions for small sigma'
      write(6,*) ' ****************************************************'
      write(8,*) nt,' ordered solutions for small sigma'
      write(8,*) ' ****************************************************'

      if ( optmm.eq.0 ) then
      iptmd = 3
c      if (i .le. iint) then
      call wrt2s(nrv,iptmd,ip)
      call wrt4(iint,nrv,is,zmean,dds,ds,sigma,ratio,ix,ncase,1,ip)
c      endif
      call wrt2s(nrv,iptmd,iip)
      call wrt4(nt,nrv,is,zmean,dds,ds,sigma,ratio,ix,ncase,1,iip)
      else
      iptmd = 3
c      if(i .le. iint) then
      call wrt1s(nrv,iptmd,ip)
      call wrt3(iint,nrv,is,zmean,sigma,ratio,ix,ncase,1,ip)
c      endif
      call wrt1s(nrv,iptmd,iip)
      call wrt3(nt,nrv,is,zmean,sigma,ratio,ix,ncase,1,iip)
      endif
      write(6,*) ' ****************************************************'
      write(8,*) ' ****************************************************'
  
      write(6,*) ' '

      write(6,*)  iint,' ordered solutions for large |mean|/sigma'
      write(8,*)  nt,' ordered solutions for large |mean|/sigma'

      write(6,*) ' ****************************************************'
      write(8,*) ' ****************************************************'
      if ( optmm.eq.0) then
      iptmd = 3
c      if (i .le. iint) then
      call wrt2s(nrv,iptmd,ip)
      call wrt4(iint,nrv,ir,zmean,dds,ds,sigma,ratio,ix,ncase,-1,ip)
c      endif
      call wrt2s(nrv,iptmd,iip)
      call wrt4(nt,nrv,ir,zmean,dds,ds,sigma,ratio,ix,ncase,-1,iip)

      else
      iptmd = 3  
c      if(i .le. iint) then    
      call wrt1s(nrv,iptmd,ip)
      call wrt3(iint,nrv,ir,zmean,sigma,ratio,ix,ncase,-1,ip)
c      endif 
      call wrt1s(nrv,iptmd,i1p)
      call wrt3(nt,nrv,ir,zmean,sigma,ratio,ix,ncase,-1,iip)
      endif
      open(unit=9,file='ckbd.dat')
      rewind(9)
      write(9,*) zm,zp
      write(9,*) zminmin,zminmax
      write(9,*) zmaxmin,zmaxmax
      close(9)
      write(6,*) ' ****************************************************'
      write(8,*) ' ****************************************************'
      close(8)
      write(6,*) ' '
      if(level.ne.3)
     1write(6,*) '  For 5 level gridpoints in the Design region'
      if(level.eq.3)
     1write(6,*) '  For 3 level gridpoints in the Design region'
      write(6,*) '    Mean of z lies in (  ' ,zm,',',zp,'  )'
c      write(6,*) '    zmin bound lies in (  ' ,zminmin,
csabina      write(6,*) '    zmin lies in (  ' ,zminmin,
csabina     1            ',',zminmax,'  )'
c      write(6,*) '    zmax bound lies in (  ' ,zmaxmin,
csabina      write(6,*) '    zmax lies in (  ' ,zmaxmin,
csabina     1            ',',zmaxmax,'  )'

c       write(6,*) '    Mean - 3 sigmaz bound lies in (  ' ,zminmin,
       write(6,*) '    Mean - 3 sigma lies in (  ' ,zminmin,
     1            ',',zminmax,'  )'
c      write(6,*) '    Mean + 3 sigmaz bound lies in (  ' ,zmaxmin,
      write(6,*) '    Mean + 3 sigma lies in (  ' ,zmaxmin,
     1            ',',zmaxmax,'  )'
      write(6,*) ' '
c      write(6,*) ' *** Minimum sigma at        case #',ii1,' ***'
c     write(6,*) ' *** Maximum |mean|/sigma at case #',ii2,' ***'
      write(6,*) ' ****************************************************'
      write(6,*) ' '
      stop
      end
      subroutine indexx(n,arrin,index)
      dimension arrin(1),index(1)
      do 11 j=1,n
      index(j)=j
   11 continue
      if(n.eq.1) return
      l=n/2+1
      ir=n
   10 continue
       if(l.gt.1) then
         l=l-1
         indext=index(l)
         q=arrin(indext)
       else
         indext=index(ir)
         q=arrin(indext)
         index(ir)=index(1)
         ir=ir-1
         if(ir.eq.1) then
           index(1)=indext
           return
         endif
       endif
       i=l
       j=l+l
   20  if(j.le.ir) then
         if(j.lt.ir) then
           if(arrin(index(j)).lt.arrin(index(j+1))) j=j+1
         endif
         if(q.lt.arrin(index(J))) then
           index(I)=index(j)
           i=j
           j=j+j
         else
           j=ir+1
         endif
         go to 20
         endif
         index(i)=indext
      go to 10
      end

