c23456789012345678902234567890323456789042345678905234567890623456789072
c  ifort csub2_5_new1.f ~/opt1z/zfnc5.o csub2s.o chk5.o -o csub2_5.exe
c For 5 RV, computing 3 level analysis and then 5 level solution &
c range of mean
      dimension xyz(5,8)
     1,value(243),dx(5),mean(243),sigma(243)
     2,zab(5),zbc(5),zca(5),zlow(5),zmid(5),zhigh(5)
     3,spread(243),value2(243)
     5,zmin(243),zmax(243)
      real mean
      open(unit=2,file='xlv3.dat',status='old')
      open(unit=3,file='dopt.ans',status='old')
      open(unit=9,file='zrange.ans')
      rewind(2)
      rewind(3)
      rewind(9)
      open(unit=7,file='option_a.dat',status='old')
      rewind(7)
      read(7,*) n1,n2,n3,n4,iptmm
      close(7)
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
      if ( iptmm.eq.2 ) then
      write(6,*) '    mean       sigma   |mean|/sigma'
      call sub1_2(nv,mean,sigma,value)
      else
      write(6,*) '    mean       sigma      spread   |mean|/sigma |mean|
     1/spread'
      call sub1_1(nv,mean,sigma,zmin,zmax,spread,value,value2)
      endif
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
      if ( iptmm.eq.1) then
      write(6,1000) '          mean       sigma        zmin        zmax    
     1|mean|/sigma |mean|/spread'
1000  format(a81)
      call sub2_1(xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma
     1            ,zmin,zmax)
      else
      write(6,*) '              mean       sigma   |mean|/sigma'
      call sub2_2(xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma)
      endif
      stop
      end
      subroutine sub2_2(xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),pnt(5)
      dimension sigma5(5,5,5,5,5),nixx(1441),niyx(1441),nizx(1441)
     1,niwx(1441),niux(1441)
      real mean
      zmin1=1.e+10
      negx=0
      negv=0
      do 95 iu=1,5
      pnt(5)=xyz(1,5)+(iu-1)*dx(5)
      do 94 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 93 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z2=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
      sigma5(ix,iy,iz,iw,iu)=z2
      if(z2.lt.0.0) then
      negx=negx+1
      if(negx.gt.1441) then
      write(6,*) ' *** Too many negative sigma, EXIT ***'
      call exit(1)
      endif
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
      niux(negx)=iu
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
   33 continue
   32 continue
   93 continue
   94 continue
   95 continue
      call chk(negx,nixx,niyx,nizx,niwx,niux,sigma5)
      xmin=zmin1
      xmax=-xmin
      do 99 iu=1,5
      pnt(5)=xyz(1,5)+(iu-1)*dx(5)
      do 98 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      z2=sigma5(ix,iy,iz,iw,iu)                                      
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
      write(6,1) ix,iy,iz,iw,iu,z1,z2,z4
    1 format(5i2,6e12.4)
   43 continue
   42 continue
   92 continue
   98 continue
   99 continue
c      write(6,*) ' '
c      write(6,*) ' *** Next, you have the option to input a zTarget rang
c     1e.   ***'
      write(9,*) xmin,xmax
      close(9)
      return
      end
      subroutine sub2_1(xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma
     1                 ,zmin,zmax)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),zmin(1),zmax(1),pnt(5),nizv(1441)
      dimension sigma5(5,5,5,5,5),nixx(1441),niyx(1441),nizx(1441)
     1,nixv(1441),niyv(1441),zmin5(5,5,5,5,5),zmax5(5,5,5,5,5)
     2,niwx(1441),niux(1441),niwv(1441),niuv(1441)
      real mean
      zmin1=1.e+10
      negx=0
      negv=0
      do 95 iu=1,5
      pnt(5)=xyz(1,5)+(iu-1)*dx(5)
      do 94 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 93 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z2=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
      sigma5(ix,iy,iz,iw,iu)=z2
      if(z2.lt.0.0) then
      negx=negx+1
      if(negx.gt.1441) then
      write(6,*) ' *** Too many negative sigmas, EXIT ***'
      call exit(1)
      endif
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
      niux(negx)=iu
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
      z1=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,zmin,pnt)
      z2=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,zmax,pnt)
      zmin5(ix,iy,iz,iw,iu)=z1
      zmax5(ix,iy,iz,iw,iu)=z2
      if(z2-z1.lt.0.0) then
      negv=negv+1
      if(negv.gt.1441) then
      write(6,*) ' *** Too many negative spreads, EXIT ***'
      call exit(2)
      endif
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      niuv(negv)=iu
      endif
c      sigma5(ix,iy,iz,iw)=z2
   33 continue
   32 continue
   93 continue
   94 continue
   95 continue
      call chk(negx,nixx,niyx,nizx,niwx,niux,sigma5)
      call chk(negv,nixv,niyv,nizv,niwv,niuv,zmin5)
      call chk(negv,nixv,niyv,nizv,niwv,niuv,zmax5)
      xmin=zmin1
      xmax=-xmin
      do 99 iu=1,5
      pnt(5)=xyz(1,5)+(iu-1)*dx(5)
      do 98 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      z2=sigma5(ix,iy,iz,iw,iu)                                      
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
      z6=zmin5(ix,iy,iz,iw,iu)
      z7=zmax5(ix,iy,iz,iw,iu)
      z3=z7-z6
      z5=abs(z1)/z3
      write(6,1) ix,iy,iz,iw,iu,z1,z2,z6,z7,z4,z5
    1 format(5i2,6e12.4)
   43 continue
   42 continue
   92 continue
   98 continue
   99 continue
c      write(6,*) ' '
c      write(6,*) ' *** Next, you have the option to input a zTarget rang
c     1e.   ***'
      write(9,*) xmin,xmax
      close(9)
      return
      end
