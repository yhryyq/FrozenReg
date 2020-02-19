c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort tsub6s_1_new.f wrt1to2.o -o tsub6s_1.exe
c
c Pick min. of sigma & max. of |mean|/sigma from solutions within
c specified zTarget range
      dimension zmean(15000),sigma(15000),ratio(15000)
     1,ds(15000),dds(15000),ix(11,15000)
      open(unit=2,file='option_l.dat',status='old')
      open(unit=4,file='ddms.ans',status='old')
      open(unit=5,file='R000.run',status='old')
c      open(unit=8,file='level.dat',status='old')
c      rewind(8)
c      read(8,*) lv
c      close(8)
      lv = 5
      open(unit=8,file='R000z1.file',status='old')
      rewind(8)
      read(8,*) nrv
      close(8)
      open(unit=8,file='target.dat',status='old')
      rewind(8)
      read(8,*) iptmd,target,offset
      close(8)
      open(unit=8,file='target.ans',status='old')
      rewind(8)
      read(8,*) ncase
      do 100 i =1,ncase
      read(8,*) z,(ix(j,i),j=1,nrv)
  100 continue
      close(8)
c      bdl=tm-dtm
c      bdh=tm+dtm
      rewind(2)
      read(2,*) n1,n2,optdd,optmm
      close(2)
      rewind(4)
      rewind(5)
      read(5,*) irun
      close(5)
c      read(4,*) ncase
      do 50 i=1,ncase
      read(4,*) zmean(i),dds(i),ds(i)
c      if ( optmm .eq. 0 ) read(3,*) ds(i)
      sigma(i)=sqrt(dds(i)*dds(i)+ds(i)*ds(i))
      ratio(i)=abs(zmean(i))/sigma(i)
c      write(6,*) zmean(i),sigma(i),ratio(i)
   50 continue
c      if ( optmm .eq. 0 ) close(3)
      close(4)
      open(unit=8,file='in_target.ans')
      rewind(8)
      ip=8
      write(ip,*) ' Cases meeting zTarget constraint :'
      write(ip,*) ' ***************************************************'
      if ( iptmd-3 ) 71,72,73
   73 continue
c t1 < zmean < t2
      if ( optmm.eq.0 ) then
      call wrt2s(nrv,iptmd,ip)
      call wrt4_3(ncase,nrv,zmean,dds,ds,sigma,ratio,ix,ip)
      else
      call wrt1s(nrv,iptmd,ip)
      call wrt3_3(ncase,nrv,zmean,sigma,ratio,ix,ip)
      endif
      go to 74
   72 continue
c  t1 < z < t2
      if ( optmm.eq.0 ) then
      call wrt2s(nrv,iptmd,ip)
      call wrt4_2(ncase,nrv,zmean,dds,ds,sigma,ratio,ix,ip)
      else
      call wrt1s(nrv,iptmd,ip)
      call wrt3_2(ncase,nrv,zmean,sigma,ratio,ix,ip)
      endif
      go to 74
   71 continue
c z < t1 or > t1
      if ( optmm.eq.0 ) then
      call wrt2s(nrv,iptmd,ip)
      call wrt4_1(ncase,nrv,zmean,dds,ds,sigma,ratio,ix,iptmd,ip)
      else
      call wrt1s(nrv,iptmd,ip)
      call wrt3_1(ncase,nrv,zmean,sigma,ratio,ix,iptmd,ip)
      endif
   74 continue
      zmin=10.e+10
      zmax=-zmin
c      zmin1=zmin
c      zmax1=zmax
c      ii3=0
c      ii4=0
c      if ( optmm.eq.0 ) then
c      write(6,*) ' case#       mean        xsigz       ysigz       sigma
c     1z  |mean|/sigmaz'
c      else
c      write(6,*) ' case#   mean       sigma  |mean|/sigma    levels'
c      endif
      do 43 i=1,ncase
c      write(6,1) ix,iy,iw,zmean(i)
    1 format(2i2)
c      if ( optmm.eq.0) then
c      write(6,2) i,zmean(i),dds(i),ds(i),sigma(i),ratio(i)
c      else
c      write(6,5) i,zmean(i),sigma(i),ratio(i),(ix(j,i),j=1,nrv)
c      endif
    5 format(i5,1h ,3e11.3,4h    ,11i3)
    2 format(i5,4h    ,5e12.3)
      if(zmin.gt.sigma(i)) then
      zmin = sigma(i)
      ii1=i
c        if ( zmean(i).gt.bdl.and.zmean(i).lt.bdh) then
c        ii3=i
c        zmin1=zmin
c        endif
      endif
      if(zmax.lt.ratio(i)) then
      ii2=i
      zmax=ratio(i)
c        if ( zmean(i).gt.bdl.and.zmean(i).lt.bdh) then
c        ii4=i
c        zmax1=zmax
c        endif
      endif
   43 continue
      write(6,*) ' ****************************************************'
      write(6,*) ' '
c      write(6,*) ' Solution from above cases where means now might not b
c     1e in specified z bounds'
      itotal = lv**nrv
      write(6,*) ' *** ',ncase,' out of ',itotal,' cases meet zTarget co
     1nstraint ***'
      write(6,*) ' '
c      write(6,*) ' *** Minimum sigma (= ',zmin,' ) at case#',ii1,' ***'
c      write(6,77) (ix(j,ii1),j=1,nrv)
      write(6,771) '     Minimum sigma (= ',zmin,
     1 ') at the case with respective levels of ', (ix(j,ii1),j=1,nrv)
  771 format(a22, e12.3, a40, 11i2) 
c      write(6,77) (ix(j,ii1),j=1,nrv)
      write(6,*) ' '
      write(6,772) '     Maximum |mean|/sigma (= ',zmax, 
     1 ') at the case with respective levels of ', (ix(j,ii2),j=1,nrv)
  772 format(a29, e12.3, a40, 11i2)
c      write(6,77) (ix(j,ii2),j=1,nrv)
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
c sabina     write(6,*) ' '
c sabina  write(6,*) ' ****************************************************'
   77 format(50h                         with respective levels of,11i2)
      write(ip,*) ' *** Minimum sigma at        case #',ii1,' ***'
      write(ip,*) ' *** Maximum |mean|/sigma at case #',ii2,' ***'
      write(ip,*) ' '
c      if(ii3.eq.0.and.ii4.eq.0) then
c      write(6,*) 'None of the above solutions are in specified z bounds'
c      else
c      write(6,*) ' Solution from above cases where means are in specifie
c     1d bounds'
c        if(ii3.ne.0)
c     1write(6,*) ' *** Minium sigma at        case #',ii3,' ***'
c        if(ii4.ne.0)
c     1write(6,*) ' *** Maxium |mean|/sigma at case #',ii4,' ***'
c      endif
c sabina  write(ip,*) ' ***************************************************'
      stop
      end
      subroutine wrt3_2(nt,nrv,zmean,sigma,ratio,ix,ip)
c t1 < z < t2 and optmm = 1
      dimension zmean(1),sigma(1),ratio(1)
      dimension ix(11,1)
   62 format(1x,i3,6x,2i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   63 format(1x,i3,4x,3i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   64 format(1x,i3,4x,4i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
    5 format(1x,i3,4x,5i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   66 format(1x,i3,4x,6i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   67 format(1x,i3,6x,i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   77 format(1x,i3,4x,7i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   68 format(1x,i3,4x,8i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   69 format(1x,i3,4x,9i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   70 format(1x,i3,4x,10i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   71 format(1x,i3,4x,11i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   72 format(1x,i3,4x,12i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   73 format(1x,i3,4x,13i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   74 format(1x,i3,4x,14i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   75 format(1x,i3,4x,15i2,3e12.3,3h  (,e11.3,1h,,e11.3,2h ))
      do 52 ic=1,nt
      zp3=zmean(ic)+3.*sigma(ic)
      zm3=zmean(ic)-3.*sigma(ic)
      go to (112,12,13,14,15,16,17,18,19,20,21,22,23,24,25),nrv
  112 continue
      write(ip,67) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   12 continue
      write(ip,62) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   13 continue
      write(ip,63) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   14 continue
      write(ip,64) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   15 continue
      write(ip,5) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   16 continue
      write(ip,66) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   17 continue
      write(ip,77) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   18 continue
      write(ip,68) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
   19 continue
      write(ip,69) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   20 continue
      write(ip,70) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   21 continue
      write(ip,71) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   22 continue
      write(ip,72) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   23 continue
      write(ip,73) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   24 continue
      write(ip,74) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
      go to 52
   25 continue
      write(ip,75) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),zm3,zp3
   52 continue
      return
      end
      subroutine wrt3_3(nt,nrv,zmean,sigma,ratio,ix,ip)
c t1 < zmean < t2 and optmm = 1
      dimension zmean(1),sigma(1),ratio(1)
      dimension ix(11,1)
   62 format(1x,i3,6x,2i2,6e12.3)
   63 format(1x,i3,4x,3i2,6e12.3)
   64 format(1x,i3,4x,4i2,6e12.3)
    5 format(1x,i3,4x,5i2,6e12.3)
   66 format(1x,i3,4x,6i2,6e12.3)
   67 format(1x,i3,6x,i2,6e12.3)
   77 format(1x,i3,4x,7i2,6e12.3)
   68 format(1x,i3,4x,8i2,6e12.3)
   69 format(1x,i3,4x,9i2,6e12.3)
   70 format(1x,i3,4x,10i2,6e12.3)
   71 format(1x,i3,4x,11i2,6e12.3)
   72 format(1x,i3,4x,12i2,6e12.3)
   73 format(1x,i3,4x,13i2,6e12.3)
   74 format(1x,i3,4x,14i2,6e12.3)
   75 format(1x,i3,4x,15i2,6e12.3)
      do 52 ic=1,nt
      zp3=zmean(ic)+3.*sigma(ic)
      zm3=zmean(ic)-3.*sigma(ic)
      go to (112,12,13,14,15,16,17,18,19,20,21,22,23,24,25),nrv
  112 continue
      write(ip,67) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   12 continue
      write(ip,62) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   13 continue
      write(ip,63) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   14 continue
      write(ip,64) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   15 continue
      write(ip,5) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   16 continue
      write(ip,66) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   17 continue
      write(ip,77) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   18 continue
      write(ip,68) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
   19 continue
      write(ip,69) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   20 continue
      write(ip,70) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   21 continue
      write(ip,71) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   22 continue
      write(ip,72) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   23 continue
      write(ip,73) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   24 continue
      write(ip,74) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
      go to 52
   25 continue
      write(ip,75) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic)
   52 continue
      return
      end
      subroutine wrt3_1(nt,nrv,zmean,sigma,ratio,ix,iptmd,ip)
c  z < t1 or z > t1 and optmm = 1
      dimension zmean(1),sigma(1),ratio(1),z3(2)
      dimension ix(11,1)
   62 format(1x,i3,6x,2i2,6e12.3)
   63 format(1x,i3,4x,3i2,6e12.3)
   64 format(1x,i3,4x,4i2,6e12.3)
    5 format(1x,i3,4x,5i2,6e12.3)
   66 format(1x,i3,4x,6i2,6e12.3)
   67 format(1x,i3,6x,i2,6e12.3)
   77 format(1x,i3,4x,7i2,6e12.3)
   68 format(1x,i3,4x,8i2,6e12.3)
   69 format(1x,i3,4x,9i2,6e12.3)
   70 format(1x,i3,4x,10i2,6e12.3)
   71 format(1x,i3,4x,11i2,6e12.3)
   72 format(1x,i3,4x,12i2,6e12.3)
   73 format(1x,i3,4x,13i2,6e12.3)
   74 format(1x,i3,4x,14i2,6e12.3)
   75 format(1x,i3,4x,15i2,6e12.3)
      do 52 ic=1,nt
      z3(2)=zmean(ic)+3.*sigma(ic)
      z3(1)=zmean(ic)-3.*sigma(ic)
      go to (112,12,13,14,15,16,17,18,19,20,21,22,23,24,25),nrv
  112 continue
      write(ip,67) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   12 continue
      write(ip,62) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   13 continue
      write(ip,63) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   14 continue
      write(ip,64) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   15 continue
      write(ip,5) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   16 continue
      write(ip,66) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   17 continue
      write(ip,77) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   18 continue
      write(ip,68) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
   19 continue
      write(ip,69) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   20 continue
      write(ip,70) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   21 continue
      write(ip,71) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   22 continue
      write(ip,72) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   23 continue
      write(ip,73) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   24 continue
      write(ip,74) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
      go to 52
   25 continue
      write(ip,75) ic,(ix(j,ic),j=1,nrv),zmean(ic),sigma(ic),
     1ratio(ic),z3(iptmd)
   52 continue
      return
      end
      subroutine wrt4_2(i15,nrv,zmean,dds,ds,sigma,ratio,ix,ip)
c t1 < z < t2 and optmm = 0
      dimension zmean(1),sigma(1),ratio(1),dds(1),ds(1)
      dimension ix(11,1)
    2 format(1x,i3,6x,2i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
    3 format(1x,i3,4x,3i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
    4 format(1x,i3,4x,4i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
    5 format(1x,i3,4x,5i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
    6 format(1x,i3,4x,6i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
    8 format(1x,i3,6x,i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   37 format(1x,i3,4x,7i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   38 format(1x,i3,4x,8i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   39 format(1x,i3,4x,9i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   40 format(1x,i3,4x,10i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   41 format(1x,i3,4x,11i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   42 format(1x,i3,4x,12i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   43 format(1x,i3,4x,13i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   44 format(1x,i3,4x,14i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
   45 format(1x,i3,4x,15i2,5e12.3,3h  (,e11.3,1h,,e11.3,2h ))
      do 52 ic=1,i15
      zp3=zmean(ic)+3.*sigma(ic)
      zm3=zmean(ic)-3.*sigma(ic)
      go to (112,12,13,14,15,16,17,18,19,20,21,22,23,24,25),nrv
  112 continue
      write(ip,8) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   12 continue
      write(ip,2) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   13 continue
      write(ip,3) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   14 continue
      write(ip,4) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   15 continue
      write(ip,5) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   16 continue
      write(ip,6) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   17 continue
      write(ip,37) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   18 continue
      write(ip,38) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   19 continue
      write(ip,39) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   20 continue
      write(ip,40) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   21 continue
      write(ip,41) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   22 continue
      write(ip,42) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   23 continue
      write(ip,43) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   24 continue
      write(ip,44) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
      go to 52
   25 continue
      write(ip,45) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),zm3,zp3
   52 continue
      return
      end
      subroutine wrt4_3(i15,nrv,zmean,dds,ds,sigma,ratio,ix,ip)
c t1 < zmean < t2 and optmm = 0
      dimension zmean(1),sigma(1),ratio(1),dds(1),ds(1)
      dimension ix(11,1)
    2 format(1x,i3,6x,2i2,5e12.3)
    3 format(1x,i3,4x,3i2,7e12.3)
    4 format(1x,i3,4x,4i2,7e12.3)
    5 format(1x,i3,4x,5i2,7e12.3)
    6 format(1x,i3,4x,6i2,7e12.3)
    8 format(1x,i3,6x,i2,7e12.3)
   37 format(1x,i3,4x,7i2,5e12.3)
   38 format(1x,i3,4x,8i2,5e12.3)
   39 format(1x,i3,4x,9i2,5e12.3)
   40 format(1x,i3,4x,10i2,5e12.3)
   41 format(1x,i3,4x,11i2,5e12.3)
   42 format(1x,i3,4x,12i2,5e12.3)
   43 format(1x,i3,4x,13i2,5e12.3)
   44 format(1x,i3,4x,14i2,5e12.3)
   45 format(1x,i3,4x,15i2,5e12.3)
      do 52 ic=1,i15
      go to (112,12,13,14,15,16,17,18,19,20,21,22,23,24,25),nrv
  112 continue
      write(ip,8) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   12 continue
      write(ip,2) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   13 continue
      write(ip,3) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   14 continue
      write(ip,4) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   15 continue
      write(ip,5) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   16 continue
      write(ip,6) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   17 continue
      write(ip,37) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   18 continue
      write(ip,38) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   19 continue
      write(ip,39) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   20 continue
      write(ip,40) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   21 continue
      write(ip,41) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   22 continue
      write(ip,42) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   23 continue
      write(ip,43) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   24 continue
      write(ip,44) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
      go to 52
   25 continue
      write(ip,45) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic)
   52 continue
      return
      end
      subroutine wrt4_1(i15,nrv,zmean,dds,ds,sigma,ratio,ix,iptmd,ip)
c z < t1 or z > t1 and optmm = 0
      dimension zmean(1),sigma(1),ratio(1),dds(1),ds(1),z3(2)
      dimension ix(11,1)
    2 format(1x,i3,6x,2i2,7e12.3)
    3 format(1x,i3,4x,3i2,7e12.3)
    4 format(1x,i3,4x,4i2,7e12.3)
    5 format(1x,i3,4x,5i2,7e12.3)
    6 format(1x,i3,4x,6i2,7e12.3)
    8 format(1x,i3,6x,i2,7e12.3)
   37 format(1x,i3,4x,7i2,7e12.3)
   38 format(1x,i3,4x,8i2,7e12.3)
   39 format(1x,i3,4x,9i2,7e12.3)
   40 format(1x,i3,4x,10i2,7e12.3)
   41 format(1x,i3,4x,11i2,7e12.3)
   42 format(1x,i3,4x,12i2,7e12.3)
   43 format(1x,i3,4x,13i2,7e12.3)
   44 format(1x,i3,4x,14i2,7e12.3)
   45 format(1x,i3,4x,15i2,7e12.3)
      do 52 ic=1,i15
      z3(2)=zmean(ic)+3.*sigma(ic)
      z3(1)=zmean(ic)-3.*sigma(ic)
      go to (112,12,13,14,15,16),nrv
  112 continue
      write(ip,8) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   12 continue
      write(ip,2) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   13 continue
      write(ip,3) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   14 continue
      write(ip,4) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   15 continue
      write(ip,5) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   16 continue
      write(ip,6) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   17 continue
      write(ip,37) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   18 continue
      write(ip,38) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   19 continue
      write(ip,39) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   20 continue
      write(ip,40) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   21 continue
      write(ip,41) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   22 continue
      write(ip,42) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   23 continue
      write(ip,43) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   24 continue
      write(ip,44) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
      go to 52
   25 continue
      write(ip,45) ic,(ix(j,ic),j=1,nrv),zmean(ic),dds(ic),ds(ic),
     1sigma(ic),ratio(ic),z3(iptmd)
   52 continue
      return
      end
