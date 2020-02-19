c23456789012345678902234567890323456789042345678905234567890623456789072
c  ifort csub2_2_new1.f zfnc2.o csub2_s1.o -o csub2_2.exe
c For 2 RV, compute 3 level solutions and then 5 level solution & 
c range of mean, and locate min. of sigma & max. of |mean|/sigma
      dimension xyz(5,8)
     1,value(9),dx(2),mean(9),sigma(9),xsigma(9),vsigma(9)
     2,zab(2),zbc(2),zca(2),zlow(2),zmid(2),zhigh(2)
     4,zmin(9),zmax(9)
      real mean
      open(unit=2,file='xlv3.dat',status='old')
      open(unit=3,file='dopt.ans',status='old')
      open(unit=7,file='option_l.dat',status='old')
      open(unit=9,file='zrange.ans')
      rewind(2)
      rewind(3)
      rewind(7)
      rewind(9)
      read(7,*) n1,n2,n3,isigv,n5,iptmm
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
      write(6,*) '   mean    xsigz    ysigz    sigmaz   spread  |mean|/
     1sigmaz |mean|/spread'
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
c      write(6,*) i,xyz(1,i),xyz(2,i),dx(i)
	zab(i)=-dx(i)
	zbc(i)=-dx(i)
	zca(i)=2.0*dx(i)
        zlow(i)=xyz(1,i)
        zhigh(i)=xyz(2,i)
        zmid(i)=zlow(i)+dx(i)
        dx(i)=0.5*dx(i)
   40 continue
      write(6,*) ' '
      write(6,*) ' 5 levels analysis & solution :'
      write(6,*) ' '
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1000) '        mean      xsigz       ysigz       sigmaz      
     1zmin         zmax     |mean|/sigmaz  |mean|/spread'
1000  format(a106)
      call sub2_1(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma
     1            ,zmin,zmax,xsigma,vsigma)
      else
      write(6,*) '        mean      xsigz       ysigz       sigmaz   |me
     1an|/sigmaz'
      call sub2_2(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma,
     1            xsigma,vsigma)
      endif
      stop
      end
      subroutine chk(neg,nix,niy,sigma5)
      dimension nix(1),niy(1),sigma5(5,5)
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      iy=niy(n)
      nx=ix-ix/2*2
      ny=iy-iy/2*2
      ixp=ix+1
      ixm=ix-1
      iyp=iy+1
      iym=iy-1
c      write(6,*) ix,iy,sigma5(ix,iy)
      if(nx.eq.0.and.ny.eq.0) go to 37
      if(nx.eq.0) go to 38
c niy(n) = 2 or 4
      sigma5(ix,iy)=0.5*amin1(sigma5(ix,iym),sigma5(ix,iyp))
      go to 35
   38 continue
c nix(n) = 2 or 4      
      sigma5(ix,iy)=0.5*amin1(sigma5(ixm,iy),sigma5(ixp,iy))
      go to 35
   37 continue
c nix(n)=niy(n)= 2 or 4
      sigma5(ix,iy)=0.5*amin1(sigma5(ixm,iym),sigma5(ixp,iyp)
     1                    ,sigma5(ixm,iyp),sigma5(ixp,iym))
   35 continue
   34 continue
      return
      end
      subroutine sub2_2(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,
     1                  sigma,xsigma,vsigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),xsigma(1),vsigma(1)
      dimension pnt(3),xsigma5(5,5),nixx(8),niyx(8)
     1,vsigma5(5,5),nixv(8),niyv(8)
      real mean
      zmin1=1.e+10
      zmax4=-zmin1
      negx=0
      negv=0
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z2=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,xsigma,pnt)
      z1=0.0
      if(isigv.eq.0) z1=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,vsigma,pnt)
      xsigma5(ix,iy)=z2
      vsigma5(ix,iy)=z1
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      endif
      if(isigv.eq.0 .and. z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      endif
   33 continue
   32 continue
c      write(6,*) ' negx =',negx,' negv =',negv
      call chk(negx,nixx,niyx,xsigma5)
      if (isigv.eq.0) call chk(negv,nixv,niyv,vsigma5)
      xmin=zmin1
      xmax=-xmin
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      xs=xsigma5(ix,iy)
      vs=vsigma5(ix,iy)
      z2=sqrt(xs**2+vs**2)
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
      write(6,1) ix,iy,z1,xs,vs,z2,z4
    1 format(2i2,4e12.4,2e13.4)
      if(zmin1.lt.z2) go to 100
      zmin1=z2
      minix1=ix
      miniy1=iy
  100 continue
      if(zmax4.gt.z4) go to 53
      zmax4=z4
      maxix4=ix
      maxiy4=iy
   53 continue
   43 continue
   42 continue
   41 continue
   44 continue
      write(6,*) ' '
      write(6,*) ' *** Minimum sigma at ',minix1,miniy1,' ***'
c      write(6,*) ' Minium spread at ',minix3,miniy3
      write(6,*) ' *** Maximum |mean|/sigma at ',maxix4,maxiy4,' ***'
c      write(6,*) ' Minium (mean/spread)**2 at ',minix5,miniy5
      write(6,*) ' '
      write(6,*) ' *** Next, you have the option to input a zTarget rang
     1e.   ***'
      write(9,*) xmin,xmax
      close(9)
      return
      end
      subroutine sub2_1(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean
     1                  ,sigma,zmin,zmax,xsigma,vsigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),zmin(1),zmax(1),xsigma(1),vsigma(1)
      dimension pnt(3),xsigma5(5,5),nixx(8),niyx(8)
     1,nixv(8),niyv(8),zmin5(5,5),zmax5(5,5)
     2,vsigma5(5,5)
      real mean
      zmin1=1.e+10
      zmax6=-zmin1
      zmin3=zmin1
      zmax4=-zmin1
      negx=0
      negv=0
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z2=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,xsigma,pnt)
      z1=0.0
      if(isigv.eq.0) z1=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,vsigma,pnt)
      xsigma5(ix,iy)=z2
      vsigma5(ix,iy)=z1
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      endif
      if(isigv.eq.0 .and. z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      endif
      z1=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,zmin,pnt)
      z2=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,zmax,pnt)
      zmin5(ix,iy)=z1
      zmax5(ix,iy)=z2
      if(z2-z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      endif
   33 continue
   32 continue
c      write(6,*) ' negx =',negx,' negv =',negv
      call chk(negx,nixx,niyx,xsigma5)
      if (isigv.eq.0) call chk(negv,nixv,niyv,vsigma5)
      call chk(negv,nixv,niyv,zmin5)
      call chk(negv,nixv,niyv,zmax5)
      xmin=zmin1
      xmax=-xmin
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      xs=xsigma5(ix,iy)
      vs=vsigma5(ix,iy)
      z2=sqrt(xs**2+vs**2)
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
c      z5=(z1/z3)**2
      z6=zmin5(ix,iy)
      z7=zmax5(ix,iy)
      z3=z7-z6
      z5=abs(z1)/z3
      write(6,1) ix,iy,z1,xs,vs,z2,z6,z7,z4,z5
    1 format(2i2,6e12.4,2e13.4)
      if(zmin1.lt.z2) go to 100
      zmin1=z2
      minix1=ix
      miniy1=iy
  100 continue
      if(zmax4.gt.z4) go to 53
      zmax4=z4
      maxix4=ix
      maxiy4=iy
   53 continue
      if(zmin3.lt.z3) go to 73
      zmin3=z3
      minix3=ix
      miniy3=iy
   73 continue
      if(zmax6.gt.z5) go to 63
      zmax6=z5
      maxix5=ix
      maxiy5=iy
   63 continue
   43 continue
   42 continue
   41 continue
   44 continue
      write(6,*) ' '
      write(6,*) ' *** Minium sigma at ',minix1,miniy1,' ***'
      write(6,*) ' *** Minium spread at ',minix3,miniy3,' ***'
      write(6,*) ' *** Maxium |mean|/sigma at ',maxix4,maxiy4,' ***'
      write(6,*) ' *** Maxium |mean|/spread at ',maxix5,maxiy5,' ***'
      write(6,*) ' '
      write(6,*) ' *** Next, you have the option to input a zTarget rang
     1e.   ***'
      write(9,*) xmin,xmax
      close(9)
      return
      end
