c23456789012345678902234567890323456789042345678905234567890623456789072
c ifort -o ddmean2_35.exe ddmean2_35.o ddsub1.o xlim2.f
c ifort -c ddmean2_35.f
c ifort -c ddsub1.f
c      ( see file "compiles1_35.s" for detail )      (opt1z)
c Compute mean & sigma for all 3 or 5 level combos and
c the range of mean
      character*50 datafile
      dimension xn(5,20),sn(5,20),b1(41),c1(41),ix(20)
      common/xlimc/xmax(50),xmin(50),x(50)
      call getarg(1,datafile)
      open(unit=3,file=datafile,status='old')
      rewind(3)
      read(3,*) level
      nm=level/2+1
      close(3)
      open(unit=4,file='option_l.dat',status='old')
      rewind(4)
      read(4,*) n1,n2,optdd,optmm
      close(4)
      open(unit=3,file='R000z1.file',status='old')
      rewind(3)
      open(unit=2,file='ij.dat',status='old')
      rewind(2)
      open(unit=9,file='sigma3.dat',status='old')
      rewind(9)
      if(optmm.eq.0) then
      open(unit=4,file='zsigma.dat')
      rewind(4)
      endif
      read(3,*) nrv
      do 37 j=1,nrv
      read(9,*) sl,sm,sh
      read(3,*) xl,xm,xh
      call ms(j,sn,xn,sl,sm,sh,xl,xm,xh,nm,level)
   37 continue
      close(3)
      close(9)
      open(unit=8,file='Coef1.file',status='old')
      rewind(8)
      read(8,*) a
      do 38 j=1,nrv
      read(8,*) b1(j),c1(j)
   38 continue
      close(8)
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
      ddm=a
      dds2=0.0
      do 60 j=1,nrv
      jj=ix(j)
      ssn=sn(jj,j)
      xxn=xn(jj,j)
      x(j)=xxn
      sn2=ssn*ssn
      xn2=xxn*xxn
      sx2=sn2+xn2
      ddm=ddm+(b1(j)*xxn+c1(j)*sx2)
      bn=b1(j)
      cn=c1(j)
      call ex34(xxn,ssn,bn,cn,um3)
c      write(6,*) jj,xxn,ssn,bn,cn,um3
      dds2=dds2+um3
   60 continue
      if(xlow.ge.ddm) xlow=ddm
      if(xhigh.le.ddm) xhigh=ddm
c      write(6,*) ' dds2= ',dds2
      dds=sqrt(dds2)
      write(8,*) ddm,dds
      if(optmm.eq.0) then
      call xlim2(sigma)
      write(4,*) sigma
      endif
   50 continue      
      if(optmm.eq.0) close(4)
      open(unit=4,file='zrange.ans')
      rewind(4)
      write(4,*) xlow,xhigh
      close(4)
      close(8)
      stop
      end
      subroutine ms(j,sn,xn,sl,sm,sh,xl,xm,xh,nm,lv)
      dimension sn(5,1),xn(5,1)
      sn(1,j)=sl
      sn(nm,j)=sm
      sn(lv,j)=sh
      xn(1,j)=xl
      xn(nm,j)=xm
      xn(lv,j)=xh
      if( lv.eq.3 ) return
      sn(2,j)=0.5*(sl+sm)
      sn(4,j)=0.5*(sh+sm)
      xn(2,j)=0.5*(xl+xm)
      xn(4,j)=0.5*(xh+xm)
      return
      end
