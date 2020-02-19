c Linear.f - for z: linear function
C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:     Linear                                        *
C       *                                                                       *
C       *       PURPOSE:  Calculate mean, sigma, min, max and worst case        *
C       *                 variability for LINEAR FUNCTION.                      *
C       *                                                                       *
C       *       METHOD:   Based on RSS assuming Linearity.                      *
C       *                                                                       *
C       *       CALLS:    DZCALC, POLINT, MOMENT, QSF                           *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B9               *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *       ( For <= 40 RV's )                                              *
C       *                                                                       *
C       *************************************************************************
C
C  Declare interface datafiles & variables:
	character*50 datatmp,datafile,dataout,empfile,denfile,rsltfile
        character*50 varfile,filename(50)
        character*4 nch(5)
        character*7 varj(50),id1(50)
        dimension um(5),cfx(201),epss(3),xval(201),
     1            gval(201)
	common /b1/ xm(50), sgx(50) 
	common /b2/ int(50),ep(50),iy(50)
	common /b3/ np,l,nn,nn1
        common /b9/ gx(201)
	common /xlimc/ xmax(50), xmin(50), x(50)
        dimension sen(50),dltp(50),dltm(50)
C  3,4,5 sigma cum probabilities:
        data epss/.00135,.000233,.0000317/
C  RV type:
        data nch/'Norm','Unif','Expo','Data','Func'/
C  Read in RV & z info:
c link to file tmp.dat
        call getarg(1,datatmp)
c link to file R000.var
        call getarg(2,varfile)
        open(8,file=datatmp,status='old')
        rewind(8)
c link to file R000.dat
        read(8,311) datafile
c link to file R000.out
        read(8,311) dataout
c link to file R000.pe3
        read(8,311) empfile
c link to file R000.den
        read(8,311) denfile
c link to file R000.ans
        read(8,311) rsltfile
        read(8,*) in,nrv,njc,l
  311 format(a50)
C       read(8,*) int(1)
        close(8)
        if ( nrv.gt.50 ) call exit()
        open(8,file=varfile,status='old')
        rewind(8)
        do 44 i=1,nrv
        read(8,*) varj(i)
   44 continue
       close(8)
        open(8,file=empfile,status='old')
        rewind(8)
        read(8,*) (filename(j),j=1,nrv)
        close(8)
        open(7,file=datafile,status='old')
      rewind(7)
	open(9,file='tmp.out')
	open(10,file='warn.out')
      open(11,file=dataout)
      rewind(11)
C  Write out RV info in new format:
      write(11,*) ' '
      write(11,*) ' '
      write(11,*) '     RV              Mean(or Xmin)    Sigma(or Xmax)
     1 Type'
      write(11,*) ' ----------------------------------------------------
     1------'
      in=7
      read(7,*) kopt
      do 322 j=1,nrv
      read(in,*) iy(j),xm(j),sgx(j),id1(j)
      ityp=iy(j)
      if(j.le.9) then
       if (ityp .eq. 4) then
      write(11,127) j,varj(j),xm(j),sgx(j),nch(ityp),
     1              filename(j)
       else
      write(11,27) j,varj(j),xm(j),sgx(j),nch(ityp)
       endif
      else
       if (ityp .eq. 4) then
      write(11,131) j,varj(j),xm(j),sgx(j),nch(ityp),
     1              filename(j)
       else
      write(11,31) j,varj(j),xm(j),sgx(j),nch(ityp)
       endif
      endif
  322 continue
   27 format('  x0',i1,' = ',a8,2e18.7,a6)
  127 format('  x0',i1,' = ',a8,2e18.7,a6,'(',a10,')')
   31 format('  x',i2,' = ',a8,2e18.7,a6)
  131 format('  x',i2,' = ',a8,2e18.7,a6,'(',a10,')')
      write(11,*) ' '
      close(11)
        eps=epss(kopt)
        l=29
c       write(6,*) ' l =',l
      close(7)
C  Assign #'s of various sizes of sub-intervals:
        nout=l-1
	ln = l - 1
        np=4
        nn=(l-1)*np
        nn1=nn+1
c adjust input into real mean and sigma, and, create xmin, xmax, delta- & delta+ :
      do 3 j = 1,nrv
C  Normal Distribution:
	if (iy(j) .eq. 1) then
           dltm(j)=3.*sgx(j)
           dltp(j)=dltm(j)
           xmin(j)=xm(j)-dltm(j)
           xmax(j)=xm(j)+dltp(j)
C  Uniform Distribution:
	elseif (iy(j) .eq. 2) then
           xmin(j)=xm(j)
           xmax(j)=sgx(j)
           dltm(j)=0.5*(xmax(j)-xmin(j))
           dltp(j)=dltm(j)
           xm(j)=0.5*(xmax(j)+xmin(j))
           sgx(j)=(xmax(j)-xmin(j))/3.464102
C  Exponential Distribution:
        elseif (iy(j) .eq. 3) then
           dltm(j)=sgx(j)
           dltp(j)=5.61*sgx(j)
           xmin(j)=xm(j)-dltm(j)
           xmax(j)=xm(j)+dltp(j)
C  Internal DataType Distribution (Data or Func):
        elseif (iy(j).eq.4 .or. iy(j).eq.5) then
c           write(6,*) 'filename(',j,') = ',filename(j)
          open(8,file=filename(j),status='old')
          rewind(8)
          read(8,*) spread,xmin(j),xmax(j),nout1
c read in density data
          do 7 k=1,nout1
          read(8,*) xval(k),gval(k)
    7     continue
          close(8)
          asgx=xmax(j)-xmin(j)
          dx4=asgx/nn
          y=xmin(j)
c uniformize density data through linear interpolation
          do 9 k=1,nn1
            call polint(xval,gval,nout1,y,deny,deltay)
            gx(k)=deny
            y=y+dx4
    9     continue
c calculate total cumulative probability
          call qsf(dx4,gx,cfx,nn1)
c adjust the density
             do 46 k=1,nn1
              gx(k)=gx(k)/cfx(nn1)
   46        continue
c calculate mean & sigma
          call moment(xmin(j),dx4,nn1,gx,um,2)
          xm(j)=um(1)
          sgx(j)=um(2)
c calculate delta- & delta+
          dltm(j)=xm(j)-xmin(j)
          dltp(j)=xmax(j)-xm(j)
	else
c               write(6,*) iy(j)
          write(6,'(a)') ' un-spec distr'
          stop
	endif
c       write(6,*) 'For j = ',j,' mean = ',xm(j),'sigma = ',sgx(j)
3	continue
        do 15 j=1,nrv
        x(j)=xm(j)
   15   continue
c calculate zmean
        call xlim1(zmean)
c       write(6,*) ' zmean =',zmean
        open(8,file='intrslt.dat')
        write(9,*) ' '
c        write(6,*) ' '
	do 60 j = 1,nrv
          h=0.1*sgx(j)
	  dzm = dzcalc(h,j)
c       write(6,*) ' j , dzm =',j, dzm
c assign sensitivity i.e. coeficients of the linear function
	  sen(j) = dzm
60	continue
c calculate sigma(z),zmax,zmin,tolm,tolp
        zsigma=0.
	tolm=0.
	tolp=0.
        do 16 j=1,nrv
        zsigma=zsigma+sen(j)*sen(j)*sgx(j)*sgx(j)
	tolm=tolm+abs(sen(j))*dltm(j)
	tolp=tolp+abs(sen(j))*dltp(j)
   16   continue
        zsigma=sqrt(zsigma)
	zmax = zmean+3.*zsigma
	zmin = zmean-3.*zsigma
      open(8,file='z_distr.info')
      rewind(8)
C Write out results:
      write(8,*) zmean,zsigma,tolm,tolp
      close(8)
      write(9,*) ' '
      write(9,*) '******************************************************
     1*********************'
      write(9,*) ' '
      write(9,*) ' '
        write(9,51) zmean
        write(9,*) '      ----------------------------------------------
     1--------------'
        write(9,*) '     |        Normal Distribution        |      Wors
     1t Case        |'
        write(9,*) '      ----------------------------------------------
     1--------------'
        write(9,*) '     |   Sigma        Zmin        Zmax   |     Min  
     1       Max    |'
        write(9,*) ' ---------------------------------------------------
     1-------------------'
        write(9,52) zsigma,zmin,zmax,zmean-tolm,zmean+tolp
      write(9,*) ' '
      write(9,*) ' '
      write(9,*) '******************************************************
     1*********************'
c     write(6,*) '******************************************************
c    1*********************'
c     write(6,*) ' '
c     write(6,*) ' '
c       write(6,51) zmean
c       write(6,*) '      ----------------------------------------------
c    1--------------'
c       write(6,*) '     |        Normal Distribution        |      Wors
c    1t Case        |'
c       write(6,*) '      ----------------------------------------------
c    1--------------'
c       write(6,*) '     |   Sigma        Zmin        Zmax   |     Min  
c    1       Max    |'
c       write(6,*) ' ---------------------------------------------------
c    1-------------------'
c       write(6,52) zsigma,zmin,zmax,zmean-tolm,zmean+tolp
  51    format('                       MEAN   =   ',f12.5)
  52    format('    ',5f12.5)
c     write(6,*) ' '
c     write(6,*) ' '
c     write(6,*) '******************************************************
c    1*********************'
c     write(6,*) ' '
c     write(6,*) ' '
c     write(6,*) '     *************************************************
c    1*************'
c     write(6,*) '     *                                                
c    1            *'
c     write(6,*) '     * WARNING : Results obtained may be QUITE ROUGH o
c    1r INCORRECT *'
c     write(6,*) '     *           if Applicability Conditions are viola
c    1ted         *'
C      write(6,*) '     *           ( SEE User Manual )
C     1            *'
c     write(6,*) '     *                                                
c    1            *'
c     write(6,*) '     *************************************************
c    1*************'
      write(9,*) ' '
      write(9,*) ' '
      write(9,*) '     *************************************************
     1*************'
      write(9,*) '     *                                                
     1            *'
      write(9,*) '     * WARNING : Results obtained may be QUITE ROUGH o
     1r INCORRECT *'
      write(9,*) '     *           if Applicability Conditions are viola
     1ted         *'
C      write(9,*) '     *           ( SEE User Manual )
C     1            *'
      write(9,*) '     *                                                
     1            *'
      write(9,*) '     *************************************************
     1*************'
        close(9)
c     sabina adds more warning in separate file -- warn.out
      write(10,*) ' '
      write(10,*) ' '
      write(10,*) ' '
      write(10,*) ' '
      write(10,*) ' '
      write(10,*) '     ************************************************
     1**************'
      write(10,*) '     *                                                
     1             *'
      write(10,*) '     * WARNING : Results obtained may be QUITE ROUGH 
     1or INCORRECT *'
      write(10,*) '     *           if Applicability Conditions are viol
     1ated         *'
C      write(10,*) '     *           ( SEE User Manual )
C     1            *'
      write(10,*) '     *                                                
     1             *'
      write(10,*) '     ************************************************
     1**************'
        close(10)
	stop
	end
c **************
c ****************
c  function subroutine to compute partial at x
	real function dzcalc(h,j)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     DZCALC                                       *
C       *                                                                       *
C       *       PURPOSE:  Calculate the partial derivative of z with respect to *
C       *                 the random variable x(j) at the mean vector Xmean, as *
C       *                 the sensitivity coefficient.                          *
C       *                                                                       *
C       *       METHOD:   For a chosen distance h from x(j), calculate z at     *
C       *                 x(j)+h and x(j)-h. Then dz is defined to be the       *
C       *                 difference divided by 2h, h is normally set as 0.1 of *
C       *                 sigma(j).                                             *
C       *                                                                       *
C       *       CALLED BY:              Main Program                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM1                                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:                                                *
C       *                                                                       *
C       *       CALLING SEQUENCE:       DZCALC(h,j)                             *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       H    - the increment                            *
C       *                       J    - the related random variable              *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC                                   *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
        common/xlimc/xmax(50),xmin(50),x(50)
	y = x(j)
c       write(6,*) ' h =',h
10	x(j) = y + h
        call xlim1(zr)
c       write(6,*) ' x,zr =',x(j),zr
	x(j) = y - h
        call xlim1(zl)
c       write(6,*) ' x,zl =',x(j),zl
        dz=(zr-zl)/(2.*h)
	x(j) = y
	  dzcalc = dz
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
C
      DIMENSION XA(1),YA(1)
	if (x .lt. xa(1) .or. x .gt. xa(n)) then
C assign 0 to y if x lies outside the range of xa:
	  y = 0.0
	else
	  i = 1
5	  if (x .le. xa(i)) then
C find the subregion x lies within:
	    ns = i
	  else
	    i = i + 1
	    goto 5
	  endif
C assign value to y through linear interpolation:
	  if (x .eq. xa(ns)) then
	    y = ya(ns)
	  else
	    y = ya(ns-1)+(x-xa(ns-1))*(ya(ns)-ya(ns-1))/(xa(ns)-xa(ns-1))
	  endif
	endif
      RETURN
      END
c ************************
      subroutine moment(zmin,dz,n,f,um,id)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        MOMENT                                  *
C       *                                                                       *
C       *       PURPOSE:  Calculates the mean of x(j)                           *
C       *                                                                       *
C       *       METHOD:   Integrate z*f from zmin to zmin+(n-1)dz with equal    *
C       *                 increment of dz. When id .ne. 1, it will also output  *
C       *                 standard deviation, third and fourth moments.         *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      QSF                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL MOMENT(xmin(j),dx4,nn1,gx,um,1)                         *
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
C
      dimension zz(201),tmp2(201),tmp3(201),tmp4(201),f(1),um(1)
      n1=n-1
c     write(6,*) ' density function'
c     write(6,*) (f(i),i=1,n)
      z=zmin
      do 1 i=1,n
C create the integrand:
      tmp2(i)=z*f(i)
c      write(6,*) ' z = ',z,'  z*f(z) = ',tmp2(i)
      z=z+dz
    1 continue
C numerical integration:
      call qsf(dz,tmp2,zz,n)
c     write(6,*) (zz(i),i=1,n)
C the mean:
      um(1)=zz(n)
C exit if flag for mean only:
      if(id.eq.1) go to 3
c     write(6,*) ' z  f(z)*(z-mu)**2  f(z)*(z-mu)**3  f(z)*(z-mu)**4'
      z=zmin
      do 2 i=1,n
C build up integrands for higher mements:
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
C numerical integration:
      call qsf(dz,tmp2,zz,n)
c     write(6,*) ' integration of f(z)*(z-mu)**2'
c     write(6,*) (zz(i),i=1,n)
C standard deviation:
      um(2)=sqrt(zz(n))
C numerical integration:
      call qsf(dz,tmp3,zz,n)
c     write(6,*) ' integration of f(z)*(z-mu)**3'
c     write(6,*) (zz(i),i=1,n)
C the third moment:
      um(3)=zz(n)
C numerical integration:
      call qsf(dz,tmp4,zz,n)
c     write(6,*) ' integration of f(z)*(z-mu)**4'
c     write(6,*) (zz(i),i=1,n)
C the fourth moment:
      um(4)=zz(n)
    3 continue
      return
      end
C ****************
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
C       *          CALL QSF(dx4,gx,cfx,nn1)                                     *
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
C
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
