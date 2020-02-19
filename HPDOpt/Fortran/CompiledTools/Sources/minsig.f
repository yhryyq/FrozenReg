c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort -o minsig.exe minsig.o xlim1.f xlim2.f
c     
c ifort -c minsig.f                
c
c Compute the value of Design variables with exact minimum sigma and its
c mean & sigma
      dimension xl(20),xm(20),xh(20),b1(41),c1(41),z(41)
      common/xlimc/xmax(50),xmin(50),x(50)
      open(unit=9,file='R000z2.file',status='old')
      rewind(9)
      read(9,*) nrv
      do 37 j=1,nrv
      read(9,*) xl(j),xm(j),xh(j)
   37 continue
      n2=nrv+nrv+1
      read(9,*) (z(j),j=1,n2)
      close(9)
      open(unit=8,file='Coef2.file',status='old')
      rewind(8)
      read(8,*) a
      do 38 j=1,nrv
      read(8,*) b1(j),c1(j)
   38 continue
      close(8)
      call minsig(nrv,xl,xm,xh,a,b1,c1,z,x)
      open(unit=8,file='minsig.ans')
      rewind(8)
      write(8,*) ' '
      write(8,*) ' Exact minimum sigma within the N-dim continuum is at 
     1the Design variable values of'
      write(8,1) (x(j),j=1,nrv)
      call xlim1(zmean)
      call xlim2(zsigma)
c      if (zsigma.lt.0.0) zsigma=0.0
      write(8,*) ' At this Design Point, z = ',zmean,', sigma = ',zsigma
      write(8,*) '*****************************************************'
    1 format(5g)
      stop
      end
      subroutine minsig(nrv,xl,xm,xh,a,b1,c1,z,x)
      dimension xl(1),xm(1),xh(1),b1(1),c1(1),x(1),xs(20),z(1),zs(20)
      do 10 i=1,nrv
      x(i)=-0.5*b1(i)/c1(i)
   10 continue
cc      write(6,*) ' min x : ',(x(i),i=1,nrv)
      do 20 i=1,nrv
      if(x(i).lt.xl(i)) x(i)=xl(i)
      if(x(i).gt.xh(i)) x(i)=xh(i)
c      x(i)=amin1(xl(i),xm(i),xh(i),x(i))
   20 continue
      do 30 i = 1,nrv
      do 40 j = 1,nrv
      xs(j)=xm(j)
   40 continue
      xs(i)=x(i)
      zz = a
      do 50 j=1,nrv
      zz=zz+(b1(j)+c1(j)*xs(j))*xs(j)
   50 continue
      zs(i)=zz
   30 continue
c      write(6,*) ' zs = ',(zs(i),i=1,nrv)
      do 60 i=1,nrv
      ii=i+i
cc      write(6,*) ' zs = ',zs(i)
cc      write(6,*) ' zl,zm,zh =',z(ii),z(1),z(ii+1)
      if(zs(i).gt.z(ii)) then
      x(i)=xl(i)
      zs(i)=z(ii)
      endif
      if(zs(i).gt.z(ii+1)) then
      x(i)=xh(i)
      zs(i)=z(ii+1)
      endif
      if(zs(i).gt.z(1)) then
      x(i)=xm(i)
      zs(i)=z(1)
      endif
   60 continue      
      return
      end
