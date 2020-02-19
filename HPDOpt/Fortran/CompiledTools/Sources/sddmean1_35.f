c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort -o sddmean1_35.exe sddmean1_35.f ddsub1.o
c
c Compute mean & sigma for all cases 
c for 3 or 5 level.
      character*50 datafile
      dimension xn(5,20),sn(5,20),b1(41),c1(41),ix(20)
      call getarg(1,datafile)
      open(unit=3,file=datafile,status='old')
      rewind(3)
      read(3,*) level
      nm=level/2+1
      close(3)
      open(unit=3,file='R000z1.file',status='old')
      rewind(3)
c      open(unit=2,file='target.ans',status='old')
c     change from target.ans to have all cases for zm, not just those that met the target range
c     used for cc lab with target
      open(unit=2,file='topt.ans',status='old')
      rewind(2)
      open(unit=4,file='ij.dat',status='old')
      rewind(4)
      open(unit=9,file='sigma3.dat',status='old')
      rewind(9)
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
c     change to sddms.ans to have all cases for the level
      open(unit=8,file='sddms.ans')
      rewind(8)
      read(2,*) ncase
      write(8,*) ncase
      do 50 i=1,ncase
      read(2,*) zm
      read(4,*) (ix(j),j=1,nrv)
      ddm=a
      dds2=0.0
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
      if( lv.eq.3 ) go to 1
      sn(2,j)=0.5*(sl+sm)
      sn(4,j)=0.5*(sh+sm)
      xn(2,j)=0.5*(xl+xm)
      xn(4,j)=0.5*(xh+xm)
    1 continue
      return
      end
