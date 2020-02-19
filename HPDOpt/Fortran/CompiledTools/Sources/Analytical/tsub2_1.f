c2345678901234567890223456789032456789042345678905234567890623456789072
c ifort tsub2_1.f wrttitle.o -o tsub2_1.exe
c For 2 RV, pick solutions within specified zTarget range from 5 level run
      dimension zmean(25),ixs(25),zs(25),xyz(5,8)
     1,dx(1),pnt(1)  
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
      do 50 i=1,5
      read(3,*) zmean(i)
c      write(6,*) zmean(i)
   50 continue
      close(3)
      i=0
      ii=0
c      write(6,*) ' ***************************************************'
c     write(6,*) ' case#       z     level'
c      write(6,*) ' ***************************************************'
      write(6,*) ' ***************************************************'
      call wrttitle(1,0,6)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      i=i+1
c      write(6,1) ix,iw,zmean(i)
    1 format(2i2)
      if(zmean(i).lt.target1.or.zmean(i).gt.target2) go to 43
      ii=ii+1
c     write(6,2) ii,zmean(i),blanks,ix
c   2 format(i4, i2,e14.3)
c   2 format(i4,e14.3,a2,i2)
      write(6,22) ii, ix, zmean(i)
   22 format(1x,i5,6x,i2,5x,e12.3)
      ixs(ii)=ix
      zs(ii)=zmean(i)
c      write(8,1) ix,iw,zmean(i)
   43 continue
      write(6,*) ' ***************************************************'
      write(8,*) ii
      if(ii.eq.0) go to 77
      do 88 i=1,ii
      write(8,1) ixs(i)
   88 continue
   77 continue
      close(8)
      stop
      end
            
