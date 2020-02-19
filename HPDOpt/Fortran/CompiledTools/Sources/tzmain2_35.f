c
c In project subdirectory :
c ifort -o tzmain.exe tzmain2_35.o xlim1.f
c
c ifort -c tzmain2_35.c
c
c Compute mean of all 3 or 5 level combos & range of mean.
      character*50 datafile
      dimension xn(5,20),ix(20)
      common/xlimc/xmax(50),xmin(50),x(50)
      call getarg(1,datafile)
      open(unit=3,file=datafile,status='old')
      rewind(3)
      read(3,*) level
      nm=level/2+1
      close(3)
      open(unit=3,file='R000z1.file',status='old')
      rewind(3)
      open(unit=2,file='ij.dat',status='old')
      rewind(2)
      read(3,*) nrv
      do 37 j=1,nrv
      read(3,*) xl,xm,xh
      call ms(j,xn,xl,xm,xh,nm,level)
   37 continue
      close(3)
      ncase=1
      do 100 j=1,nrv
      ncase=ncase*level
  100 continue
      open(unit=8,file='topt.ans')
      rewind(8)
      write(8,*) ncase
      xlow=1.e+10
      xhigh=-xlow
      do 50 i=1,ncase
      read(2,*) (ix(j),j=1,nrv)
      do 60 j=1,nrv
      jj=ix(j)
      xxn=xn(jj,j)
      x(j)=xxn
   60 continue
      call xlim1(zmean)
      if(xlow.ge.zmean) xlow=zmean
      if(xhigh.le.zmean) xhigh=zmean
      write(8,*) zmean
   50 continue
      close(8)
      open(unit=4,file='zrange.ans')
      rewind(4)
      write(4,*) xlow,xhigh
      close(4)
      stop
      end
      subroutine ms(j,xn,xl,xm,xh,nm,lv)
      dimension xn(5,1)
      xn(1,j)=xl
      xn(nm,j)=xm
      xn(lv,j)=xh
      if( lv.eq.3 ) return
      xn(2,j)=0.5*(xl+xm)
      xn(4,j)=0.5*(xh+xm)
      return
      end
