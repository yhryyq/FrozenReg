c2345678901234567890223456789032456789042345678905234567890623456789072
c ifort tsub2_6.f -o tsub2_6.exe
c For 6 RV, pick solutions within specified zTarget range from 5 level run
      dimension zmean(15625),ixs(15625),iys(15625),iws(15625),zs(15625)
     1,dx(6),pnt(6),izs(15625),ius(15625),xyz(6,8),ivs(15625)
      open(unit=2,file='xlv3.dat',status='old')
      open(unit=3,file='topt.ans',status='old')
      open(unit=4,file='target.dat',status='old')
      open(unit=8,file='target.ans')
      rewind(2)
      rewind(3)
      rewind(4)
      rewind(8)
      nv=1
    6 continue
      read(2,*,end=5) xyz(1,nv),dummy,xyz(2,nv)
      dx(nv)=0.25*(xyz(2,nv)-xyz(1,nv))
      nv=nv+1
      go to 6
    5 continue
      close(2)
      nv=nv-1
      read(4,*) target,offset
      close(4)
      target1=target-offset
      target2=target+offset
c      write(6,*) ' zmean'
      do 50 i=1,5**6
      read(3,*) zmean(i)
c      write(6,*) zmean(i)
   50 continue
      close(3)
      i=0
      ii=0
c      write(6,*) ' ***************************************************'
c      write(6,*) ' ***************************************************'
c      write(6,*) ' case#       z     level'
      write(6,*) ' ***************************************************'
      call wrttitle(6,0,6)
      do 38 iv=1,5
      pnt(6)=xyz(1,6)+(iv-1)*dx(6)
      do 39 iu=1,5
      pnt(5)=xyz(1,5)+(iu-1)*dx(5)
      do 40 iz=1,5
      pnt(4)=xyz(1,4)+(iz-1)*dx(4)
      do 41 iw=1,5
      pnt(3)=xyz(1,3)+(iw-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      i=i+1
c      write(6,1) ix,iy,iw,zmean(i)
    1 format(5i2)
      if(zmean(i).lt.target1.or.zmean(i).gt.target2) go to 43
      ii=ii+1
c      write(6,2) ii,zmean(i),blanks,ix,iy,iw,iz,iu,iv
c    2 format(i4,e14.3,a2,6i2)
      write(6,22) ii,ix,iy,iw,iz,iu,iv,zmean(i)
c    2 format(i4,'  z within target range : ',6i2,e14.3)
   22 format(1x,i5,6x,6i2,5x,e12.3)
      ixs(ii)=ix
      iys(ii)=iy
      iws(ii)=iw
      izs(ii)=iz
      ius(ii)=iu
      ivs(ii)=iv
      zs(ii)=zmean(i)
c      write(8,1) ix,iy,iw,zmean(i)
   43 continue
   42 continue
   41 continue
   40 continue
   39 continue
   38 continue
      write(6,*) ' ***************************************************'
      write(8,*) ii
      if(ii.eq.0) go to 77
c      call check(ii,ixs)
c      call check(ii,iys)
c      call check(ii,iws)
      do 88 i=1,ii
      write(8,1) ixs(i),iys(i),iws(i),izs(i),ius(i),ivs(i)
   88 continue
   77 continue
      close(8)
      stop
      end
            


