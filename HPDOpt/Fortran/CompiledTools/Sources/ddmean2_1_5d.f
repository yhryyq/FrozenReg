c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort -o ddmean2_1_5d.exe ddmean2_1_5d.o ddsub1.o
c
c ifort -c ddmean2_1_5d.f
c
c ifort -c ddsub1.f
c
c Compute mean & sigma for all 5 level combos and
c the range of mean
      dimension xn(7,20),sn(7,20),b1(41),c1(41),ix(20),it(25)
      common/xlimc/xmax(50),xmin(50),x(50)
      data it/0,25,125,625,3125,15625,78125,390625,1953125,9765625,2047,
     12625,3303,4089,4991,0,0,0,0,0,0,0,0,0,0/
      open(unit=3,file='coef_d.dat',status='old')
      rewind(3)
      open(unit=2,file='ij.dat',status='old')
      rewind(2)
      open(unit=9,file='sigma_d.dat',status='old')
      rewind(9)
      open(unit=4,file='twoc.ans')
      rewind(4)
      read(4,*) ddm2n,dds2n
      close(4)
      read(3,*) nrv
      do 37 j=1,nrv
      read(9,*) sl,sm,sh
      sn(1,j)=sl
      sn(2,j)=(sl+sm)/2.
      sn(3,j)=sm
      sn(4,j)=(sh+sm)/2.
      sn(5,j)=sh
      read(3,*) xl,xm,xh
      xn(1,j)=xl
      xn(2,j)=(xl+xm)/2.
      xn(3,j)=xm
      xn(4,j)=(xh+xm)/2.
      xn(5,j)=xh
   37 continue
      close(9)
      read(3,*) a
      do 38 j=1,nrv
      read(3,*) b1(j),c1(j)
   38 continue
      close(3)
      ncase=it(nrv)
c      open(unit=8,file='ddms.ans')
      open(unit=8,file='topt.ans')
      rewind(8)
      write(8,*) ncase
      xlow=1.e+10
      xhigh=-xlow
      do 50 i=1,ncase
      read(2,*) (ix(j),j=1,nrv)
      ddm=a+ddm2n
      dds2=dds2n
      do 60 j=1,nrv
      jj=ix(j)
      ssn=sn(jj,j)
      xxn=xn(jj,j)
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
   50 continue      
      open(unit=4,file='zrange.ans')
      rewind(4)
      write(4,*) xlow,xhigh
      close(4)
      close(8)
      stop
      end



