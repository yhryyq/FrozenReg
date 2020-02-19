c  zprog-1-10.f:
C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:     FRate:  ( for z in data form & #RV > 1 )      *
C       *                                                                       *
C       *       PURPOSE:  Calculate failure rate with constraint(s)             *
C       *                                                                       *
C       *       METHOD:   Using user provided RV distribution info, z datafile  *
C       *                 and the constraint condition do the search and calcu- *
C       *                 lation. All z values are calculated through Lagrange  *
C       *                 interpolation.                                        *
C       *                                                                       *
C       *       CALLS:    HJP, RINTG1, HJB, HJC, POLINT, NDTR, SXPMAX, SXLXR,   *
C       *                 SMINXP, ZP, ROOT, REGION, MYHANDLER, GETZ0, MOMENT,   *
C       *                 QSF, ZREAD                                            *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B4   B5   B6     *
C       *                               B7      B8   B9   B10  YARG             *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
C  Declare interface datafiles & variables:
	character*50 datafile,denfile,rsltfile,datatmp,dataout,empfile
        character*50 varfile,filename(10)
        character*7 var(10),id1(10)
        character*4 nch(5)
	common /xlimc/xmax(50), xmin(50), x(50)
	common /b1/xm(10),sgx(10),a
	common /b2/i(10),ep(10),ix(10)
	common /b3/np,l,nn,nn1
	common /b4/lp(10),lpp(10)
	common /b5/lpn(10)
	common /b6/ddx(10),del(10),dx(10)
	common /b7/lpl(10),lplp(10),lprp(10),lpln(10)
	common /b8/nnpl(10),nnplp(10),nnpr(10),nnprp(10),exl(10),exr(10)
	common /b9/gx(201,10)
	common /b10/xl(10),xr(10)
        common /yarg/val(10),ksgn(10),phi(201),xt(201)
	dimension epss(3),um(5),cfx(201),xval(201),gval(201)
	integer*4 ieta
	data nrv,a/4, 6.0/
C  3,4,5 sigma cum probabilities:
        data epss/.00135,.000233,.0000317/
C  RV type:
        data nch/'Norm','Unif','Expo','Data','Func'/
C  Function handling Numerical Problems:
        external myhandler
        gp(a,b,c)=a*(.56422*exp(-(a*(c-b))**2))
        ihdl=ieee_handler('set','common',myhandler)
C  Read in RV, Constraint & z info:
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
c   read z-data and modify them
        call zread
c
        read(8,*) (i(j),j=1,njc)
        close(8)
        if(nrv.gt.10) call exit()
        open(8,file=empfile,status='old')
        rewind(8)
        read(8,*) (filename(j),j=1,nrv)
        close(8)
      call getarg(2,varfile)
      open(8,file=varfile)
      rewind(8)
      do 44 j=1,nrv
      read(8,*) var(j)
   44 continue
      close(8)
        open(7,file=datafile,status='old')
        rewind(7)
        open(9,file=rsltfile)
        open(11,file=dataout)
c      in=7
      read(7,*) kopt
      do 322 j=1,nrv
      read(7,*) ix(j),xm(j),sgx(j),id1(j)
  322 continue
      close(7)
C  Write out RV info in new format:
      write(11,*) ' '
      write(11,*) '     RV              Mean(or Xmin)    Sigma(or Xmax) 
     1 Type'
      write(11,*) ' ----------------------------------------------------
     1-----'
      do 61 j=1,nrv
      jj=ix(j)
      if(j.le.9) then
        if (jj.eq.4) then
          write(11,123) j,var(j),xm(j),sgx(j),nch(jj),filename(j)
        else
          write(11,23) j,var(j),xm(j),sgx(j),nch(jj)
        endif
      else
        if (jj.eq.4) then
          write(11,129) j,var(j),xm(j),sgx(j),nch(jj),filename(j)
        else
          write(11,29) j,var(j),xm(j),sgx(j),nch(jj)
        endif
      endif
   61 continue
   23 format('  x0',i1,' = ',a8,2e18.7,a6)
  123 format('  x0',i1,' = ',a8,2e18.7,a6,'(',a10,')')
  129 format('  x',i2,' = ',a8,2e18.7,a6,'(',a10,')')
   29 format('  x',i2,' = ',a8,2e18.7,a6)
      write(11,*) ' '
      close(11)
      a=8.
   50 continue
   65 continue
C  Get constraint constant(s) and id(s) (-1 if '>'; +1 if '<'):
      call getz0(denfile,ksgn,val)
      do 99 j=1,njc
      val(j)=ksgn(j)*val(j)
   99 continue
C  Check for existence of DataType RV:
c      iemp=0
c     do 15 j=1,nrv
c     if(ix(j).lt.4) go to 15
c     iemp=1
c     go to 16
c  15 continue
c  16 continue
C  Assign #'s of various sizes of sub-intervals:
        nn=(l-1)*4
	ln = l - 1
	np = nn / ln
	nn1 = nn + 1
	do 3 j = 1,nrv
        x(j)=xm(j)
C    For Normal Distribution:
	  if (ix(j).eq. 1) then
C   (no)   internally, use 4 sigma normal distribution:
	    asgx = a * sgx(j)
	    xmin(j) = xm(j) - asgx / 2.0
	    xmax(j) = xmin(j) + asgx
	    xa = .70711/sgx(j)
C    For Uniform Distribution:
	  elseif (ix(j) .eq. 2) then
	    xmin(j) = xm(j)
	    xmax(j) = sgx(j)
	    xm(j) = (xmax(j)+xmin(j))/2.
	    sgx(j) = (xmax(j)-xmin(j))/3.4641
	    asgx = xmax(j)-xmin(j)
C    For Exponential Distribution:
	  elseif (ix(j) .eq. 3) then
C      internally, use 6.61 sigma for exponential distribution:
            xmin(j)=xm(j)-sgx(j)
            xmax(j)=xm(j)+5.61*sgx(j)
            asgx=xmax(j)-xmin(j)
C      modify here for the density function zp (not a good fix):
            xm(j)=sgx(j)
C    For internal Data Type Distribution (Data,Func):
	  elseif (ix(j) .le. 5) then
            open(8,file=filename(j),status='old')
            rewind(8)
c    The "spread" below is actually the "6," the first #
c         in type 4 dataset
	    read(8,*) spread,xmin(j),xmax(j),nout1
	    xm(j) = (xmax(j)+xmin(j))/2.
	    sgx(j) = (xmax(j)-xmin(j))/spread
	    asgx = xmax(j)-xmin(j)
C      read in density array:
	    do 1 k = 1, nout1
	      read(8,*) xval(k),gval(k)
1	    continue
            close(8)
C    Dummy case (segmented):
          elseif ( ix(j) .eq. 6) then
           open(8,file=filename(j),status='old')
           rewind(8)
           read(8,*) spread,xmin(j),xmax(j),nout1
           do 21 k = 1,nout1
            read(8,*) xval(k),gval(k)
   21      continue
           close(8)
      xm(j)=(xmax(j)+xmin(j))/2.
      sgx(j)=(xmax(j)-xmin(j))/spread
      asgx=xmax(j)-xmin(j)
	  else
               open(8,file='R000.exit')
               rewind(8)
               write(8,'(a )')' unknown distr '
               close(8)
	    stop
	  endif
            xl(j)=xmin(j)
            xr(j)=xmax(j)
	    ep(j) = .0001 * sgx(j)
C  Assign various sizes of sub-intervals:
	    dx(j) = asgx / ln
	    ddx(j) = asgx / nn
	    del(j) = ddx(j) / 2.0
	    y = xmin(j)
C  Create finer density array:
	    do 2 k = 1, nn1
	      if (ix(j) .eq. 1) then
		gx(k,j) = gp(xa, xm(j), y)
	      elseif (ix(j) .eq. 2) then
		gx(k,j) = 1./(xmax(j)-xmin(j))
	      elseif (ix(j) .eq. 3) then
                ye=y-xmin(j)
                gx(k,j) = exp(-ye/xm(j))/xm(j)
       elseif ( ix(j) .le. 5 ) then
C    linear interpolation:
        if (y .gt. xval(nout1)) y=xval(nout1)
 	call polint(xval,gval,nout1,y,deny,deltay)
 	gx(k,j) = deny
              elseif ( ix(j) .eq. 6) then
               if ( nn1.eq.nout1) then
                  gx(k,j)=gval(k)
               else
c    linear interpolation:
        if (y .gt. xval(nout1)) y=xval(nout1)
                  call polint(xval,gval,nout1,y,deny,deltay)
                  gx(k,j)=deny
               endif
              else
	      endif
		y = y + ddx(j)
2	    continue
            if(ix(j).ge.4) then
            kopt=spread+.1-5.
            aeps=1.-2.*epss(kopt)
c           call add(nout1,nn1,xmin(j),xmax(j),xval,gval,ddx(j),gx(1,j))
C    get the whole array of cum function cfx:
            call qsf(ddx(j),gx(1,j),cfx,nn1)
C    adjust density to give total cum density to be 1:
            do 46 k=1,nn1
            gx(k,j)=1./cfx(nn1)*gx(k,j)
   46 continue
C  Call subroutine moment:
            call moment(xmin(j),ddx(j),nn1,gx(1,j),um,1)
C  to get the mean:
            xm(j)=um(1)
            endif
C  Close DataFile in case of DataType RV:
cc      if(iemp.eq.1) close(8)
3	continue
c  
C  Call density function fdenf to get cum probability:
        s=fdenf()
C  Transform into failure rate per million:
	ieta = 1.0e6 * s
C  Write out the result:
60    format(1x,76('*')//25x,'FAILURE RATE = ',i7,'/10**6'//1x,76('*'))
        write(9,60) ieta
        close(9)
	stop
	end
c  ***********
	subroutine hjp(m,z,h)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        HJP                                     *
C       *                                                                       *
C       *       PURPOSE:  Refine the iterated integral array z at the m-th RV   *
C	*		  level to a new array h, from xmin(m) to a designated  *
C	*		  point xp.                                             *
C       *                                                                       *
C       *       METHOD:   Use linear interpolation.                             *
C       *                                                                       *
C       *       CALLED BY:      SMINXP                                          *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL HJP(m,z(1,m-1),h)                                       *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   -  the random variable index                *
C	*			Z   -  the iterated integral array up to m      *
C       *                                                                       *
C       *          OUTPUT:      H   -  the refined array                        *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          B3   B4                         *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /b3/np,l,nn,nn1
	common /b4/lp(10),lpp(10)
	dimension h(201),z(51),dh(51)
C initialize array h
	h(1)=z(1)
	do 2 j=2,lpp(m)
	    j1=j-1
	    jp=(j1-1)*np+2
	    jpp=j1*np
C the increment unit for each subinterval
	    dh(j1)=(z(j)-z(j1))/np
C add np-1 refined elements
	    do 3 k = jp,jpp
		h(k)=h(k-1)+dh(j1)
3	    continue
C pass on to next subinterval
	    h(jpp+1)=z(j)
2	continue
	return
	end
c  **********
	real function rintg1(m,n,dt,gh)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     RINTG1                                       *
C       *                                                                       *
C       *       PURPOSE:  Integrate the density function gh from xmin(m) to xp  *
C       *                 with width dt=(xp-xmin(m)).                           *
C       *                                                                       *
C       *       METHOD:   Numerical integration by linear interpolation.        *
C       *                                                                       *
C       *       CALLED BY:              SMINXP                                  *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        (NONE)                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       RINTG1(m,nnp(m),dt(m),gxh(1,m))         *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   - the random variable index                 *
C       *                       N   - [dt/ddx(m)]+1                             *
C       *                       DT  - the distance from xmin(m) to xp           *
C       *                       GH  - the density function                      *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  B6                                      *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /b6/ddx(10),del(10),dx(10)
	dimension gh(201)
	nq=n-1
	ex=dt-nq*ddx(m)
	if (n.eq.1) then
C if the region lies within the first subinterval:
            rintg1=(2*gh(1)+(gh(2)-gh(1))*ex/ddx(m))*ex/2
        else
C linear interpolation for the right end-point of the region
            xg=gh(n)+(gh(n+1)-gh(n))*ex/ddx(m)
            s=0.0
            do 2 l = 1, nq
C the area of the left regular region
                s=s+ddx(m)*(gh(l+1)+gh(l))/2.
2           continue
C the total numerical integration
	    rintg1=s+ex*(gh(n)+xg)/2.
	endif
	return
	end
c  ********
	subroutine hjb(m,z,h)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        HJB                                     *
C       *                                                                       *
C       *       PURPOSE:  Refine the iterated integral array z at the m-th RV   *
C       *                 level to a new array h, from a designated point xp    *
C	*                 to xmax(m)                                            *
C       *                                                                       *
C       *       METHOD:   Use linear interpolation.                             *
C       *                                                                       *
C       *       CALLED BY:      SXPMAX                                          *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL HJB(m,z(1,m-1),h)                                       *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   -  the random variable index                *
C       *                       Z   -  the iterated integral array up to m      *
C       *                                                                       *
C       *          OUTPUT:      H   -  the refined array                        *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          B3   B4   B5                    *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /b3/np,l,nn,nn1
	common /b4/lp(10),lpp(10)
	common /b5/lpn(10)
	dimension h(201),z(51),dh(51)
C initialize array h
	h(lpn(m)*np+1)=z(lp(m))
	do 2 j=lpp(m),l
	    j1=j-1
	    jp=(j1-1)*np+2
	    jpp=j1*np
C add np-1 refined elements
	    do 3 k = jp,jpp
C the increment unit for the subinterval
		dh(j1)=(z(j)-z(j1))/np
		h(k)=h(k-1)+dh(j1)
3	    continue
C pass on to next subinterval
	    h(jpp+1)=z(j)
2	continue
	return
	end
c  ********
	subroutine hjc(m,z,h)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        HJC                                     *
C       *                                                                       *
C       *       PURPOSE:  Refine the iterated integral array z at the m-th RV   *
C       *                 level to a new array h, from xl(m) to xr(m)           *
C       *                                                                       *
C       *       METHOD:   Use linear interpolation.                             *
C       *                                                                       *
C       *       CALLED BY:      SXLXR                                           *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL HJC(m,z(1,m-1),h)                                       *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   -  the random variable index                *
C       *                       Z   -  the iterated integral array up to m      *
C       *                                                                       *
C       *          OUTPUT:      H   -  the refined array                        *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          B3   B7                         *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /b3/np,l,nn,nn1
	common /b7/lpl(10),lplp(10),lprp(10),lpln(10)
	dimension h(201),z(51),dh(51)
C initialize array h
	h(lpln(m)*np+1)=z(lpl(m))
	do 2 j=lplp(m),lprp(m)
	    j1=j-1
	    jp=(j1-1)*np+2
	    jpp=j1*np
C add np-1 refined elements
	    do 3 k = jp,jpp
C the increment unit for the subinterval
		dh(j1)=(z(j)-z(j1))/np
		h(k)=h(k-1)+dh(j1)
3	    continue
C pass on to next subinterval
	    h(jpp+1)=z(j)
2	continue
	return
	end
c  **********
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
C       *          DUMMY:       DY                                              *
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
5         if (x .le. xa(i)) then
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
c **************
        SUBROUTINE NDTR(X,P,D)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        NDTR                                    *
C       *                                                                       *
C       *       PURPOSE:  Subroutine NDTR returns the cumulative probability P  *
C       *                 and the probabilty density D at the point X for the   *
C       *                 standardized normal distribution                      *
C       *                                                                       *
C       *       METHOD:   Use the known formulae for the calculation            *
C       *                                                                       *
C       *       CALLED BY:      ZP                                              *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL NDTR (ub,pb,db)                                         *
C       *          CALL NDTR (ua,pa,da)                                         *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       X   - the designated point                      *
C       *                                                                       *
C       *          OUTPUT:      P   - the cumulative probability at X           *
C       *                       D   - the probability density at X              *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************

      AX=ABS(X)
	if (ax .gt. 6.0) then
	    d = 0.0
	    if (x .gt. 0.0) then
		p = 1.0
	    else
		p = 0.0
	    endif
	    return
	endif
      T=1.0/(1.0+.2316419*AX)
C the density value for x
      D=0.3989423*EXP(-X*X/2.0)
C the cumulative probability at |x|
      P = 1.0 - D*T*((((1.330274*T - 1.821256)*T + 1.781478)*T -
     1  0.3565638)*T + 0.3193815)
      IF(X)1,2,2
C the cumulative probability at x when x < 0
    1 P=1.0-P
    2 RETURN
      END
c  ***********
	real function sxpmax(xp,m,zpp)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SXPMAX                                       *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability up to the random      *
C	*		  variable x(m) from the given point xp to xmax(m).     *
C       *                                                                       *
C       *       METHOD:   Properly determine the interval for numerical inte-   *
C       *                 gration and refine the density function. Then call    *
C       *                 RINTG1B for integration.                              *
C       *                                                                       *
C       *       CALLED BY:              ZP[2-9]                                 *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      HJB                                     *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG1B                                 *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SXPMAX(xl(2),2,zp)...                   *
C	*				SXPMAX(xl(9),9,zp(8))                   *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       XP  - the designated point                      *
C	*			M   - the random variable index                 *
C	*			ZPP - the density function                      *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B4   B5   B6   B9     *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b2/i(10),ep(10),ix(10)
	common /b3/np,l,nn,nn1
	common /b4/lp(10),lpp(10)
	common /b6/ddx(10),del(10),dx(10)
	common /b9/gx(201,10)
	common /b5/lpn(10)
	dimension gxh(201,10),z(51,49),h(201),dt(10),nnp(10),nnpp(10)
C adjust xp to make integration over well-defined region
	if (xp .le. xmin(m)) xp = xmin(m) + ep(m)
	dt(m) = xmax(m) - xp
	dtp = xp - xmin(m)
	lp(m) = dtp / dx(m) + 1
	lpn(m) = lp(m) - 1
	lpp(m) = lp(m) + 1
	nnp(m) = dtp / ddx(m) + 1
	nnpp(m) = nnp(m) + 1
	x(m) = xmin(m) + lpn(m) * dx(m)
C create the density array z
	do 2 jm = lp(m), l
	    z(jm,m-1) = zpp()
	    x(m) = x(m) + dx(m)
2	continue
C refine z into h
	call hjb(m,z(1,m-1),h)
C combine into m-th RV density function
	do 3 k = nnp(m), nn1
3	    gxh(k,m) = h(k) * gx(k,m)
C numerical integration
	sxpmax =  rintg1b(m,nnp(m),dt(m),gxh(1,m))
	return
	end
c  ***********
	real function sxlxr(m,zpp)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SXLXR                                        *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability up to the random      *
C	*                 variable x(m) from xl(m) to xr(m).                    *
C       *                                                                       *
C       *       METHOD:   Properly determine the interval for numerical inte-   *
C       *                 gration and refine the density function. Then call    *
C       *                 RINTG1C for integration.                              *
C       *                                                                       *
C       *       CALLED BY:              ZP[2-9]                                 *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      HJC                                     *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG1C                                 *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SXLXR(2,zp) ... SXLXR(9,zp8)            *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   - the random variable index                 *
C       *                       ZPP - the density function                      *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B6   B7   B8   B9   B10         *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b6/ddx(10),del(10),dx(10)
	common /b7/lpl(10),lplp(10),lprp(10),lpln(10)
	common /b8/nnpl(10),nnplp(10),nnpr(10),nnprp(10),exl(10),exr(10)
	common /b9/gx(201,10)
	common /b10/xl(10),xr(10)
	dimension gxh(201,10),z(51,49),h(201),lpr(4)
C the size of the region left to xr
	dtr = xr(m) - xmin(m)
C the size of the region left to xl
	dtl = xl(m) - xmin(m)
	lpr(m) = dtr / dx(m) + 1
	lpl(m) = dtl / dx(m) + 1
	lprp(m) = lpr(m) + 1
	lpln(m) = lpl(m) - 1
	lplp(m) = lpl(m) + 1
	nnpr(m) = dtr / ddx(m) + 1
	nnprp(m) = nnpr(m) + 1
	nnpl(m) = dtl / ddx(m) + 1
	nnplp(m) = nnpl(m) + 1
C extra length on the left end, within the region
	exl(m) = nnpl(m) * ddx(m) + xmin(m) - xl(m)
C extra length on the right end, within the region
	exr(m) = xr(m) - (nnpr(m)-1) * ddx(m) - xmin(m)
	x(m) = xmin(m) + lpln(m) * dx(m)
C create the density array z
	do 2 jm = lpl(m), lprp(m)
	    z(jm,m-1) = zpp()
	    x(m) = x(m) + dx(m)
2	continue
C refine z into h
	call hjc(m,z(1,m-1),h)
C combine into m-th RV density function
	do 3 k = nnpl(m), nnprp(m)
3	    gxh(k,m) = h(k) * gx(k,m)
C the region lies within a same subinterval:
	if (nnpr(m) .eq. nnpl(m)) then
	    sl = ((gxh(nnplp(m),m)-(gxh(nnplp(m),m)-gxh(nnpl(m),m))
     1  * exl(m)/ddx(m))+gxh(nnplp(m),m))*exl(m)/2.0
	    sr = ((gxh(nnpr(m),m)+(gxh(nnprp(m),m)-gxh(nnpr(m),m))
     1  * exr(m)/ddx(m))+gxh(nnpr(m),m))*exr(m)/2.0
	    s1 = (gxh(nnprp(m),m)+gxh(nnpl(m),m))*ddx(m)/2.0
	    sxlxr = sl + sr - s1
C otherwise, numerical integration
	else
	    sxlxr = rintg1c(m,gxh(1,m))
	endif
	return
	end
c  ***********
	real function sminxp(xp,m,zpp)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SMINXP                                       *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability up to the random      *
C       *                 variable x(m) from xmin(m) to a given point xp.       *
C       *                                                                       *
C       *       METHOD:   Properly determine the interval for numerical inte-   *
C       *                 gration and refine the density function. Then call    *
C       *                 RINTG1 for integration.                               *
C       *                                                                       *
C       *       CALLED BY:              ZP[2-9]                                 *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      HJP                                     *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG1                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP(xl(2),2,zp)...                   *
C       *                               SMINXP(xl(9),9,zp(8))                   *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       XP  - the designated point                      *
C       *                       M   - the random variable index                 *
C       *                       ZPP - the density function                      *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B4   B6   B9          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b2/i(10),ep(10),ix(10)
	common /b3/np,l,nn,nn1
	common /b4/lp(10),lpp(10)
	common /b6/ddx(10),del(10),dx(10)
	common /b9/gx(201,10)
	dimension gxh(201,10),z(51,49),h(201),dt(10),nnp(10),nnpp(10)
C adjust xp to make integration over well-defined region
	if (xp .ge. xmax(m)) xp = xmax(m) - ep(m)
	dt(m) = xp - xmin(m)
	lp(m) = dt(m) / dx(m) + 1
	lpp(m) = lp(m) + 1
	nnp(m) = dt(m) / ddx(m) + 1
	nnpp(m) = nnp(m) + 1
	x(m) = xmin(m)
C create the density array z
	do 2 jm = 1, lpp(m)
	    z(jm,m-1) = zpp()
	    x(m) = x(m) + dx(m)
2	continue
C refine z into h
	call hjp(m,z(1,m-1),h)
C combine into m-th RV density function
	do 3 k = 1, nnpp(m)
3	    gxh(k,m) = h(k) * gx(k,m)
C numerical integration
	sminxp =  rintg1(m,nnp(m),dt(m),gxh(1,m))
	return
	end
c   zp routine used in prog-1-4.f
c ****************
	real function zp()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP                                           *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C	*		  the random variable x(1) only, other variables are    *
C	*		  fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the density function of x(1) over related   *
C       *                 interval(s).                                          *
C       *                                                                       *
C       *       CALLED BY:              SMINX   SMINXP   SXPMAX   SXLXR         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM1   REGION   NDTR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZPA                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINX(2,zp)                             *
C	*				SMINXP(xr(2),2,zp)                      *
C	*				SXPMAX(xl(2),2,zp)                      *
C	*				SXLXR(2,zp)                             *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       	(NONE)                                  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B10   YARG       *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************

	common /xlimc/xmax(50),xmin(50),x(50)
	common /b1/xm(10),sgx(10),spd
	common /b2/i(10),ep(10),ix(10)
        common /b3/np,l,nn,nn1
	common /b10/xl(10),xr(10)
        common /yarg/phi0(10),ksgn(10),phi(201),xt(201)
        ddx=(xmax(1)-xmin(1))/nn
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(1)+(ii-1)*ddx
C    varying only x(1) along the endpoints
        xt(ii)=xts
       x(1)=xts
C    call the user fuction to calculate phi(ii)
       call xlim1(phi(ii))
   10 continue
C assign mean back to x(1)
       x(1)=xm(1)
C determine the number of the allowable interval(s) and the endpoints
       call region(nn1,xt,phi,phi0(1),i(1),xl(1),xr(1))
	if (xr(1) .ge. xmax(1)) xr(1) = xmax(1)
	if (xl(1) .le. xmin(1)) xl(1) = xmin(1)
C the number of interval(s) is 1:
	if (i(1) .eq. 1) then
	 if(xr(1).le.xmin(1).or.xl(1).ge.xmax(1).or.xl(1).eq.xr(1))then
		zp = 0.0
	  elseif ((xl(1).le.xmin(1)).and.(xr(1).ge.xmax(1))) then
		zp = 1.0
	  else
C         normal distribution:
	      if (ix(1) .eq. 1) then
                if (xr(1).ge.xmax(1)) then
                   pb=1.0
                else
	          ub = (xr(1) - xm(1)) / sgx(1)
C            calculate the normal distribution probability:
	          call ndtr(ub,pb,db)
                endif
                if (xl(1).le.xmin(1)) then
                  pa=0.
                else
	          ua = (xl(1) - xm(1)) / sgx(1)
	          call ndtr(ua,pa,da)
                endif
	        zp = pb - pa
C         uniform distribution:
	      elseif (ix(1) .eq. 2) then
	        zp = (xr(1)-xl(1))/(xmax(1)-xmin(1))
C         exponential distribution:
	      elseif (ix(1) .eq. 3) then
                xl(1)=xl(1)-xmin(1)
                xr(1)=xr(1)-xmin(1)
                zp =(exp(-xl(1)/xm(1)) - exp(-xr(1)/xm(1)))/
     1                .998653
C         empirical distribution:
              elseif (ix(1) .eq. 4 ) then
                zp=zpa(i(1))
              elseif ( ix(1) .eq. 5) then
                zp=zpa(i(1))
              elseif ( ix(1) .eq. 6) then
                zp=zpa(i(1))
	      else
               open(8,file='R000.exit')
               rewind(8)
               write(8,'(a )')' unknown distr for X1 '
               close(8)
c	        write(6,'(a )')' unknown distr for X1 '
	        stop
	      endif
	  endif
C the number of interval(s) is 2:
	else
	    if ((xr(1) .le. xmin(1)) .or. (xl(1) .ge. xmax(1))) then
		zp = 1.0
	    elseif ((xl(1).le.xmin(1)).and.(xr(1).ge.xmax(1))) then
		zp = 0.0
	    else
C         normal distribution:
	      if (ix(1) .eq. 1) then
		    if (xr(1) .ge. xmax(1)) then
			pb = 0.0
		    else
			ub = (xr(1) - xm(1)) / sgx(1)
C            calculate the normal distribution probability:
			call ndtr(ub,pb,db)
		    endif
		    if (xl(1) .le. xmin(1)) then
			pa = 0.0
		    else
			ua = (xl(1) - xm(1)) / sgx(1)
C            calculate the normal distribution probability:
			call ndtr(ua,pa,da)
		    endif
		    zp = 1.0 - pb + pa
C         uniform distribution:
	      elseif (ix(1) .eq. 2) then
	        zp = 1.-(xr(1)-xl(1))/(xmax(1)-xmin(1))
C         exponential distribution:
	      elseif (ix(1) .eq. 3) then
                xl(1)=xl(1)-xmin(1)
                xr(1)=xr(1)-xmin(1)
                zp = 1.-(exp(-xl(1)/xm(1)) + exp(-xr(1)/xm(1)))/
     1                .998653
C         empirical distribution:
              elseif ( ix(1) .eq. 4) then
                zp=zpa(i(1))
              elseif ( ix(1) .eq. 5) then
                zp=zpa(i(1))
              elseif ( ix(1) .eq. 6) then
                zp=zpa(i(1))
	      else
               open(8,file='R000.exit')
               rewind(8)
               write(8,'(a )')' unknown distr for X1 '
               close(8)
c	        write(6,'(a )')' unknown distr for X1 '
	        stop
	      endif
	    endif
	endif
	return
	end
C *********************
C
        subroutine root(x2,x1,phi2,phi1,phi0,xt)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        ROOT                                    *
C       *                                                                       *
C       *       PURPOSE:  Find the root x for the linear equation y=a+bx formed *
C       *                 from two given points in a plane.                     *
C       *                                                                       *
C       *       METHOD:   Solving the linear equation                           *
C       *                                                                       *
C       *       CALLED BY:      REGION                                          *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL ROOT (x2,x1,phi2,phi1,phi0s,xt)                         *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       X2    - x coordinate of a given point           *
C       *                       X1    - x coordinate of another given point     *
C       *                       PHI2  - y coordinate of the first point         *
C       *                       PHI1  - y coordinate of the second point        *
C       *                       PHI0  - an arbitrary given y coordinate         *
C       *                                                                       *
C       *          OUTPUT:      XT    - the x coordinate corresponding to PHI0  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
c     given two points (x1,phi1), (x2,phi2) and phi0
c     set up the linear equation coefficients and solve for xt
      dx=x2-x1
      b=(phi2-phi1)/dx
      a=phi2-b*x2
      xt=(phi0-a)/b
      return
      end
C ***********************
C
        subroutine region(kk,x,phi,phi0,i,xll,xrr)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        REGION                                  *
C       *                                                                       *
C       *       PURPOSE:  Find at most two intervals within [xmin,xmax] for     *
C       *                 distribution integration:                             *
C       *                   if i=1, one interval is determined: [xll,xrr]       *
C       *                   if i=2, two intervals are found:                    *
C       *                       [xmin,xll] and [xrr,xmax]                       *
C       *                 It will cause exit from the program while other types *
C       *                 are found.                                            *
C       *                                                                       *
C       *       METHOD:   Use the data points (x,phi)'s to determine the region *
C       *                 below phi0.                                           *
C       *                                                                       *
C       *       CALLED BY:              ZP   ZP[2-9]                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      ROOT                                    *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL REGION (nn1,xt,phi,phi0(1),i(1),xl(1),xr(1)) ...        *
C       *          CALL REGION (nn1,xt,phi,phi0(9),i(9),xl(9),xr(9))            *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       KK     - # of data points                       *
C       *                       X,PHI  - data points (in pairs)                 *
C       *                       PHI0   - constraint constant                    *
C       *                                                                       *
C       *          OUTPUT:      I      - # of intervals determined              *
C       *                       XLL    - first endpoint determined              *
C       *                       XRR    - second endpoint determined             *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
c    kk = # of data points
c    x,phi = data points ( total # of pair = kk )
c    phi0 = constraint constant
c    i = # of region found with phi value <= phi0 (i <= 2 allowable)
c    xl,xr = starting x and ending x of region with phi <= phi0
c            ( total # of pair = i )
c    i = 0, no region been found with phi value = phi0
      dimension x(1),phi(1),xl(10),xr(10)
C # of allowable intervals found
      i=0
C # of roots(interval endpoinds) found
      ilr = 0
c iq=2, phi value > phi0
      iq=2
      if(phi(1).le.phi0) then
c iq=1, phi value <= phi0
      iq=1
      i=1
      xl(1)=x(1)
      endif
      do 100 k=1,kk-1
      phi2=phi(k+1)
      phi1=phi(k)
      x2=x(k+1)
      x1=x(k)
      go to (110,120),iq
  110 continue
      if(phi2.le.phi0) go to 100
C find xt whose linearly interpolated phi value is phi0
      call root(x2,x1,phi2,phi1,phi0,xt)
      xr(i)=xt
      ilr = ilr + 1
      i=i+1
      iq=2
      go to 100
  120 continue
      if(phi2.gt.phi0) go to 100
C find xt whose linearly interpolated phi value is phi0
      call root(x2,x1,phi2,phi1,phi0,xt)
      if(i.eq.0) i=1
      iq=1
      xl(i)=xt
      ilr = ilr + 1
  100 continue
c     if (ilr .gt. 2) go to 400
      if (ilr .gt. 2) then
         i=ilr
         goto 200
      endif
      if(iq.eq.1) xr(i)=x(kk)
      if(iq.eq.2) i=i-1
      if(i.ne.-1) go to 200
      i=1
      sgn=sign(1.,x(1))
      xr(1)=(1.-.05*sgn)*x(1)
      xl(1)=(1.-.1*sgn)*x(1)
  200 continue
      if(i.eq.1) then
         xll=xl(1)
         xrr=xr(1)
      elseif(i.eq.2) then
         xll=xr(1)
         xrr=xl(2)
      else
 400  continue
c        write(6,*) ' more than 2 roots found, exit'
c  3 or more roots were found during one particular integration region finding.
c  Computation is stopped at this point for main program. (TAVA will proceed to
c  do sensitivity analysis, which may also encounter similar situation). Any
c  results obtained and shown on screen are ok.
      open(8,file='R000.exit')
      rewind(8)
      write(8,*) '*** Rare difficulty encountered (see manual,PART B).'
      write(8,*) '    Any results shown on screen are ok. '
      close(8)
c      write(6,*) ' '
c      write(6,*) '*** Rare difficulty encountered (see manual,PART B).'
c      write(6,*) '    Any results shown on screen are ok. '
c      write(6,*) ' '
c      write(6,*) ' '
c      write(6,*) '*** Please ignore the following system message: '
c      write(6,*) ' '
c     write(6,*) ' # of roots =',i
c        write(6,*) i,(xl(k),xr(k),k=1,i)
         call exit()
      endif
      return
      end
c **************
        integer function myhandler(sig,code,context)
C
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
C
      integer sig,code,context(5)
      open(8,file='R000.exit')
      rewind(8)
      write(8,*) '*** Numerical difficulties encountered;'
      write(8,*) '*** Please contact Jean Parks '
      close(8)
      call abort()
      myhandler = 1
      return
      end
c **************
C
        subroutine getz0(filename,ksgn,val)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        GETZ0                                   *
C       *                                                                       *
C       *       PURPOSE:  Get the array of constraint constant(s) together with *
C       *                 their id's (-1 if '>'; +1 if '<'), from R000.tp3      *
C       *                                                                       *
C       *       METHOD:   Read from R000.tp3 and, then assign valus & id.       *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL GETZ0(denfile,ksgn,z0)                                  *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       FILENAME   -  R000.tp3                          *
C       *                                                                       *
C       *          OUTPUT:      KSGN       -  array of the id's                 *
C       *                       VAL        -  array of the constraint constants *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
      dimension ksgn(1),val(1)
      character*3 ch1
      character*1 ch2
      character*50 filename
C open R000.tp3
      open(8,file=filename,status='old')
      rewind(8)
      i=0
   20 continue
C read one line from R000.tp3
      read(8,*,end=10) ch1,ch2,data
      i=i+1
      id=-1
      if(ch2.eq.'<') id=1
C assign value and id:
      val(i)=data
      ksgn(i)=id
      go to 20
   10 continue
      close(8)
      return
      end
C *******************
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
C       *          CALL MOMENT(xmin(j),ddx(j),nn1,gx(1,j),um,1)                 *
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
      z=zmin
      do 1 i=1,n
C create the integrand
      tmp2(i)=z*f(i)
      z=z+dz
    1 continue
C numerical integration
      call qsf(dz,tmp2,zz,n)
C the mean:
      um(1)=zz(n)
C exit if flag for mean only
      if(id.eq.1) go to 3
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
      z=z+dz
    2 continue
C numerical integration
      call qsf(dz,tmp2,zz,n)
C standard deviation:
      um(2)=sqrt(zz(n))
C numerical integration
      call qsf(dz,tmp3,zz,n)
C the third moment:
      um(3)=zz(n)
C numerical integration
      call qsf(dz,tmp4,zz,n)
C the fourth moment:
      um(4)=zz(n)
    3 continue
      return
      end
C *****************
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
