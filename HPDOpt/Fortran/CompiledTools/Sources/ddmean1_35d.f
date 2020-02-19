c23456789012345678902234567890323456789042345678905234567890623456789072
c f77 -o ddmean1_35d.exe ddmean1_35d.f ddsub1.o
c Compute mean & sigma from 3 or 5 level run for cases within specified 
c zTarget range.
      character*50 datafile
      dimension xn(5,20),sn(5,20),b1(41),c1(41),ix(20)
      call getarg(1,datafile)
      open(unit=3,file=datafile,status='old')
      rewind(3)
      read(3,*) level
      nm=level/2+1
      close(3)
      open(unit=3,file='coef_d.dat',status='old')
      rewind(3)
      open(unit=2,file='target.ans',status='old')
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
      read(3,*) xl,xm,xh
      call ms(j,sn,xn,sl,sm,sh,xl,xm,xh,nm,level)
   37 continue
      close(9)
      read(3,*) a
      do 38 j=1,nrv
      read(3,*) b1(j),c1(j)
   38 continue
      close(3)
      open(unit=8,file='ddms.ans')
      rewind(8)
      read(2,*) ncase
      write(8,*) ncase
      do 50 i=1,ncase
      read(2,*) zm,(ix(j),j=1,nrv)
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
      dds2=dds2+um3
   60 continue
c      write(6,*) ' dds2= ',dds2
      dds=sqrt(dds2)
      write(8,*) ddm,dds
   50 continue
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
