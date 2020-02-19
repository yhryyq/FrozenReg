c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort -o dmean2_35d.exe ~/opt_util/dmean2_35d.f
c 
c Compute mean for all 3 level or 5 combos and the range of mean
      character*50 datafile
      dimension xn(5,20),b1(41),c1(41),ix(20)
      call getarg(1,datafile)
      open(unit=3,file=datafile,status='old')
      rewind(3)
      read(3,*) level
      nm=level/2+1
      close(3)
      open(unit=3,file='coef_d.dat',status='old')
      rewind(3)
      open(unit=2,file='ij.dat',status='old')
      rewind(2)
      open(unit=4,file='twoc.ans')
      rewind(4)
      read(4,*) ddm2n
      close(4)
      read(3,*) nrv
      do 37 j=1,nrv
      read(3,*) xl,xm,xh
      call ms(j,xn,xl,xm,xh,nm,level)
   37 continue
      read(3,*) a
      do 38 j=1,nrv
      read(3,*) b1(j),c1(j)
   38 continue
      close(3)
      ncase=1
      do 100 j=1,nrv
      ncase=ncase*level
  100 continue
c      open(unit=8,file='ddms.ans')
      open(unit=8,file='topt.ans')
      rewind(8)
      write(8,*) ncase
      xlow=1.e+10
      xhigh=-xlow
      do 50 i=1,ncase
      read(2,*) (ix(j),j=1,nrv)
      ddm=a+ddm2n
      do 60 j=1,nrv
      jj=ix(j)
      xxn=xn(jj,j)
      sx2=xxn*xxn
      ddm=ddm+(b1(j)*xxn+c1(j)*sx2)
   60 continue
      if(xlow.ge.ddm) xlow=ddm
      if(xhigh.le.ddm) xhigh=ddm
      write(8,*) ddm
   50 continue      
      open(unit=4,file='zrange.ans')
      rewind(4)
      write(4,*) xlow,xhigh
      close(4)
      close(8)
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
