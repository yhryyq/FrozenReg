c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort -o ddmean2_1_3n.exe ddmean2_1_3n.o ddsub1.o 
c
c Compute mean & sigma effect on noise parameters for 3 level run
      dimension xn(20),sn(20),b1(41),c1(41)
      open(unit=3,file='coef_n.dat',status='old')
      rewind(3)
      open(unit=9,file='sigma_n.dat',status='old')
      rewind(9)
      read(3,*) nrv
      do 37 j=1,nrv
      read(9,*) sm
      sn(j)=sm
      read(3,*) xl,xm,xh
      xn(j)=xm
   37 continue
      close(9)
      do 38 j=1,nrv
      read(3,*) b1(j),c1(j)
   38 continue
      close(3)
      open(unit=8,file='twoc.ans')
      ddm=0.0
      dds2=0.0
      do 60 j=1,nrv
      ssn=sn(j)
      xxn=xn(j)
      sn2=ssn*ssn
      xn2=xxn*xxn
      sx2=sn2+xn2
      ddm=ddm+(b1(j)*xxn+c1(j)*sx2)
      bn=b1(j)
      cn=c1(j)
      call ex34(xxn,ssn,bn,cn,um3)
      dds2=dds2+um3
   60 continue
      write(8,*) ddm,dds2
      close(8)
      stop
      end



