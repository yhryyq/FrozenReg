c23456789012345678902234567890323456789042345678905234567890623456789072
c  ifort csub2_6_new1.f ~/opt1z/zfnc6.o csub2s.o chk6.o -o csub2_6.exe
c For 5 RV, computing 3 level analysis and then 5 level solution &
c range of mean
      dimension xyz(5,8)
     1,value(729),dx(6),mean(729),sigma(729)
     2,zab(6),zbc(6),zca(6),zlow(6),zmid(6),zhigh(6)
     3,spread(729),value2(729)
     5,zmin(729),zmax(729)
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
      write(6,*) '              mean       sigma      spread   |mean|/si
     1gma |mean|/spread'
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
     1,zlow(1),sigma(1),mean(1),pnt(6)
      dimension sigma5(5,5,5,5,5,5),nixx(6500),niyx(6500),nizx(6500)
     1,niwx(6500),niux(6500),nivx(6500)
      real mean
      zmin1=1.e+10
      negx=0
      negv=0
      do 96 iv =1,5
      pnt(6)=xyz(1,6)+(iv-1)*dx(6)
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
      z2=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
      sigma5(ix,iy,iz,iw,iu,iv)=z2
      if(z2.lt.0.0) then
      negx=negx+1
      if(negx.gt.6500) then
      write(6,*) ' *** Too many negative sigmas, EXIT ***'
      call exit(1)
      endif
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
      niux(negx)=iu
      nivx(negx)=iv
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
   33 continue
   32 continue
   93 continue
   94 continue
   95 continue
   96 continue
      call chk(negx,nixx,niyx,nizx,niwx,niux,nivx,sigma5)
      xmin=zmin1
      xmax=-xmin
      do 97 iv=1,5
      pnt(6)=xyz(1,6)+(iv-1)*dx(6)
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
      z1=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      z2=sigma5(ix,iy,iz,iw,iu,iv)                                      
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
      write(6,1) ix,iy,iz,iw,iu,iv,z1,z2,z4
    1 format(6i2,6e12.4)
   43 continue
   42 continue
   92 continue
   98 continue
   99 continue
   97 continue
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
     1,zlow(1),sigma(1),mean(1),zmin(1),zmax(1),pnt(6),nizv(6500)
      dimension sigma5(5,5,5,5,5,5),nixx(6500),niyx(6500),nizx(6500)
     1,nixv(6500),niyv(6500),zmin5(5,5,5,5,5,5),zmax5(5,5,5,5,5,5)
     2,niwx(6500),niux(6500),niwv(6500),niuv(6500),nivx(6500)
     3,nivv(6500)
      real mean
      zmin1=1.e+10
      negx=0
      negv=0
      do 96 iv =1,5
      pnt(6)=xyz(1,6)+(iv-1)*dx(6)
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
      z2=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
      sigma5(ix,iy,iz,iw,iu,iv)=z2
      if(z2.lt.0.0) then
      negx=negx+1
      if(negx.gt.6500) then
      write(6,*) ' *** Too many negative sigma, EXIT ***'
      call exit(1)
      endif
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
      niux(negx)=iu
      nivx(negx)=iv
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
      z1=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,zmin,pnt)
      z2=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,zmax,pnt)
      zmin5(ix,iy,iz,iw,iu,iv)=z1
      zmax5(ix,iy,iz,iw,iu,iv)=z2
      if(z2-z1.lt.0.0) then
      negv=negv+1
      if(negv.gt.6500) then
      write(6,*) ' *** Too many negative spreads, EXIT ***'
      call exit(2)
      endif
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      niuv(negv)=iu
      nivv(negv)=iv
      endif
c      sigma5(ix,iy,iz,iw)=z2
   33 continue
   32 continue
   93 continue
   94 continue
   95 continue
   96 continue
      call chk(negx,nixx,niyx,nizx,niwx,niux,nivx,sigma5)
      call chk(negv,nixv,niyv,nizv,niwv,niuv,nivv,zmin5)
      call chk(negv,nixv,niyv,nizv,niwv,niuv,nivv,zmax5)
      xmin=zmin1
      xmax=-xmin
      do 97 iv=1,5
      pnt(6)=xyz(1,6)+(iv-1)*dx(6)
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
      z1=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      z2=sigma5(ix,iy,iz,iw,iu,iv)                                      
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
      z6=zmin5(ix,iy,iz,iw,iu,iv)
      z7=zmax5(ix,iy,iz,iw,iu,iv)
      z3=z7-z6
      z5=abs(z1)/z3
      write(6,1) ix,iy,iz,iw,iu,iv,z1,z2,z6,z7,z4,z5
    1 format(6i2,6e12.4)
   43 continue
   42 continue
   92 continue
   98 continue
   99 continue
   97 continue
c      write(6,*) ' '
c      write(6,*) ' *** Next, you have the option to input a zTarget rang
c     1e.   ***'
      write(9,*) xmin,xmax
      close(9)
      return
      end
