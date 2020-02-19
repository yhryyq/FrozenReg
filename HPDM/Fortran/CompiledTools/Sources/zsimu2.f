c zsimu2.f is the source fortran code to calculate Taylor's coefficients
C up to 2nd order terms for subprogram linked to umdfl.
C REMARK: To apply for function representation in umdfl, the input RVs' means
C         should be 0.
	character*50 datatmp,datafile,dataout,empfile,denfile,rsltfile
        character*50 filename(10)
        character*7 id1(10)
        dimension epss(3),xval(201),gval(201),gx(201),cfx(201),um(5)
	common /b1/ xm(10), sgx(10) 
	common /b2/ int(10),ep(10),iy(10)
        common /b11/id
	common /xlimc/ xmax(50), xmin(50), x(50)
        dimension dzm(50),dz(50,50)
        data epss/.00135,.000233,.0000317/
        external myhandler
c        ihdl=ieee_handler('set','common',myhandler)
        call getarg(1,datatmp)
        open(8,file=datatmp,status='old')
        rewind(8)
c       read(8,*) datafile,empfile,denfile,rsltfile,in,nrv,njc,nout,l
c       read(8,1) datafile,dataout,empfile,denfile,rsltfile,in,nrv,njc,l
        read(8,311) datafile
        read(8,311) dataout
        read(8,311) empfile
        read(8,311) denfile
        read(8,311) rsltfile
c      read(8,311) zvalfile
  311 format(a50)
        read(8,*) in,nrv,njc,l
        read(8,*) int(1)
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
      in=7
      read(in,*) kopt
      do 322 j=1,nrv
      read(in,*) iy(j),xm(j),sgx(j),id1(j)
  322 continue
        eps=epss(kopt)
        aeps=1.-(eps+eps)
        a=kopt+5
        aa=a
c       if(nrv.le.3) a=8.
        a=6.
c       write(6,*) ' integration interval =',int(1),'  F(z) invasting ='
c    1 ,eps
   63 continue
c111	format(' type 1 if Norm;2 Unif;3 Expo;4 Empirical for RVs ')
        if(nrv.gt.10) call exit()
      close(7)
      iemp=0
      do 15 j=1,nrv
      if(iy(j).lt.4) go to 15
      iemp=1
c     open(8,file=empfile,status='old')
c     rewind(8)
      go to 16
  15  continue
  16  continue
        nn=(l-1)*4
        nout=l-1
        ln=l-1
        np=nn/ln
        nn1=nn+1
	do 3 j = 1,nrv
	    if (iy(j) .eq. 1) then
		xa = .70711/sgx(j)
		ep(j) = .00147 * sgx(j)
		asgx = a * sgx(j)
		xmin(j) = xm(j) - asgx / 2.0
		xmax(j) = xmin(j) + asgx
	    elseif (iy(j) .eq. 2) then
            xmin(j)=xm(j)
            xmax(j)=sgx(j)
            xm(j)=0.5*(xmax(j)+xmin(j))
            sgx(j)=(xmax(j)-xmin(j))/3.4641
		asgx = xmax(j) - xmin(j)
		ep(j) = .000245 * asgx
	    elseif (iy(j) .eq. 3) then
                xmin(j) = xm(j) - sgx(j)
                xmax(j) = xm(j) + 5.*sgx(j)
                asgx = xmax(j) - xmin(j)
                xm(j) = sgx(j)
		ep(j) = .000147 * asgx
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
        call polint(xval,gval,nout1,y,deny,deltay)
        gx(k)=deny
        y=y+dx4
    9 continue
      call add(nout1,nn1,xmin(j),xmax(j),xval,gval,dx4,gx)
      call qsf(dx4,gx,cfx,nn1)
      aeps=1.-(eps+eps)
      if(abs(cfx(nn1)-aeps).gt.0.001) then
c     write(6,*) ' area = ',cfx(nn1)
      do 46 k=1,nn1
      gx(k)=aeps/cfx(nn1)*gx(k)
   46 continue
      endif
      call moment(xmin(j),dx4,nn1,gx,um,2)
      xm(j)=um(1)
      sgx(j)=um(2)
c           xm(j)=0.5*(xmax(j)+xmin(j))
c            sgx(j)=asgx/spread
            ep(j)=0.000147*asgx
c           l=nout1
c           ln=l-1
	    else
		write(6,'(a)') ' un-spec distr'
		stop
	    endif
    3 continue
	do 25 j=1,nrv
        x(j)=xm(j)
   25   continue
        do 60 j = 1,nrv
          h=0.5*sgx(j)
          dzm(j) = dzcalc(h,j)
c       write(6,*) ' Partial wrt (',j,') is ',dzm(j)
   60   continue
        do 234 j=1,nrv
          hj=0.5*sgx(j)
        do 225 k=1,j
          hk=0.5*sgx(k)
          x(j)=xm(j)+hj
C  dz/dxk at xm(j)+hj:
          dzu=dzcalc(hk,k)
c       write(6,*) ' dzu is ',dzu
          x(j)=xm(j)-hj
C  dz/dxk at xm(j)-hj:
          dzd=dzcalc(hk,k)
c       write(6,*) ' dzd is ',dzd
C  Mixed partial wrt (k,j):
          dz(k,j)=(dzu-dzd)/2./hj
c       write(6,*) ' Mixed partial wrt (',k,',',j,') is ',dz(k,j)
C To create correct Taylor's coefficients:
        if (k .eq. j) dz(k,j)=.5*dz(k,j)
 225    continue
        x(j)=xm(j)
 234    continue
	do 35 j=1,nrv
        x(j)=xm(j)
   35   continue
	call xlim1(z0)
        open(8,file='Y000.file')
        rewind(8)
         write(8,2) nrv
	 write(8,1) z0
c       write(6,*) ' z0 is ',z0
	do 11 j=1,nrv
	 write(8,1) dzm(j)
 11     continue
	do 12 j=1,nrv 
	 do 13 k=1,j
         write(8,1) dz(k,j)
 13	continue
 12     continue
 1      format(1e15.8)
 2      format(1i2)
	close(8)
        stop
	end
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
C ***************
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
C ****************
      subroutine add(nout1,nn1,xmin,xmax,xval,gval,ddx,gx)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        ADD                                     *
C       *                                                                       *
C       *       PURPOSE:  Modify the first and last 2-4 elements of the density *
C       *                 array gx, by using the quadratic forms created from   *
C       *                 the first and last three elements of the original     *
C       *                 density array gval, respectively                      *
C       *                                                                       *
C       *       METHOD:   Use the quadratic form created from three points to   *
C       *                 the modification.                                     *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      QUADFIT                                 *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL ADD(nout1,nn1,xmin(j),xmax(j),xval,gval,dx4,gx)         *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       NOUT1  - # of elements in array gval            *
C       *                       NN1    - # of elements in array gx              *
C       *                       XMIN   - the minimum value of the RV            *
C       *                       XMAX   - the maximum value of the RV            *
C       *                       XVAL   - the corresponding x-values of gval     *
C       *                       GVAL   - the original density array             *
C       *                       DDX    - the refined increment                  *
C       *                       GX     - the refined density array              *
C       *                                                                       *
C       *          OUTPUT:      GX     - the refined density array              *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      dimension a3(3),um(3),xval(1),gval(1),gx(1)
      um(1)=xmin+ddx
      um(2)=um(1)+ddx
      um(3)=um(2)+ddx
C create quadratic form from (xval(i),gval(i)), i=1,2,3
      call quadfit(xval(1),gval(1),um(1),deny,a3)
C modify gx(i+1)
      gx(2)=deny
      gx(3)=a3(1)+um(2)*(a3(2)+um(2)*a3(3))
      gx(4)=a3(1)+um(3)*(a3(2)+um(3)*a3(3))
C do the same for the other end
      um(1)=xmax-ddx
      um(2)=um(1)-ddx
      um(3)=um(2)-ddx
      call quadfit(xval(nout1-2),gval(nout1-2),um(1),deny,a3)
      gx(nn1-1)=deny
      gx(nn1-2)=a3(1)+um(2)*(a3(2)+um(2)*a3(3))
      gx(nn1-3)=a3(1)+um(3)*(a3(2)+um(3)*a3(3))
      return
      end
C ***************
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
        write(8,*) 11111
        close(8)
      write(6,*) ' There are numerical difficulties'
      write(6,*) ' Please contact:    '
      write(6,*) '                   Jean Parks'
      call abort()
      myhandler = 1
      return
      end
      subroutine quadfit(x3,z3,x,z,a3)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        QUADFIT                                 *
C       *                                                                       *
C       *       PURPOSE:  Create a quadratic form from given three points.      *
C       *                                                                       *
C       *       METHOD:   Direct solution of linear equations.                  *
C       *                                                                       *
C       *       CALLED BY:      ADD                                             *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL QUADFIT(xval(1),gval(1),um(1),deny,a3)                  *
C       *          CALL QUADFIT(xval(nout1-2),gval(nout1-2),um(1),deny,a3)      *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       X3  - array of the x-coordinates                *
C       *                       Z3  - array of the y-coordinates                *
C       *                       X   - a given x-coordinate                      *
C       *                                                                       *
C       *          OUTPUT:      Z   - the crresponding y-coordinate for X       *
C       *                       A3  - array of the coefficients of the          *
C       *                             quadratic form.                           *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      dimension a3(1),z3(1),x3(1)
      z0=z3(1)
      z1=z3(2)
      z2=z3(3)
      x0=x3(1)
      x1=x3(2)
      x2=x3(3)
      dx=x1-x0
c     deno=(x1-x0)*(x0*x1+x2*(x2-(x1+x0)))
c     a2=(z2*(x1-x0)-z1*(x2-x0)+z0*(x2-x1))/deno
c     a1=((z1-z0)-a2*(x1-x0)*(x1+x0))/(x1-x0)
C define the quadratic form's coefficients:
      a2=0.5*(z2+z0-2.*z1)/(dx*dx)
      a1=(z1-z0)/dx-a2*(x1+x0)
      a0=z2-x2*(a1+a2*x2)
C the quadratic form:
      z=a0+x*(a1+a2*x)
      a3(1)=a0
      a3(2)=a1
      a3(3)=a2
      return
      end
C *************************
        real function dzcalc(h,j)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     DZCALC                                       *
C       *                                                                       *
C       *       PURPOSE:  Calculate the partial derivative of z with respect to *
C       *                 the random variable x(j) at the mean vector Xmean, as *
C       *                 the sensitivity coefficient.                          *
C       *                                                                       *
C       *       METHOD:   For a chosen distance h from xm(j), calculate z at    *
C       *                 xm(j)+h and xm(j)-h. Then dz is defined to be the     *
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
c       eps = 1.e-06
c       dz0 = 1.e08
c       write(6,*) ' h = ',h
c       write(6,20) ' h = ',h
        y = x(j)
        x(j) = y + h
C find z-value at the x(j)+h with other variables fixed at their mean
        call xlim1(zr)
c       write(6,*) ' x,zr =',x(j),zr
c       write(6,30) ' x,zr =',x(j),zr
        x(j) = y - h
C find z-value at the x(j)-h with other variables fixed at their mean
        call xlim1(zl)
c       write(6,*) ' x,zl =',x(j),zl
c       write(6,30) ' x,zl =',x(j),zl
C numerical differentiation
        dzcalc = (zr-zl)/h/2.
        x(j)=y
c20     format(a20,f20.15)
c30     format(a20,f20.15,3x,f20.15)
        return
        end
