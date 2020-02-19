C  fprog10d-3.f
      subroutine tava(zval)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:     TAVA  ( for #RVs > 1 )                     *
C       *                                                                       *
C       *       PURPOSE:  To find min/max, cumulative & density probabilities,  *
C       *                 moments, and, total adjusted spread in case of running*
C       *                 TAVA after Sensit.                                    *
C       *                                                                       *
C       *       METHOD:   Using user provided RV distribution info and z repre- *
C       *                 sentation do the search and calculation.              *
C       *                                                                       *
C       *       CALLS:    SMINXP, HJP, RINTG1, QSF, NDTR, ZP, NUMDIFFR, POLINT, *
C       *                 RANGE, DDX, XLOOP, ROOT, REGION, MOMENT, QUADFIT,     *
C       *                 BISECT, ADD, NUMINTEG, MYHANDLER                      *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B4   B6   B9     *
C       *                               B10     B11  YARG                       *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
C  Declare interface datafiles & variables:
	character*50 datatmp,datafile,dataout,empfile,denfile,rsltfile
        character*50 filename(10)
        character*7 id1(10)
        character*4 nch(6)
c       dimension a3(3),um(5),epss(3),xval(201),gval(201)
        dimension um(5),epss(3),xval(201),gval(201)
	common /b1/ xm(10), sgx(10) 
	common /b2/ int(10),ep(10),iy(10)
	common /b3/ np,l,nn,nn1
	common /b6/ ddx(10),del(10),dx(10)
	common /b9/ gx(201,10)
	common /b10/ xl(10),xr(10)
c        common /b11/id
	common /xlimc/ xmax(50), xmin(50), x(50)
        common/yarg/ww,iddd,itt
	dimension cfx(201)
        dimension zval(1)
C  3,4,5 sigma cum probabilities:
        data epss/.00135,.000233,.0000317/
        data nch/'Norm','Unif','Expo','Data','Func ','Calc'/
C  function handling Numerical Problems:
        external myhandler
c 3 sigma (old)
c       gp(a,b,c)=a*(.58121*exp(-(a*(c-b))**2)-.006457)
c 3 sigma
c       gp(a,b,c)=a*(.56572*exp(-(a*(c-b))**2))
c 4 sigma
        gp(a,b,c)=a*(.56422*exp(-(a*(c-b))**2))
        ihdl=ieee_handler('set','common',myhandler)
C  Read in RVs & z info:
        call getarg(1,datatmp)
        open(8,file=datatmp,status='old')
        rewind(8)
        read(8,311) datafile
        read(8,311) dataout
        read(8,311) empfile
        read(8,311) denfile
        read(8,311) rsltfile
  311 format(a50)
        read(8,*) in,nrv,njc,l
        open(2,file='accur.dat',status='old')
        rewind(2)
        read(2,*) l
        close(2)
c        l=15
        read(8,*) int(1)
        close(8)
        open(8,file=empfile,status='old')
        rewind(8)
        read(8,*) (filename(j),j=1,nrv)
        close(8)
c       write(6,*) (filename(j),j=1,nrv)
        open(7,file=datafile,status='old')
      rewind(7)
	open(9,file=rsltfile)
c     write(6,*) dataout
        open(11,file=dataout)
        rewind(11)
      in=7
      read(in,*) kopt
      do 322 j=1,nrv
      read(in,*) iy(j),xm(j),sgx(j),id1(j)
  322 continue
C  Write out RVs info in new format:
      write(11,*) ' '
      write(11,*) '     RV              Mean(or Xmin)    Sigma(or Xmax) 
     1 Type'
      write(11,*) ' ----------------------------------------------------
     1-----'
      do 61 j=1,nrv
      jj=iy(j)
      if(j.le.9) then
       if (jj .eq. 4) then
c       write(6,*) ' filename = ', filename(j)
c       write(6,123) j,id1(j),xm(j),sgx(j),nch(jj),filename(j)
        write(11,123) j,id1(j),xm(j),sgx(j),nch(jj),filename(j)
       else
        write(11,23) j,id1(j),xm(j),sgx(j),nch(jj)
       endif
      else
       if (jj .eq. 4) then
        write(11,129) j,id1(j),xm(j),sgx(j),nch(jj),filename(j)
       else 
        write(11,29) j,id1(j),xm(j),sgx(j),nch(jj)
       endif
      endif
   61 continue
   22 format(a8,2e11.4,a6)
   23 format('  x0',i1,' = ',a8,2e18.7,a6)
  123 format('  x0',i1,' = ',a8,2e18.7,a6,'(',a10,')')
   29 format('  x',i2,' = ',a8,2e18.7,a6)
  129 format('  x',i2,' = ',a8,2e18.7,a6,'(',a10,')')
c      write(9,*) ' '
       write(11,*) ' '
       close(11)
110	format(/' input:xm(1),sgx(1),--xm(',i2,'),sgx(',i2,')',/)
102	format(6e13.5)
c       write(6,*) ' Done on write(11)'
   62 continue
C  Assign desired endpoint cum probability:
        eps=epss(kopt)
        aeps=1.-(eps+eps)
        a=kopt+5
        aa=a
        a=8.
   63 continue
111	format(' type 1 if Norm;2 Unif;3 Expo;4 Empirical for RVs ')
        if(nrv.gt.10) call exit()
c       write(6,*) ' l =',l
      close(7)
C  Check for existence of DataType RV:
      iemp=0
      do 15 j=1,nrv
      if(iy(j).lt.4) go to 15
      iemp=1
      go to 16
  15  continue
  16  continue
C  Assign #'s of various sizes of sub-intervals:
        nn=(l-1)*4
        nout=l-1
	ln = l - 1
	np = nn / ln
	nn1 = nn + 1
	prt = 0.0
	s = 0.0
	do 3 j = 1,nrv
C    For Normal Distribution:
	    if (iy(j) .eq. 1) then
		xa = .70711/sgx(j)
		ep(j) = .00147 * sgx(j)
C      internally, use 4 sigma normal distribution:
		asgx = a * sgx(j)
		xmin(j) = xm(j) - asgx / 2.0
		xmax(j) = xmin(j) + asgx
C    For Uniform Distribution:
	    elseif (iy(j) .eq. 2) then
            xmin(j)=xm(j)
            xmax(j)=sgx(j)
            xm(j)=0.5*(xmax(j)+xmin(j))
            sgx(j)=(xmax(j)-xmin(j))/3.4641
		asgx = xmax(j) - xmin(j)
		ep(j) = .000245 * asgx
C    For Exponential Distribution:
	    elseif (iy(j) .eq. 3) then
C      internally, use 6.61 sigma for exponential distribution:
                xmin(j) = xm(j) - sgx(j)
                xmax(j) = xm(j) + 5.61*sgx(j)
                asgx = xmax(j) - xmin(j)
C      modify here for the density function zp (not a good fix):
                xm(j) = sgx(j)
		ep(j) = .000147 * asgx
C    For internal Data Type Distribution (Data,Func):
	    elseif (iy(j) .le. 5) then
                open(8,file=filename(j),status='old')
                rewind(8)
		read(8,*) spread,xmin(j), xmax(j),nout1
		asgx = xmax(j) - xmin(j)
C      just a dummy one:
		xm(j) = (xmax(j) + xmin(j))/2.0
		sgx(j) = asgx/spread
		ep(j) = 0.000147*asgx
C    Read in density array:
                do 1 k=1,nout1
                read(8,*) xval(k),gval(k)
    1 continue
C    For Calculated RV ( segemented cases):
            else if (iy(j) .eq. 6) then
                open(8,file=filename(j),status='old')
               rewind(8)
                read(8,*) spread,xmin(j),xmax(j),nout1
C    Read in density array:
                do 21 k =1,nout1
                read(8,*) xval(k),gval(k)
   21 continue
                asgx=xmax(j)-xmin(j)
                xm(j)=(xmax(j)+xmin(j))/2.
                sgx(j)=asgx/spread
	    else
                open(8,file='R000.exit')
                rewind(8)
                write(8,*) ' unknown distribution ! '
                close(8)
c                write(6,*) ' unknown distribution ! '
		stop
	    endif
	    xl(j) = xmin(j)
	    xr(j) = xmax(j)
C  Assign various sizes of sub-intervals:
	    dx(j) = asgx / ln
	    ddx(j) = asgx / nn
	    del(j) = ddx(j) / 2.0
	    prt = prt + xm(j)
	    s = s + sgx(j)
	    y = xmin(j)
C  Create finer density array:
	    do 2 k = 1, nn1
		if (iy(j) .eq. 1) then
		    gx(k,j) = gp(xa, xm(j), y)
		elseif (iy(j) .eq. 2) then
		    gx(k,j) = 1.0/(xmax(j)-xmin(j))
		elseif (iy(j) .eq. 3) then
                    ye=y-xmin(j)
                    gx(k,j) = exp(-ye/xm(j))/xm(j)
 		elseif (iy(j) .le. 5) then
C    linear interpolation:
        if (y .gt. xval(nout1)) y=xval(nout1)
                    call polint(xval,gval,nout1,y,deny,deltay)
                    gx(k,j)=deny
                elseif (iy(j) .eq. 6 ) then
                   if ( nn1.eq.nout1) then
                       gx(k,j)=gval(k)
                   else
C    linear interpolation:
        if (y .gt. xval(nout1)) y=xval(nout1)
                       call polint(xval,gval,nout1,y,deny,deltay)
                       gx(k,j)=deny
                   endif
		elseif (iy(j) .gt. 6) then
                open(8,file='R000.exit')
                rewind(8)
                write(8,*) ' unknown distribution ! '
                close(8)
c                 write(6,*) ' unknown distribution ! '
		    stop
		else
		endif
		y = y + ddx(j)
2	    continue
	    if(iy(j).ge.4) then
c           call add(nout1,nn1,xmin(j),xmax(j),xval,gval,ddx(j),gx(1,j))
C    get the whole array of cum function cfx:
            call qsf(ddx(j),gx(1,j),cfx,nn1)
c           if(abs(cfx(nn1)-aeps).gt.0.001) then
c           write(6,*) ' area = ',cfx(nn1)
            do 46 k=1,nn1
c           gx(k,j)=aeps/cfx(nn1)*gx(k,j)
C    adjust density to give total cum density to be 1:
            gx(k,j)=1./cfx(nn1)*gx(k,j)
   46 continue
c            endif
C  Call subroutine moment:
        call moment(xmin(j),ddx(j),nn1,gx(1,j),um,1)
C  to get the mean:
        xm(j)=um(1)
            endif
C  Close DataFile in case of DataType RV:
        if(iemp.eq.1) close(8)
3	continue
C  Dummy ones:
	prt = prt - 4.0 * s
	nmax = 100
C  Calculate cum density for case '<':
c        id=1
        eps4=1.-eps
C  Find initial rough zmin(z1), zmean(z2) & zmax(z3):
        z1=1.
c        write(6,*) ' compute zmean ( call zp )'
        zmean=zdenfn(z1,zval)
c        write(6,*) ' zmean = ',zmean
c       id=1
c        write(6,*) ' compute sigma2 ( call zpp )'
        sigma2=sdenfn(zmean,zval)
        pmin=0.0
        pmax=1.0
        sigma=sqrt(sigma2)
c        write(6,*) ' sigma = ',sigma
        zmin=zmean-4.*sigma
        zmax=zmean+4.*sigma
C  Write out the results:
        write(9,*) ' ***************************************************
     1**************************'
        write(9,*) ' '
      write(9,113) kopt+5,pmin,pmax
  113 format( ' For spread EQUIVALENT to',i2,
     1' sigma ( i.e., F(zmin)=',f8.5,'   F(zmax)=',f8.5,' ),')
      write(9,*) ' '
      write(9,112) zmin,zmax
      um(1)=zmean
      um(2)=sigma
      um(3)=0.0
      um(4)=0.0
  112 format( ' THE LOWER & UPPER z VALUES ARE:  zmin =',f14.6,',  zmax 
     1=',f14.6)
      write(9,*) ' '
      write(9,*) ' THE TOTAL SPREAD OF z IS:',zmax-zmin
        write(9,*) ' '
        write(9,*) ' ***************************************************
     1**************************'
c        write(6,*) ' ***************************************************
c     1**************************'
c       write(6,*) ' Mean(Z)     =',um(1),'   Sigma(Z)    =',um(2)
c       write(6,*) ' '
c       write(6,*) ' Skewness(Z) =',um(3),'   Kurtosis(Z) =',um(4)
c        write(6,*) ' '
c      write(6,77) um(1),um(2)
   77 format(' Mean          =',e12.4,',  Sigma          =',e12.4)
c      write(6,*) ' '
c      write(6,78) um(3),um(4)
   78 format(' 3rd C. Moment =',e12.4,',  4th C. Moment  =',e12.4)
c     write(6,*) ' '
        write(9,*) ' '
        write(9,*) '     Mean            Sigma        3rd C. Moment     
     14th C. Moment'
        write(9,*) ' ---------------------------------------------------
     1--------------'
        write(9,11) (um(j),j=1,4)
   11 format(e12.4,5x,e12.4,5x,e12.4,5x,e12.4)
       write(9,*) ' '
        write(9,*) ' ***************************************************
     1**************************'
        write(9,*) ' '
        close(8)
        close(9)
c      write(6,*) ' '
c      write(6,*) ' '
c        write(6,*) ' *** Please IGNORE the following SYSTEM MESSAGE ***'
        return
	end
c **************
      SUBROUTINE QSF(H,Y,Z,NDIM)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        QSF                                     *
C       *                                                                       *
C       *       PURPOSE:  Compute the vector of integral values z(i) of the     *
C       *                 function values y(j)'s, from x(1) to x(i), at equi-   *
C       *                 distant points x(i) with the increment h.             *
C       *                                                                       *
C       *       METHOD:   Apply the Simpson's rule and the Newton's 3/8 rule.   *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM    MOMENT                  *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL QSF(ddx(j),gx(1,j),cfx,nn1)                             *
C       *          CALL QSF(dz,tmp2,zz,n)                                       *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       H     - the common increment                    *
C       *                       Y     - array of the function values            *
C       *                       NDIM  - # of elements in Y                      *
C       *                                                                       *
C       *          OUTPUT:      Z     - array of the integrals                  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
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
C **************
	real function zp(z1,zval)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP                                           *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C       *                 the random variable x(1) only, other variables are    *
C       *                 fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the density function of x(1) over related   *
C       *                 interval(s).                                          *
C       *                                                                       *
C       *       CALLED BY:              SMINX                                   *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM1   REGION   NDTR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZPA                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINX(2,zp)                             *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:               (NONE)                                  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B10   YARG       *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b1/xm(10),sgx(10)
	common /b2/i(10),ep(10),ix(10)
        common /b3/ np,l,nn,nn1
        common/b4/lp(10),lpp(10)
        common/b6/ddx(10),del(10),dx(10)
        common/b9/gx(201,10)
	common /b10/xl(10),xr(10)
c       common/yarg/v,phi(201),xt(201)
        common/yarg/v,idd,itt
        dimension phi(201),xt(201),gxh(201,10)
        dimension zval(1)
        lpp(1)=l
        xts=xmin(1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,l
C    varying only x(1) along the endpoints
        x(1)=xts
C    call the user fuction to calculate phi(ii)
        call xlim1(phi(ii))
c       write(6,*) xts,phi(ii)
        zval(ii+itt)=phi(ii)
        xts=xts+dx(1)
   10   continue
c       write(6,*) (phi(ii),ii=1,l)
        call hj(1,phi,xt)
        itt=itt+l
        do 3 k=1,nn1
        gxh(k,1)=xt(k)*gx(k,1)
    3 continue
      zp=rintg(1,nn1,gxh(1,1))
	return
	end
c*************************************************************************
      real function zpp(z1,zval)
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b1/xm(10),sgx(10)
	common /b2/i(10),ep(10),ix(10)
        common /b3/ np,l,nn,nn1
        common/b4/lp(10),lpp(10)
        common/b6/ddx(10),del(10),dx(10)
        common/b9/gx(201,10)
	common /b10/xl(10),xr(10)
c       common/yarg/v,phi(201),xt(201)
        common/yarg/v,idd,itt
        dimension phi(201),xt(201),gxh(201,10)
        dimension zval(1)
        lpp(1)=l
        xts=xmin(1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,l
C    varying only x(1) along the endpoints
        x(1)=xts
C    call the user fuction to calculate phi(ii)
        phi(ii)=zval(ii+itt)
c       write(6,*) xts,phi(ii)
        phi(ii)=(phi(ii)-z1)**2
        xts=xts+dx(1)
   10   continue
        itt=itt+l
c       write(6,*) (phi(ii),ii=1,l)
        call hj(1,phi,xt)
        do 3 k=1,nn1
        gxh(k,1)=xt(k)*gx(k,1)
    3 continue
      zpp=rintg(1,nn1,gxh(1,1))
	return
	end
c  subroutine polint to do  n-1 polinomial interpolation
      SUBROUTINE POLINT(XA,YA,N,X,Y,DY)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        POLINT                                  *
C       *                                                                       *
C       *       PURPOSE:  Use linear interpolation and given data arrays xa,ya  *
C       *                 to determine the value y corresponding to a given x.  *
C       *                 Array xa is assumed to be ordered and if x falls      *
C       *                 outside the range of xa, 0 will be assigned to y.     *
C       *                                                                       *
C       *       METHOD:   Linear interpolation                                  *
C       *                                                                       *
C       *       CALLED BY:      MAIN PROGRAM                                    *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL POLINT (xval,gval,nout1,y,deny,deltay)                  *
C       *          CALL POLINT (zfx,dfx,nout1,y,deny,deltay)                    *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       XA   - the ordered array                        *
C       *                       YA   - the corresponding y-value array          *
C       *                       N    - the # of elements in arrays xa, ya       *
C       *                       X    - the given point                          *
C       *                                                                       *
C       *          OUTPUT:      Y    - the interpolated corresponding y-value   *
C       *                                                                       *
C       *          DUMMY:       DY
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      DIMENSION XA(1),YA(1)
	if (x .lt. xa(1) .or. x .gt. xa(n)) then
C assign 0 to y if x lies outside the range of xa
	  y = 0.0
	else
	  i = 1
5	  if (x .le. xa(i)) then
C find the subregion x lies within
	    ns = i
	  else
	    i = i + 1
	    goto 5
	  endif
C assign value to y through linear interpolation
	  if (x .eq. xa(ns)) then
	    y = ya(ns)
	  else
	    y = ya(ns-1)+(x-xa(ns-1))*(ya(ns)-ya(ns-1))/(xa(ns)-xa(ns-1))
	  endif
	endif
      RETURN
      END
C *********************
      subroutine moment(zmin,dz,n,f,um,id)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        MOMENT                                  *
C       *                                                                       *
C       *       PURPOSE:  Calculates the mean, standard deviation, third and    *
C       *                 fourth mements of z.                                  *
C       *                                                                       *
C       *       METHOD:   Integrate z*f from zmin to zmin+(n-1)dz with equal    *
C       *                 increment of dz to calculate the mean zm. When id .ne.*
C       *                 1, it will also output standard deviation, third and  *
C       *                 fourth moments by integrating f*(z-mz)**2, f*(z-mz)**3*
C       *                 and f*(z-mz)**4.                                      *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      QSF                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL MOMENT(xmin(j),ddx(j),nn1,gx(1,j),um,1)                 *
C       *          CALL MOMENT(zmin,zx,nn1,cfx,um,4)                            *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       ZMIN  - starting point                          *
C       *                       DZ    - increment                               *
C       *                       N     - number of integration points            *
C       *                       F     - the density array                       *
C       *                       ID    - flag if calculate the mean only         *
C       *                                                                       *
C       *          OUTPUT:      UM    - array of mean, standard deviation,      *
C       *                               third and fourth moments                *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      dimension zz(201),tmp2(201),tmp3(201),tmp4(201),f(1),um(1)
      n1=n-1
c     write(6,*) ' density function'
c     write(6,*) (f(i),i=1,n)
      z=zmin
      do 1 i=1,n
C create the integrand
      tmp2(i)=z*f(i)
c      write(6,*) ' z = ',z,'  z*f(z) = ',tmp2(i)
      z=z+dz
    1 continue
C numerical integration
      call qsf(dz,tmp2,zz,n)
c     write(6,*) (zz(i),i=1,n)
C the mean:
      um(1)=zz(n)
C exit if flag for mean only
      if(id.eq.1) go to 3
c     write(6,*) ' z  f(z)*(z-mu)**2  f(z)*(z-mu)**3  f(z)*(z-mu)**4'
      z=zmin
      do 2 i=1,n
C build up integrands for higher mements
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
C numerical integration
      call qsf(dz,tmp2,zz,n)
C standard deviation:
c     write(6,*) ' integration of f(z)*(z-mu)**2'
c     write(6,*) (zz(i),i=1,n)
      um(2)=sqrt(zz(n))
C numerical integration
      call qsf(dz,tmp3,zz,n)
C the third moment:
c     write(6,*) ' integration of f(z)*(z-mu)**3'
c     write(6,*) (zz(i),i=1,n)
      um(3)=zz(n)
C numerical integration
      call qsf(dz,tmp4,zz,n)
C the fourth moment:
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
c **************
      integer function myhandler(sig,code,context)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:        MYHANDLER                                 *
C       *                                                                       *
C       *       PURPOSE:  Handle numerical difficulties.                        *
C       *                                                                       *
C       *       METHOD:   Use the IEEE exception trap handler mechanism.        *
C       *                                                                       *
C       *       CALLED BY:      MAIN PROGRAM                                    *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLS FUNCTIONS:                (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:   IEEE_HANDLER('set','common',myhandler)      *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       SIG     -  error signal                         *
C       *                       CODE    -  error code                           *
C       *                       CONTEXT -  error context                        *
C       *                                                                       *
C       *          OUTPUT:      EXIT from execution with message                *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      integer sig,code,context(5)
      open(8,file='R000.exit')
      rewind(8)
      write(8,*) '*** Numerical difficulties encountered;'
      write(8,*) '*** Please contact Jean Parks '
      close(8)
      call abort()
      myhandler=0
      return
      end
