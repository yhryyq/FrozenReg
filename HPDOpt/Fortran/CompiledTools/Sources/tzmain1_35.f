c
c In project subdirectory :
c ifort -o tzmain.exe tzmain1_35.o xlim1.f xlim2.f
c     
c ifort -c tzmain1_35.c   
c
c compute mean & sigma of all 3 or 5 level combos and range
c of mean. Also sort out the top 10 min. of sigma and max. of |mean|/sigma.
c23456789012345678902234567890323456789042345678905234567890623456789072
      character*50 datafile
      dimension xn(5,20),ix(10,400000),zmeans(400000)
      common/xlimc/xmax(50),xmin(50),x(50)
      dimension sigmas(400000),ratios(400000),is(400000),ir(400000)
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
c      open(unit=8,file='ddms.ans')
      open(unit=8,file='topt.ans')
      rewind(8)
      write(8,*) ncase
      xlow=1.e+10
      xhigh=-xlow
      do 50 i=1,ncase
      read(2,*) (ix(j,i),j=1,nrv)
      do 60 j=1,nrv
      jj=ix(j,i)
      xxn=xn(jj,j)
      x(j)=xxn
   60 continue
      call xlim1(zmean)
      if(xlow.ge.zmean) xlow=zmean
      if(xhigh.le.zmean) xhigh=zmean
      call xlim2(zsigma)
      zsigmas=zsigma
      if(zsigma.lt.0.0) zsigmas=1.e-10
      ratio=abs(zmean)/zsigmas
      write(8,*) zmean,zsigma
      sigmas(i)=zsigmas
      ratios(i)=ratio
      zmeans(i)=zmean
   50 continue
      close(8)
      call indexx(ncase,sigmas,is)
      call indexx(ncase,ratios,ir)
      ntt=0
      do 65 i=1,ncase
      ic=is(i)
      if(sigmas(ic).gt.1.01e-10) go to 65
      ntt=ntt+1
   65 continue
c      if(ntt.lt.15) then
c     sabina for 10
      nt=10
      if(nt.gt.ncase) nt=ncase
      open(unit=4,file='zrange.ans')
      rewind(4)
      write(4,*) xlow,xhigh
      close(4)
      open(unit=4,file='zmaxmin.ans')
      rewind(4)
      write(4,*) ' ' 
      write(4,*) ' The NO zTarget solutions are (there are 3 sets) :'
      write(4,*) ' '
      write(4,*) nt,' ordered solutions for small sigma'
      write(4,*) ' ****************************************************'
   55 continue
      write(4,*) ' case#   mean       sigma  |mean|/sigma    levels'
      do 52 i=1,nt
      ic=is(i)
      write(4,2) i,zmeans(ic),sigmas(ic),ratios(ic),(ix(j,ic),j=1,nrv)
    2 format(i5,1h ,3e11.3,4h    ,11i3)
   52 continue
      write(4,*) ' ****************************************************'
      write(4,*) ' '
      write(4,*) nt,' ordered solutions for large |mean|/sigma'
      write(4,*) ' ****************************************************'
      write(4,*) ' case#   mean       sigma  |mean|/sigma    levels'
      do 53 i=1,nt
      ii=ncase+1-i
      ic=ir(ii)
      write(4,2) i,zmeans(ic),sigmas(ic),ratios(ic),(ix(j,ic),j=1,nrv)
   53 continue
   59 continue
      write(4,*) ' ****************************************************'
      close(4)
      stop
      end
      subroutine indexx(n,arrin,index)
      dimension arrin(1),index(1)
      do 11 j=1,n
      index(j)=j
   11 continue
      if(n.eq.1) return
      l=n/2+1
      ir=n
   10 continue
       if(l.gt.1) then
         l=l-1
         indext=index(l)
         q=arrin(indext)
       else
         indext=index(ir)
         q=arrin(indext)
         index(ir)=index(1)
         ir=ir-1
         if(ir.eq.1) then
           index(1)=indext
           return
         endif
       endif
       i=l
       j=l+l
   20  if(j.le.ir) then
         if(j.lt.ir) then
           if(arrin(index(j)).lt.arrin(index(j+1))) j=j+1
         endif
         if(q.lt.arrin(index(J))) then
           index(I)=index(j)
           i=j
           j=j+j
         else
           j=ir+1
         endif
         go to 20
         endif
         index(i)=indext
      go to 10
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
