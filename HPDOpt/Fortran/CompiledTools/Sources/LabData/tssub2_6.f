c23456789012345678902234567890323456789042345678905234567890623456789072
c ifort tssub2_6.f zfnc5.o  wrttitle.o -o tssub2_6.exe
c For 5 RV, pick solutions within specified zTarget range from 5 level run
      dimension zmean(15625),ixs(15625),iys(15625),iws(15625),zs(15625)
     1,dx(6),pnt(6),izs(15625),ius(15625),ivs(15625),xyz(5,8)
      parameter(maxv=6)
      parameter(numz=3**maxv)
      dimension zdata1(numz),zlow1(maxv),zmid1(maxv),zhigh1(maxv)
     1,zab1(maxv),zbc1(maxv),zca1(maxv)
      common/zdata11/zlow1
      common/zdata21/zmid1
      common/zdata31/zhigh1
      common/zdata41/zdata1
      common/zdata51/zab1
      common/zdata61/zbc1
      common/zdata71/zca1
      open(unit=7,file='option_l.dat',status='old')
      rewind(7)
      read(7,*) n1,n2,n3,isigv
      close(7)
      if(isigv.eq.0) then
      open(unit=9,file='R000z2.file',status='old')
      rewind(9)
      read(9,*) nvar1
         if(nvar1 .ne. 6) then
          write(6,*) '  Incompatible number of variables ! '
          stop
         endif
      do 37 j=1,nvar1
      read(9,*) zlow1(j),zmid1(j),zhigh1(j)
      zab1(j)= zlow1(j)-zmid1(j)
      zbc1(j)=zmid1(j)-zhigh1(j)
      zca1(j)= zhigh1(j)-zlow1(j)
   37 continue
      read(9,*) (zdata1(j),j=1,3**nvar1)
      close(9)
      endif
      open(unit=2,file='xlv3.dat',status='old')
      open(unit=3,file='topt.ans',status='old')
      open(unit=4,file='target.dat',status='old')
      open(unit=8,file='target2.ans')
      open(unit=9,file='zsigma2.dat')
      rewind(2)
      rewind(3)
      rewind(4)
      rewind(8)
      rewind(9)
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
      do 50 i=1,5**6
      read(3,*) zmean(i)
   50 continue
      close(3)
      i=0
      ii=0
c      write(6,*) ' Cases that meet the zTarget Range :'
c      write(6,*) ' ***************************************************'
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
    1 format(6i2)
c      if(zmean(i).lt.target1.or.zmean(i).gt.target2) go to 43
      ii=ii+1
c      write(6,22) ii,ix,iy,iw,iz,iu,iv,zmean(i)
c    2 format(i4,'  z within target range : ',6i2,e14.3)
c   22 format(1x,i5,6x,6i2,5x,e12.3)
      ixs(ii)=ix
      iys(ii)=iy
      iws(ii)=iw
      izs(ii)=iz
      ius(ii)=iu
      ivs(ii)=iv
      zsigma=0.0
      if(isigv.eq.0)
     1zsigma=zfnc6(zab1,zbc1,zca1,zhigh1,zmid1,zlow1,zdata1,pnt)
      if (zsigma.lt.0.0) zsigma=1.e-10      
      zs(ii)=zsigma
   43 continue
   42 continue
   41 continue
   40 continue
   39 continue
   38 continue
c      write(6,*) ' ***************************************************'
      write(8,*) ii
      if(ii.eq.0) go to 77
      do 88 i=1,ii
      write(8,1) ixs(i),iys(i),iws(i),izs(i),ius(i),ivs(i)
      write(9,*) zs(i)
   88 continue
   77 continue
      close(8)
      close(9)
      stop
      end
            


