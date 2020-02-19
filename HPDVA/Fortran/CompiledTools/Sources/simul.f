C Use Monte Carlo to simulate data for Pearson System fit:
c  simul.f : monticarlo simulation
C The basic set up is just like the other UMDFL elements' source codes:
	character*50 datatmp,datafile,dataout,empfile,denfile,rsltfile
        character*50 varfile,filename(50)
        character*4 nch(5)
        character*7 var(50),id1(50)
c       dimension um(5),cfx(201),epss(3),xval(201),gval(201),kdata(3)
        dimension um(5),cfx(4001),epss(3),xval(4001),gval(4001),kdata(3)
        dimension xxmin(50),xxmax(50),xxr(50)
	common /b1/ xm(50), sgx(50) 
	common /b2/ int(50),ep(50),iy(50)
	common /b3/ np,l,nn,nn1
        common /b5/fv(4001,50)
	common /b6/ ddx(50),del(50),dx(50)
        common /b9/ gx(4001)
	common /b10/ xl(50),xr(50)
        common /b11/id
	common /xlimc/ xmax(50), xmin(50), x(50)
c       dimension cntrb(50),idn(50),sen(50),spdj(50)
        external zzp
        data epss/.00135,.000233,.0000317/
        data nch/'Norm','Unif','Expo','Data','Func'/
        call getarg(1,datatmp)
        call getarg(2,varfile)
        open(10,file='simul.dat')
        rewind(10)
        open(8,file=datatmp,status='old')
        rewind(8)
c       read(8,*) datafile,dataout,empfile,denfile,rsltfile,in,nrv,njc,nout,l
c       read(8,*) datafile,dataout,empfile,denfile,rsltfile,in,nrv,njc,l
        read(8,311) datafile
        read(8,311) dataout
        read(8,311) empfile
        read(8,311) denfile
        read(8,311) rsltfile
C ktry is the # of simulation:
        read(8,*) in,nrv,njc,l,ktry
  311 format(a50)
        read(8,*) int(1)
        close(8)
        if ( nrv.gt.50 ) call exit()
        open(8,file=varfile,status='old')
        rewind(8)
        do 44 i=1,nrv
        read(8,*) var(i)
   44 continue
       close(8)
        open(8,file=empfile,status='old')
        rewind(8)
        read(8,*) (filename(j),j=1,nrv)
        close(8)
c       write(6,*) (filename(j),j=1,nrv)
c     if(in.eq.7) then
        open(7,file=datafile,status='old')
c     else
c       open(7,file=datafile,status='new')
c       iout=7
c     endif
      rewind(7)
	open(9,file='tmp.out')
c       write(6,*) ' nrv =',nrv
      open(11,file=dataout)
      rewind(11)
      write(11,*) ' '
      write(11,*) '     RV              Mean(or Xmin)   Sigma(or Xmax)  
     1 Type'
      write(11,*) ' ----------------------------------------------------
     1-----'
      in=7
      read(in,*) kopt
      do 322 j=1,nrv
      read(in,*) iy(j),xm(j),sgx(j),id1(j)
      ityp=iy(j)
      if(j.le.9) write(11,27) j,var(j),xm(j),sgx(j),nch(ityp)
      if(j.gt.9) write(11,31) j,var(j),xm(j),sgx(j),nch(ityp)
  322 continue
   27 format('  x0',i1,' = ',a8,2e18.7,a6)
   31 format('  x',i2,' = ',a8,2e18.7,a6)
      write(11,*) ' '
      close(11)
   61 continue
110	format(/' input:xm(1),sgx(1),--xm(',i2,'),sgx(',i2,')',/)
102	format(6e13.5)
c       write(6,*) ' input:n of limit n*sgm or F(z)'
c       read(in,*) eps
   62 continue
c     write(6,*) ' Enter OPTION CODE for desired range of resulting vari
c    1ability :'
c     write(6,*) '       i.e., EQUIVALENT TO spread of n sigma:'
c     write(6,*) '       1 -- 6 sigma,  2 -- 7 sigma,  3 -- 8 sigma'
c     write(6,*) ' ( 6,7 or 8 sigma spread means respectively reject rate 
c    1e of'
c     write(6,*) '  2700, 465, or 64 per million. )'
c       read(in,*,err=62) kopt
        eps=epss(kopt)
        aa=kopt+5
        a=8.0
c       write(6,*) ' integration interval =',int(1),'  F(z) invasting ='
c    1 ,eps
   63 continue
111	format(' type 1 if Norm;2 Unif;3 Expo;4 Empirical for RVs ')
c     write(6,*) ' Enter distribution types for each input random variab
c    1le:'
c     write(6,*) '      1 -- normal,  2 -- uniform,  3 -- exponential,  4 -
c    14 -- empirical ( an array )'
c       write(6,*) ' input: l ----- # of integration points'
c       read(5,*) l
c       l=29
        l=999
c       write(6,*) ' l =',l
c       write(9,*) ' l =',l
c     if(in.eq.5) then
c       write(iout,*) (xm(j),sgx(j),j=1,nrv)
c       write(iout,*) kopt
c       write(iout,*) (iy(j),j=1,nrv)
c       write(iout,*) l
c     else
c     endif
      close(7)
        nout=l-1
	ln = l - 1
        np=4
        nn=(l-1)*np
        nn1=nn+1
	do 3 j = 1,nrv
	    if (iy(j) .eq. 1) then
		xa = .70711/sgx(j)
		ep(j) = .00147 * sgx(j)
		asgx = a * sgx(j)
		xmin(j) = xm(j) - asgx / 2.0
		xmax(j) = xmin(j) + asgx
                ddx(j)=asgx/nn
                xn=xmin(j)
C Create the cum density array:
      do 701 k=1,nn1
                ub=(xn-xm(j))/sgx(j)
                call ndtr(ub,cfx(k),db)
                xn=xn+ddx(j)
  701 continue
	    elseif (iy(j) .eq. 2) then
c           xmin(j)=0.5*(2.*xm(j)-3.4641*sgx(j))
c           xmax(j)=0.5*(2.*xm(j)+3.4641*sgx(j))
c xl=xm(j),      xr=sgx(j)
            xmin(j)=xm(j)
            xmax(j)=sgx(j)
            xm(j)=0.5*(xmax(j)+xmin(j))
            sgx(j)=(xmax(j)-xmin(j))/3.4641
		asgx = xmax(j) - xmin(j)
		ep(j) = .000245 * asgx
	    elseif (iy(j) .eq. 3) then
c               xmin(j) = 0.0
c               xmax(j) = 10.0*xm(j)
c               asgx = xmax(j) - xmin(j)
c               sgx(j) = xm(j)
                xmin(j) = xm(j) - sgx(j)
                xmax(j) = xm(j) + 5.61*sgx(j)
                asgx = xmax(j) - xmin(j)
c               xm(j) = sgx(j)
		ep(j) = .000147 * asgx
                ddx(j)=asgx/nn
                xn=xmin(j)
C Create the cum density array:
      do 703 k=1,nn1
            ub=xn-xmin(j)
            cfx(k)=1.-exp(-ub/sgx(j))
            xn=xn+ddx(j)
  703 continue    
            elseif (iy(j) .le. 5) then
            open(8,file=filename(j),status='old')
            rewind(8)
            read(8,*) spread,xmin(j),xmax(j),nout1
        do 7 k=1,nout1
        read(8,*) xval(k),gval(k)
    7 continue
            close(8)
            asgx=xmax(j)-xmin(j)
            dx4=asgx/nn
        y=xmin(j)
        do 9 k=1,nn1
        if (y .gt. xval(nout1)) y=xval(nout1)
        call polint(xval,gval,nout1,y,deny,deltay)
        gx(k)=deny
        y=y+dx4
    9 continue
c     call add(nout1,nn1,xmin(j),xmax(j),xval,gval,dx4,gx)
      call qsf(dx4,gx,cfx,nn1)
      aeps=1.-(eps+eps)
      if(abs(cfx(nn1)-aeps).gt.0.001) then
c     write(6,*) ' area = ',cfx(nn1)
      do 46 k=1,nn1
      gx(k)=aeps/cfx(nn1)*gx(k)
      cfx(k)=cfx(k)/cfx(nn1)
   46 continue
      endif
      call moment(xmin(j),dx4,nn1,gx,um,1)
      xm(j)=um(1)
c           xm(j)=0.5*(xmax(j)+xmin(j))
            sgx(j)=asgx/spread
            ep(j)=0.000147*asgx
c           l=nout1
c           ln=l-1
	    else
		write(6,'(a)') ' un-spec distr'
		stop
	    endif
	    xl(j) = xmin(j)
	    xr(j) = xmax(j)
	    dx(j) = asgx / ln
            ddx(j)=asgx/nn
            del(j)=0.5*ddx(j)
c           write(6,*) xmin(j),xmax(j),xm(j),sgx(j),iy(j)
c           write(6,*) ' '
c           write(6,303) (cfx(k),k=1,nn1)
c           write(6,*) ' -xmin/xm=',-xmin(j)/xm(j)
  303 format(5e12.5)
c           write(6,*) ' '
C Save the individual cum density array (except unif distrib) into a 2-dim array:
       do 705 k=1,nn1
            fv(k,j)=cfx(k)
  705 continue
ccc      write(6,*) ' xmin,xmax=',xmin(j),xmax(j)
3	continue
        do 201 j=1,nrv
        x(j)=xmin(j)
  201 continue
c    form cantilever beam problem
c     x(1)=xmax(1)
        call xlim1(zmax)
        do 202 j=1,nrv
        x(j)=xmax(j)
  202 continue
c for cantilever beam problem
c     x(1)=xmin(1)
ccc        call xlim1(zmin)
ccc        write(6,*) ' zmin,zmax=',zmin,zmax
c       write(6,*) ' '
c      write(6,*) ' Total samples =',ktry
c       write(6,*) ' Simulated results: Monte Carlo'
C Use time to be the random number generator:
      call itime(kdata)
      ic=kdata(3)+60*(kdata(2)+60*kdata(1))
      zmin=+1.e+10
      zmax=-zmin
      do 97 j=1,nrv
      xxmin(j)=zmin
      xxmax(j)=zmax
   97 continue
C Create random selections:
      do 15 k=1,ktry
C First create a random number:
      call mrand(xxr,nrv,ic)
c     write(6,303) (xxr(j),j=1,nrv)
c     write(6,*) ' '      
        do 2 j=1,nrv
        if(iy(j).eq.2) then
C then, for unif distrib, select an x value:
        x(j)=xmin(j)+xxr(j)*(xmax(j)-xmin(j))
        else
C for other type of distrib:
        call one(j,xmin,ddx,xxr,nn1,x)
c       write(6,*) ' x = ',x
        endif
C To get the simulated maximum & minimum for each RV:
       if(xxmax(j).lt.x(j)) xxmax(j)=x(j)
       if(xxmin(j).gt.x(j)) xxmin(j)=x(j)
    2 continue
c       write(6,303) (x(j),j=1,nrv)
c       write(6,*) ' '
C Calculate the corresponding z value:
        call xlim1(zsave)
c       write(6,*) ' zsave = ',zsave
C Determine zmax & zmin:
        if(zmax.lt.zsave) zmax=zsave
        if(zmin.gt.zsave) zmin=zsave
C Write the simulated z values to a data file:
        write(10,*) zsave
c       write(6,*) zsave
   15 continue
c     write(6,*) ' zmin,zmax=',zmin,zmax
ccc      write(6,*) ' xmin=',(xxmin(j),j=1,nrv)
ccc      write(6,*) ' xmax=',(xxmax(j),j=1,nrv)
        close(10)
	stop
	end
c **************
      SUBROUTINE NDTR(X,P,D)
      AX=ABS(X)
	if (ax .gt. 6.0) then
	    if (x .gt. 0.0) then
		p = 1.0
	    else
		p = 0.0
	    endif
	    return
	endif
      T=1.0/(1.0+.2316419*AX)
      D=0.3989423*EXP(-X*X/2.0)
      P = 1.0 - D*T*((((1.330274*T - 1.821256)*T + 1.781478)*T -
     1  0.3565638)*T + 0.3193815)
      IF(X)1,2,2
    1 P=1.0-P
    2 RETURN
      END
c ****************
c  subroutine polint to do  n-1 polinomial interpolation
      SUBROUTINE POLINT(XA,YA,N,X,Y,DY)
      DIMENSION XA(1),YA(1)
	if (x .lt. xa(1) .or. x .gt. xa(n)) then
	  y = 0.0
	else
	  i = 1
5	  if (x .le. xa(i)) then
	    ns = i
	  else
	    i = i + 1
	    goto 5
	  endif
	  if (x .eq. xa(ns)) then
	    y = ya(ns)
	  else
	    y = ya(ns-1)+(x-xa(ns-1))*(ya(ns)-ya(ns-1))/(xa(ns)-xa(ns-1))
	  endif
	endif
      RETURN
      END
      subroutine moment(zmin,dz,n,f,um,id)
      dimension zz(4001),tmp2(4001),tmp3(4001),tmp4(4001),f(1),um(1)
      n1=n-1
c     write(6,*) ' density function'
c     write(6,*) (f(i),i=1,n)
      z=zmin
      do 1 i=1,n
      tmp2(i)=z*f(i)
c      write(6,*) ' z = ',z,'  z*f(z) = ',tmp2(i)
      z=z+dz
    1 continue
      call qsf(dz,tmp2,zz,n)
c     write(6,*) (zz(i),i=1,n)
      um(1)=zz(n)
      if(id.eq.1) go to 3
c     write(6,*) ' z  f(z)*(z-mu)**2  f(z)*(z-mu)**3  f(z)*(z-mu)**4'
      z=zmin
      do 2 i=1,n
      zu=z-um(1)
      c2=zu*zu*f(i)
      c3=zu*c2
      c4=zu*c3
      tmp2(i)=c2
      tmp3(i)=c3
      tmp4(i)=c4
c     write(6,*) z,tmp2(i),tmp3(i),tmp4(i)
      z=z+dz
    2 continue
      call qsf(dz,tmp2,zz,n)
c     write(6,*) ' integration of f(z)*(z-mu)**2'
c     write(6,*) (zz(i),i=1,n)
      um(2)=sqrt(zz(n))
      call qsf(dz,tmp3,zz,n)
c     write(6,*) ' integration of f(z)*(z-mu)**3'
c     write(6,*) (zz(i),i=1,n)
      um(3)=zz(n)
      call qsf(dz,tmp4,zz,n)
c     write(6,*) ' integration of f(z)*(z-mu)**4'
c     write(6,*) (zz(i),i=1,n)
      um(4)=zz(n)
c     do 1 i=1,4
c     um(i)=0.0
c   1 continue
c     z=zmin+0.5*dz
c     do 2 i=1,n1
c     fm=0.5*(f(i)+f(i+1))*dz
c     um(1)=um(1)+z*fm
c     z=z+dz
c   2 continue
c     z=zmin+0.5*dz
c     do 3 i=1,n1
c     fm=0.5*(f(i)+f(i+1))*dz
c     uz=um(1)
c     zuz2=(z-uz)**2
c     zuz3=zuz2*(z-uz)
c     um(2)=um(2)+zuz2*fm
c     um(3)=um(3)+zuz3*fm
c     um(4)=um(4)+zuz3*(z-uz)*fm
c     z=z+dz
    3 continue
      return
      end
      SUBROUTINE QSF(H,Y,Z,NDIM)
      DIMENSION Y(1),Z(1)
      HT=.3333333*H
      IF(NDIM-5)7,8,1
c     NDIM IS GREATER THAN 5. PREPARATIONS OF INTEGRATION LOOP
    1 SUM1=Y(2)+Y(2)
      SUM1=SUM1+SUM1
      SUM1=HT*(Y(1)+SUM1+Y(3))
      AUX1=Y(4)+Y(4)
      AUX1=AUX1+AUX1
      AUX1=SUM1+HT*(Y(3)+AUX1+Y(5))
      AUX2=HT*(Y(1)+3.875*(Y(2)+Y(5))+2.625*(Y(3)+Y(4))+Y(6))
      SUM2=Y(5)+Y(5)
      SUM2=SUM2+SUM2
      SUM2=AUX2-HT*(Y(4)+SUM2+Y(6))
      Z(1)=0.
      AUX=Y(3)+Y(3)
      AUX=AUX+AUX
      Z(2)=SUM2-HT*(Y(2)+AUX+Y(4))
      Z(3)=SUM1
      Z(4)=SUM2
      IF(NDIM-6)5,5,2
c     INTEGRATION LOOP
    2 DO 4 I=7,NDIM,2
      SUM1=AUX1
      SUM2=AUX2
      AUX1=Y(I-1)+Y(I-1)
      AUX1=AUX1+AUX1
      AUX1=SUM1+HT*(Y(I-2)+AUX1+Y(I))
      Z(I-2)=SUM1
      IF(I-NDIM)3,6,6
    3 AUX2=Y(I)+Y(I)
      AUX2=AUX2+AUX2
      AUX2=SUM2+HT*(Y(I-1)+AUX2+Y(I+1))
    4 Z(I-1)=SUM2
    5 Z(NDIM-1)=AUX1
      Z(NDIM)=AUX2
      RETURN
    6 Z(NDIM-1)=SUM2
      Z(NDIM)=AUX1
      RETURN
c     END OF INTEGRATION LOOP
    7 IF(NDIM-3)12,11,8
c     NDIM IS EQUAL TO 4 OR 5
    8 SUM2=1.125*HT*(Y(1)+Y(2)+Y(2)+Y(2)+Y(3)+Y(3)+Y(3)+Y(4))
      SUM1=Y(2)+Y(2)
      SUM1=SUM1+SUM1
      SUM1=HT*(Y(1)+SUM1+Y(3))
      Z(1)=0.
      AUX1=Y(3)+Y(3)
      AUX1=AUX1+AUX1
      Z(2)=SUM2-HT*(Y(2)+AUX1+Y(4))
      IF(NDIM-5)10,9,9
    9 AUX1=Y(4)+Y(4)
      AUX1=AUX1+AUX1
      Z(5)=SUM1+HT*(Y(3)+AUX1+Y(5))
   10 Z(3)=SUM1
      Z(4)=SUM2
      RETURN
c     NDIM IS EQUAL TO 3
   11 SUM1=HT*(1.25*Y(1)+Y(2)+Y(2)-.25*Y(3))
      SUM2=Y(2)+Y(2)
      SUM2=SUM2+SUM2
      Z(3)=HT*(Y(1)+SUM2+Y(3))
      Z(1)=0.
      Z(2)=SUM1
   12 RETURN
      END
C Given a number xr(j) between 0 & 1, using the cum distrib to determine the 
C corresponding x value:
      subroutine one(j,xmin,ddx,xr,nn1,x)
      dimension xmin(1),ddx(1),xr(1),x(1)
      common /b5/fv(4001,50)
      ts=xmin(j)
      n=1
      fs=xr(j)-fv(n,j)
      if(fs.gt.0.0) go to 13
      x(j)=ts
      go to 500
   13 continue
c     write(6,*) ' ts,fs =',ts,fs
      dt=ddx(j)
      te=ts
  310 continue
      n=n+1
      te=te+dt
      fe=xr(j)-fv(n,j)
      if(n.ne.nn1) go to 14
      if(fe.lt.0.0) go to 400
      x(j)=te
      go to 500
   14 continue  
c     write(6,*) 'te,fe =',te,fe
      if(fe.lt.0.0) go to 400
      ts=te
      fs=fe
      go to 310
  400 continue
      x(j)=ts+fs/(fs-fe)*ddx(j)
  500 continue
      return
      end
C Generate random numbers:
      subroutine mrand(x,nrv,ic)
      dimension x(1)
      do 200 ivar=1,nrv
      x(ivar)=rand(ic)
c     ic=ic+1
c     ic=ic/ivar
      ic=0
  200 continue
      return
      end
