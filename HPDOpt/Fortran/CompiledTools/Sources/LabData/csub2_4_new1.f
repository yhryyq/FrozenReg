c23456789012345678902234567890323456789042345678905234567890623456789072
c  ifort csub2_4_new1.f zfnc4.o csub2_s1.o -o csub2_4.exe
c For 4 RV, compute 3 level solutions and then 5 level solution & 
c range of mean, and locate min. of sigma & max. of |mean|/sigma
      dimension xyz(5,8)
     1,value(81),dx(4),mean(81),sigma(81)
     2,zab(4),zbc(4),zca(4),zlow(4),zmid(4),zhigh(4)
     3,xsigma(81),vsigma(81),spread(81),value2(81)
     5,zmin(81),zmax(81)
      real mean
      open(unit=2,file='xlv3.dat',status='old')
      open(unit=3,file='dopt.ans',status='old')
      open(unit=7,file='option_l.dat',status='old')
      open(unit=9,file='zrange.ans')
      rewind(2)
      rewind(3)
      rewind(7)
      rewind(9)
      read(7,*) n1,n2,n3,isigv,n4,iptmm
      close(7)
      if(isigv.eq.0) then
      open(unit=4,file='tzsigma.dat',status='old')
      rewind(4)
      endif
      nv=1
    6 continue
      read(2,*,end=5) xyz(1,nv),dummy,xyz(2,nv)
      nv=nv+1
      go to 6
    5 continue
      close(2)
      nv=nv-1
c      write(6,*) ' nv = ',nv
      write(6,*) ' 3 levels analysis :'
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1000) '    mean      xsigz       ysigz       sigmaz      spre
     1ad    |mean|/sigmaz |mean|/spread'
1000  format(a88)
      call sub1_1(isigv,nv,mean,sigma,zmin,zmax,spread,value,value2,
     1            xsigma,vsigma)
      else
      write(6,*) '    mean      xsigz       ysigz       sigmaz   |mean|/
     1sigmaz'
      call sub1_2(isigv,nv,mean,sigma,value,xsigma,vsigma)
      endif
      if(isigv.eq.0) close(4)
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
      write(6,*) ' '
      write(6,*) ' '
c      write(6,*) ' 5 levels analysis & solution :'
       write(6,*) ' 5 levels analysis & solutions -
     1 these have NOT addressed meeting Target :'
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1001) '          mean      xsigz       ysigz       sigmaz    
     1  zmin        zmax      |mean|/sigmaz  |mean|/spread'
1001  format(a106)
      call sub2_1(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma
     1            ,zmin,zmax,xsigma,vsigma)
      else
      write(6,*) '            mean      xsigz       ysigz       sigmaz  
     1 |mean|/sigmaz'
      call sub2_2(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma,
     1            xsigma,vsigma)
      endif
      stop
      end
      subroutine chk(neg,nix,niy,niz,niw,sigma5)
      dimension nix(1),niy(1),niz(1),niw(1),sigma5(5,5,5,5)
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      iy=niy(n)
      iz=niz(n)
      iw=niw(n)
c      write(6,*) ix,iy,iz,iw,sigma5(ix,iy,iz,iw)
      nx=ix-ix/2*2
      ny=iy-iy/2*2
      nz=iz-iz/2*2
      nw=iw-iw/2*2
      ixp=ix+1
      ixm=ix-1
      iyp=iy+1
      iym=iy-1
      izp=iz+1
      izm=iz-1
      iwp=iw+1
      iwm=iw-1
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 49
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0) go to 39
      if(nx.eq.0.and.ny.eq.0.and.nw.eq.0) go to 36
      if(nx.eq.0.and.nz.eq.0.and.nw.eq.0) go to 46
      if(ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 56
      if(nx.eq.0.and.ny.eq.0) go to 37
      if(ny.eq.0.and.nz.eq.0) go to 47
      if(nz.eq.0.and.nx.eq.0) go to 57
      if(nx.eq.0.and.nw.eq.0) go to 67
      if(ny.eq.0.and.nw.eq.0) go to 77
      if(nz.eq.0.and.nw.eq.0) go to 87
      if(nx.eq.0) go to 38
      if(nz.eq.0) go to 48
      if(nw.eq.0) go to 58
c nix(n) odd, niy(n) even,niz(n) odd
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ix,iym,iz,iw)
     1                         ,sigma5(ix,iyp,iz,iw))
      go to 35
   38 continue
c nix(n) = even, niy(n) odd, niz(n) odd      
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ixm,iy,iz,iw)
     1                         ,sigma5(ixp,iy,iz,iw))
      go to 35
   48 continue
c nix(n) = odd, niy(n) odd, niz(n) even      
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ix,iy,izm,iw)
     1                         ,sigma5(ix,iy,izp,iw))
      go to 35
   58 continue
c nix(n) = odd, niy(n) odd, niz(n) even      
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ix,iy,iz,iwm)
     1                         ,sigma5(ix,iy,iz,iwp))
      go to 35
   37 continue
c nix(n), niy(n) even, niz(n) odd
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ixm,iym,iz,iw)
     1                   ,sigma5(ixp,iyp,iz,iw)
     2    ,sigma5(ixm,iyp,iz,iw),sigma5(ixp,iym,iz,iw))
      go to 35
   47 continue
c niy(n), niz(n) even, nix(n) odd
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ix,iym,izm,iw)
     1                   ,sigma5(ix,iyp,izp,iw)
     2    ,sigma5(ix,iym,izp,iw),sigma5(ix,iyp,izm,iw))
      go to 35
   57 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ixm,iy,izm,iw)
     1                   ,sigma5(ixp,iy,izp,iw)
     2    ,sigma5(ixm,iy,izp,iw),sigma5(ixp,iy,izm,iw))
      go to 35
   67 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ixm,iy,iz,iwm)
     1                   ,sigma5(ixp,iy,iz,iwp)
     2    ,sigma5(ixm,iy,iz,iwp),sigma5(ixp,iy,iz,iwm))
      go to 35
   77 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ix,iym,iz,iwm)
     1                   ,sigma5(ix,iyp,iz,iwp)
     2    ,sigma5(ix,iym,iz,iwp),sigma5(ix,iyp,iz,iwm))
      go to 35
   87 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ix,iy,izm,iwm)
     1                   ,sigma5(ix,iy,izp,iwp)
     2    ,sigma5(ix,iy,izp,iwm),sigma5(ix,iy,izm,iwp))
      go to 35
   39 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ixm,iym,izm,iw)
     1                        ,sigma5(ixp,iyp,izm,iw)
     2  ,sigma5(ixm,iyp,izm,iw),sigma5(ixp,iym,izm,iw)
     3  ,sigma5(ixm,iym,izp,iw),sigma5(ixp,iyp,izp,iw)
     4  ,sigma5(ixm,iyp,izp,iw),sigma5(ixp,iym,izp,iw))
      go to 35
   36 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ixm,iym,iz,iwm)
     1                        ,sigma5(ixp,iyp,iz,iwm)
     2  ,sigma5(ixm,iyp,iz,iwm),sigma5(ixp,iym,iz,iwm)
     3  ,sigma5(ixm,iym,iz,iwp),sigma5(ixp,iyp,iz,iwp)
     4  ,sigma5(ixm,iyp,iz,iwp),sigma5(ixp,iym,iz,iwp))
      go to 35
   46 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ixm,iy,izm,iwm)
     1                        ,sigma5(ixp,iy,izm,iwp)
     2  ,sigma5(ixm,iy,izm,iwp),sigma5(ixp,iy,izm,iwm)
     3  ,sigma5(ixm,iy,izp,iwm),sigma5(ixp,iy,izp,iwp)
     4  ,sigma5(ixm,iy,izp,iwp),sigma5(ixp,iy,izp,iwm))
      go to 35
   56 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw)=0.5*amin1(sigma5(ix,iym,izm,iwm)
     1                        ,sigma5(ix,iyp,izm,iwp)
     2  ,sigma5(ix,iyp,izm,iwm),sigma5(ix,iym,izm,iwp)
     3  ,sigma5(ix,iym,izp,iwm),sigma5(ix,iyp,izp,iwp)
     4  ,sigma5(ix,iyp,izp,iwm),sigma5(ix,iym,izp,iwp))
      go to 35
   49 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw)=.5*amin1(sigma5(ixm,iym,izm,iwm)
     1                        ,sigma5(ixp,iyp,izm,iwm)
     2,sigma5(ixm,iyp,izm,iwm),sigma5(ixp,iym,izm,iwm)
     3,sigma5(ixm,iym,izp,iwm),sigma5(ixp,iyp,izp,iwm)
     4,sigma5(ixm,iyp,izp,iwm),sigma5(ixp,iym,izp,iwm)
     1,sigma5(ixm,iym,izm,iwp),sigma5(ixp,iyp,izm,iwp)
     2,sigma5(ixm,iyp,izm,iwp),sigma5(ixp,iym,izm,iwp)
     3,sigma5(ixm,iym,izp,iwp),sigma5(ixp,iyp,izp,iwp)
     4,sigma5(ixm,iyp,izp,iwp),sigma5(ixp,iym,izp,iwp))
   35 continue
   34 continue
      return
      end
      subroutine sub2_2(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,
     1                  sigma,xsigma,vsigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),xsigma(1),vsigma(1)
      dimension pnt(4),xsigma5(5,5,5,5),nixx(272),niyx(272),nizx(272)
     1,vsigma5(5,5,5,5),nixv(272),niyv(272),nizv(272),niwx(272)
     2,niwv(272)
      real mean
      zmin1=1.e+10
      zmax4=-zmin1
      negx=0
      negv=0
      do 94 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 93 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=0.0
      z2=zfnc4(zab,zbc,zca,zhigh,zmid,zlow,xsigma,pnt)
      if(isigv.eq.0) z1=zfnc4(zab,zbc,zca,zhigh,zmid,zlow,vsigma,pnt)
      xsigma5(ix,iy,iz,iw)=z2
      vsigma5(ix,iy,iz,iw)=z1
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
      if(isigv.eq.0 .and. z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      endif
c      sigma5(ix,iy,iz,iw)=z2
   33 continue
   32 continue
   93 continue
   94 continue
      call chk(negx,nixx,niyx,nizx,niwx,xsigma5)
      if (isigv.eq.0) call chk(negv,nixv,niyv,nizv,niwv,vsigma5)
      xmin=zmin1
      xmax=-xmin
      do 98 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc4(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      xs=xsigma5(ix,iy,iz,iw)
      vs=vsigma5(ix,iy,iz,iw)
      z2=sqrt(xs**2+vs**2)                                      
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
      write(6,1) ix,iy,iz,iw,z1,xs,vs,z2,z4
    1 format(4i2,4e12.4,e13.4)
      if(zmin1.lt.z2) go to 100
      zmin1=z2
      minix1=ix
      miniy1=iy
      miniz1=iz
      miniw1=iw
  100 continue
      if(zmax4.gt.z4) go to 53
      zmax4=z4
      maxix4=ix
      maxiy4=iy
      maxiz4=iz
      maxiw4=iw
   53 continue
   43 continue
   42 continue
   92 continue
   98 continue
   41 continue
   44 continue
      write(6,*) ' *** Minium sigma at ',minix1,miniy1,miniz1,miniw1
     1,' ***'
c      write(6,*) ' Minimum spread at ',minix3,miniy3,miniz3
      write(6,*) ' *** Maxium |mean|/sigma at ',maxix4,maxiy4,maxiz4,
     1maxiw4,' ***'
c      write(6,*) ' Minimum (mean/spread)**2 at ',minix5,miniy5
c      close(8)
      write(6,*) ' '
      write(6,*) ' *** Next, you have the option to input a zTarget rang
     1e.   ***'
c      write(6,*) '     The range of the value of z in your Design Region
c     1'
c      write(6,*) '           is between',xmin,' and ',xmax,';'
c      write(6,*) '        the zTarget range SHOULD BE INSIDE this interv
c     1al.'
      write(9,*) xmin,xmax
      close(9)
      return
      end
      subroutine sub2_1(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean
     1                  ,sigma,zmin,zmax,xsigma,vsigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),zmin(1),zmax(1),xsigma(1),vsigma(1)
      dimension pnt(4),xsigma5(5,5,5,5),nixx(272),niyx(272),nizx(272)
     1,nixv(272),niyv(272),nizv(272),zmin5(5,5,5,5),zmax5(5,5,5,5)
     2,vsigma5(5,5,5,5),niwx(272),niwv(272)
      real mean
      zmin1=1.e+10
      zmax6=-zmin1
      zmin3=zmin1
      zmax4=-zmin1
      negx=0
      negv=0
      do 94 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 93 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=0.0
      z2=zfnc4(zab,zbc,zca,zhigh,zmid,zlow,xsigma,pnt)
      if(isigv.eq.0) z1=zfnc4(zab,zbc,zca,zhigh,zmid,zlow,vsigma,pnt)
      xsigma5(ix,iy,iz,iw)=z2
      vsigma5(ix,iy,iz,iw)=z1
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
      if(isigv.eq.0 .and. z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      endif
      z1=zfnc4(zab,zbc,zca,zhigh,zmid,zlow,zmin,pnt)
      z2=zfnc4(zab,zbc,zca,zhigh,zmid,zlow,zmax,pnt)
      zmin5(ix,iy,iz,iw)=z1
      zmax5(ix,iy,iz,iw)=z2
      if(z2-z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      endif
c      sigma5(ix,iy,iz,iw)=z2
   33 continue
   32 continue
   93 continue
   94 continue
      call chk(negx,nixx,niyx,nizx,niwx,xsigma5)
      if (isigv.eq.0) call chk(negv,nixv,niyv,nizv,niwv,vsigma5)
      call chk(negv,nixv,niyv,nizv,niwv,zmin5)
      call chk(negv,nixv,niyv,nizv,niwv,zmax5)
      xmin=zmin1
      xmax=-xmin
      do 98 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc4(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      xs=xsigma5(ix,iy,iz,iw)
      vs=vsigma5(ix,iy,iz,iw)
      z2=sqrt(xs**2+vs**2)                                      
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
      z6=zmin5(ix,iy,iz,iw)
      z7=zmax5(ix,iy,iz,iw)
      z3=z7-z6
      z5=abs(z1)/z3
      write(6,1) ix,iy,iz,iw,z1,xs,vs,z2,z6,z7,z4,z5
    1 format(4i2,6e12.4,2e13.4)
      if(zmin1.lt.z2) go to 100
      zmin1=z2
      minix1=ix
      miniy1=iy
      miniz1=iz
      miniw1=iw
  100 continue
      if(zmax4.gt.z4) go to 53
      zmax4=z4
      maxix4=ix
      maxiy4=iy
      maxiz4=iz
      maxiw4=iw
   53 continue
      if(zmin3.lt.z3) go to 73
      zmin3=z3
      minix3=ix
      miniy3=iy
      miniz3=iz
      miniw3=iw
   73 continue
      if(zmax6.gt.z5) go to 63
      zmax6=z5
      maxix5=ix
      maxiy5=iy
      maxiz5=iz
      maxiw5=iw
   63 continue
   43 continue
   42 continue
   92 continue
   98 continue
   41 continue
   44 continue
      write(6,*) ' *** Minium sigma at ',minix1,miniy1,miniz1,miniw1
     1,' ***'
      write(6,*) ' *** Minium spread at ',minix3,miniy3,miniz3,miniw3
     1,' ***'
      write(6,*) ' *** Maxium |mean|/sigma at ',maxix4,maxiy4,maxiz4,
     1maxiw4,' ***'
      write(6,*) ' *** Maxium |mean|/spread at ',maxix5,maxiy5,maxiz5,
     1maxiw5,' ***'
      write(6,*) ' '
      write(6,*) ' *** Next, you have the option to input a zTarget rang
     1e.   ***'
      write(9,*) xmin,xmax
      close(9)
      return
      end
