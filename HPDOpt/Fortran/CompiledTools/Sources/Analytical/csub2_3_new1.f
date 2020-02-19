c23456789012345678902234567890323456789042345678905234567890623456789072
c  ifort csub2_3_new1.f zfnc3.o csub2s.o chk3.o -o csub2_3.exe
c For 3 RV, computing 3 level analysis and then 5 level solution &
c range of mean
      dimension xyz(5,8)
     1,value(27),dx(3),mean(27),sigma(27),spread(27),value2(27)
     2,zab(3),zbc(3),zca(3),zlow(3),zmid(3),zhigh(3)
     3,zmin(27),zmax(27)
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
      write(6,*) '          mean       sigma   |mean|/sigma'
      call sub2_2(xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma)
      endif
      stop
      end
      subroutine sub2_2(xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1)
      dimension pnt(3),sigma5(5,5,5),nixx(49),niyx(49),nizx(49)
      real mean
      zmin1=1.e+10
      negx=0
      negv=0
      do 93 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z2=zfnc3(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
      sigma5(ix,iy,iz)=z2
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      endif
   33 continue
   32 continue
   93 continue
      call chk(negx,nixx,niyx,nizx,sigma5)
      xmin=zmin1
      xmax=-xmin
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc3(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      z2=sigma5(ix,iy,iz)
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
      write(6,1) ix,iy,iz,z1,z2,z4
    1 format(3i2,5e12.4)
   43 continue
   42 continue
   92 continue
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
     1,zlow(1),sigma(1),mean(1),zmin(1),zmax(1)
      dimension pnt(3),sigma5(5,5,5),nixx(49),niyx(49),nizx(49)
     1,nixv(49),niyv(49),nizv(49),zmin5(5,5,5),zmax5(5,5,5)
      real mean
      zmin1=1.e+10
      negx=0
      negv=0
      do 93 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z2=zfnc3(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
      sigma5(ix,iy,iz)=z2
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      endif
      z1=zfnc3(zab,zbc,zca,zhigh,zmid,zlow,zmin,pnt)
      z2=zfnc3(zab,zbc,zca,zhigh,zmid,zlow,zmax,pnt)
      zmin5(ix,iy,iz)=z1
      zmax5(ix,iy,iz)=z2
      if(z2-z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      endif
   33 continue
   32 continue
   93 continue
      call chk(negx,nixx,niyx,nizx,sigma5)
      call chk(negv,nixv,niyv,nizv,zmin5)
      call chk(negv,nixv,niyv,nizv,zmax5)
      xmin=zmin1
      xmax=-xmin
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc3(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      z2=sigma5(ix,iy,iz)
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
      z6=zmin5(ix,iy,iz)
      z7=zmax5(ix,iy,iz)
      z3=z7-z6
      z5=abs(z1)/z3
      write(6,1) ix,iy,iz,z1,z2,z6,z7,z4,z5
    1 format(3i2,6e12.4)
   43 continue
   42 continue
   92 continue
c      write(6,*) ' '
c      write(6,*) ' *** Next, you have the option to input a zTarget rang
c     1e.   ***'
      write(9,*) xmin,xmax
      close(9)
      return
      end
