c  zprog-1-1d.f:
C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:     FRate:  ( z in data forma & 1 RV )            *
C       *                                                                       *
C       *       PURPOSE:  Calculate failure rate for 1 RV with 1 constraint     *
C       *                                                                       *
C       *       METHOD:   Using user provided RV distribution info, z datafile  *
C       *                 and the constraint condition do the search and calcu- *
C       *                 lation. All z values are calculated through Lagrange  *
C       *                 interpolation.                                        *
C       *                                                                       *
C       *       CALLS:    NDTR, ZZP, ROOT, REGION, RINTG1, POLINT, MYHANDLER,   *
C       *                 GETZ0, MOMENT, QSF, ZAMODIFY                          *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B6   B9   B10    *
C       *                               B11     YARG                            *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
C  Declare interface datafiles & variables:
	character*50 datatmp,datafile,dataout,empfile,denfile,rsltfile
        character*50 varfile,filename(10)
        character*7 var(10),id1(10)
        character*4 nch(5)
        parameter (maxvar=1)
        parameter (numz=3**maxvar)
        dimension zdata(numz),zlow(maxvar),zmid(maxvar),zhigh(maxvar)
        dimension um(5),cfx(201),epss(3),xval(201),gval(201)
        common /zadata1/ zlow
        common /zadata2/ zmid
        common /zadata3/ zhigh
        common /zadata4/ zdata
	common /b1/ xm(10), sgx(10) 
	common /b2/ int(10),ep(10),iy(10)
	common /b3/ np,l,nn,nn1
	common /b6/ ddx(10),del(10),dx(10)
        common /b9/ gx(201,10)
	common /b10/ xl(10),xr(10)
        common /b11/ id,ilr,iq,itype
	common /xlimc/ xmax(50), xmin(50), x(50)
        common /yarg/val(10),ksgn(10),phi(201),xt(201)
C  ZZP computes cum probability; myhandler handles Numerical Problems:
        external zzp,myhandler
C  3,4,5 sigma cum probabilities:
        data epss/.00135,.000233,.0000317/
C  RV type:
        data nch/'Norm','Unif','Expo','Data','Func'/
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
        read(8,*) int(1)
        close(8)
C   Read in z datafile info:
        open(9,file='R000za.file',status='old',err=38)
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. nrv) then
         open(8,file='R000.exit')
         rewind(8)
         write(8,*) '  Incompatible number of variables! '
         close(8)
         stop
        endif
        do 37 j=1,nrv
        read(9,*) zlow(j),zmid(j),zhigh(j)
  37    continue
        read(9,*) (zdata(j),j=1,3**nrv)
        close(9)
C   Call ZAMODIFY to create Lagrange coefficients:
        call zamodify
  38    continue
        open(8,file=empfile,status='old')
        rewind(8)
        read(8,*) (filename(j),j=1,nrv)
        close(8)
c       write(6,*) (filename(j),j=1,nrv)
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
c       write(6,*) ' nrv =',nrv
      in=7
      read(in,*) kopt
      do 322 j=1,nrv
      read(in,*) iy(j),xm(j),sgx(j),id1(j)
  322 continue
C  Write out RV info in new format:
      write(11,*) ' '
      write(11,*) '     RV              Mean(or Xmin)    Sigma(or Xmax) 
     1 Type'
      write(11,*) ' ----------------------------------------------------
     1-----'
      do 61 j=1,nrv
      jj=iy(j)
      if (jj .eq. 4) then
      write(11,123) j,var(j),xm(j),sgx(j),nch(jj),filename(j)
      else
      write(11,23) j,var(j),xm(j),sgx(j),nch(jj)
      endif
   61 continue
   23 format('  x0',i1,' = ',a8,2e18.7,a6)
  123 format('  x0',i1,' = ',a8,2e18.7,a6,'(',a10,')')
      write(11,*) ' '
      close(11)
   62 continue
        eps=epss(kopt)
        aeps=1.-(eps+eps)
        a=kopt+5
c        if(nrv.le.3) a=7.
      a=8.
   63 continue
C  Get constraint constant and id (-1 if '>'; +1 if '<'):
        call getz0(denfile,ksgn,z0)
        z0=ksgn(1)*z0
      close(7)
C  Assign #'s of various sizes of sub-intervals:
        nout=l-1
	ln = l - 1
        nn=(l-1)*4
	np = nn / ln
	nn1 = nn + 1
        j=1
C  Internal adjustment for given RV:
C    For Normal Distribution:
	    if (iy(j) .eq. 1) then
c		xa = .70711/sgx(j)
		ep(j) = .00147 * sgx(j)
C      internally, use 6 sigma normal distribution:
		asgx = 6.0 * sgx(j)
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
C      modify here for the density function zzp (not a good fix):
                xm(j) = sgx(j)
		ep(j) = .000147 * asgx
C    For internal Data Type Distribution (Data,Func):
	    elseif (iy(j) .le. 5) then
                open(8,file=filename(j),status='old')
                rewind(8)
		read(8,*) spread,xmin(j), xmax(j),nout1
		asgx = xmax(j) - xmin(j)
		xm(j) = (xmax(j) + xmin(j))/2.0
		sgx(j) = asgx/spread
		ep(j) = 0.000147*asgx
                do 1 k=1,nout1
                read(8,*) xval(k),gval(k)
    1 continue
		close(8)
	    else
                open(8,file='R000.exit')
                rewind(8)
                write(8,'(a)') ' un-spec distr'
                close(8)
		stop
	    endif
	    xl(j) = xmin(j)
	    xr(j) = xmax(j)
C  Assign various sizes of sub-intervals:
	    dx(j) = asgx / ln
            ddx(j)=asgx/nn
            del(j)=ddx(j)/2.
C  Calculate mean for internal Data Type (4 or 5) Distribution:
            if (iy(j).eq.4 .or. iy(j).eq.5) then
            y=xmin(j)
            do 2 k=1,nn1
C    do linear interpolation:
        if (y .gt. xval(nout1)) y=xval(nout1)
            call polint(xval,gval,nout1,y,deny,deltay)
C    to get refined density:
            gx(k,j)=deny
            y=y+ddx(j)
    2       continue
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
          j=1
        x(j)=xm(j)
C  Always consider case '<':
        id=1
C  Call zzp to get the failure rate:
        ieta=1.e6*zzp(z0,j)
C  Write out the result:
        write(9,*) ' ***************************************************
     1*************************'
        write(9,*) ' '
        write(9,*) '                         FAILURE RATE =',ieta,'/ 10*
     1*6'
        write(9,*) ' '
        write(9,*) ' ***************************************************
     1*************************'
        close(9)
	stop
	end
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
C       *       CALLED BY:      ZZP                                             *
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
c ****************
	real function zzp(v,n)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZZP                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<v} w.r.t. the*
C       *                 random variable x(n) only, other variables are fixed, *
C       *                 while id=1, i.e., treating the case '<'. For the case *
C       *                 '>' (id=-1), it calculates Pr{z>v}                    *
C       *                                                                       *
C       *       METHOD:   Integrate the density function of x(n) over related   *
C       *                 interval(s).                                          *
C       *                                                                       *
C       *       CALLED BY:              Main Program                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM1   REGION   NDTR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZPA                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       ZZP (z0,j)                              *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       V   - the designated point                      *
C       *                       N   - the random variable                       *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B10              *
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
	common /b10/xl(10),xr(10)
        common /b11/id,ilr,iq,itype
        common /yarg/vs(10),ksgn(10),phi(201),xt(201)
c        dx=(xmax(n)-xmin(n))/(l-1)
        ddx=(xmax(n)-xmin(n))/nn
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(n)+(ii-1)*ddx
C    varying only x(n) along the endpoints
        x(n)=xts
        xt(ii)=xts
C    call the user fuction to calculate phi(ii)
        call xlim1(phi(ii))
   10   continue
C assign mean back to x(n)
        x(n)=xm(n)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,v,i(1),xl(1),xr(1))
	if (xr(1) .ge. xmax(n)) xr(1) = xmax(n)
	if (xl(1) .le. xmin(n)) xl(1) = xmin(n)
C the number of interval(s) is 1:
	if (i(1) .eq. 1) then
        if (ilr.eq.0) then
c	 if(xr(1).le.xmin(n).or.xl(1).ge.xmax(n).or.xl(1).eq.xr(1))then
		zzp = 0.0
	  elseif ((xl(1).le.xmin(n)).and.(xr(1).ge.xmax(n))) then
		zzp = 1.0
	  else
C         normal distribution:
	      if (ix(n) .eq. 1) then
	        ub = (xr(1) - xm(n)) / sgx(n)
	        ua = (xl(1) - xm(n)) / sgx(n)
C            calculate the normal distribution probability:
	        call ndtr(ub,pb,db)
	        call ndtr(ua,pa,da)
	        zzp = pb - pa
C         uniform distribution:
	      elseif (ix(n) .eq. 2) then
	        zzp = (xr(1)-xl(1))/(xmax(n)-xmin(n))
C         exponential distribution:
	      elseif (ix(n) .eq. 3) then
                xl(1)=xl(1)-xmin(n)
                xr(1)=xr(1)-xmin(n)
                zzp =(exp(-xl(1)/xm(n)) - exp(-xr(1)/xm(n)))/
     1                .998653
C         empirical distribution:
              elseif (ix(n).le.5) then
                zzp=zpa(i(1))
	      else
               open(8,file='R000.exit')
               rewind(8)
               write(8,'(a )')' unknown distr for X1 '
               close(8)
	        stop
	      endif
	  endif
C the number of interval(s) is 2:
	else
            if (ilr.eq.0) then
                zzp=0.0
	    elseif ((xr(1) .le. xmin(n)) .or. (xl(1) .ge. xmax(n))) then
		zzp = 1.0
c	    elseif ((xl(1).le.xmin(n)).and.(xr(1).ge.xmax(n))) then
c		zzp = 0.0
	    else
C         normal distribution:
	      if (ix(n) .eq. 1) then
		    if (xr(1) .ge. xmax(n)) then
			pb = 0.0
		    else
			ub = (xr(1) - xm(n)) / sgx(n)
C            calculate the normal distribution probability:
			call ndtr(ub,pb,db)
		    endif
		    if (xl(1) .le. xmin(n)) then
			pa = 0.0
		    else
			ua = (xl(1) - xm(n)) / sgx(n)
C            calculate the normal distribution probability:
			call ndtr(ua,pa,da)
		    endif
		    zzp = 1.0 - pb + pa
C         uniform distribution:
	      elseif (ix(n) .eq. 2) then
	        zzp = 1.-(xr(1)-xl(1))/(xmax(n)-xmin(n))
C         exponential distribution:
	      elseif (ix(n) .eq. 3) then
                xl(1)=xl(1)-xmin(n)
                xr(1)=xr(1)-xmin(n)
                zzp = 1.-(exp(-xl(1)/xm(n)) + exp(-xr(1)/xm(n)))/
     1                .998653
C         empirical distribution:
              elseif(ix(n).le.5) then
                zzp=zpa(i(1))
	      else
               open(8,file='R000.exit')
               rewind(8)
               write(8,'(a )')' unknown distr for X1 '
               close(8)
	        stop
	      endif
	    endif
	endif
        itype=3
        if(i(n).eq.2) then
        itype=4
        go to 123
        endif
        If(xl(n).eq.xmin(n)) itype=1
        if(xr(n).eq.xmax(n)) itype=2
        if(ilr.eq.0) itype=0
  123 continue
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
C       *       CALLED BY:              ZZP                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      ROOT                                    *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL REGION (L,XT,PHI,V,I(1),XL(1),XR(1))                    *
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
C       *       LABELED COMMON BLOCKS:  B11                                     *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
c    kk = # of data points
c    x,phi = data points ( total # of pair = kk )
c    phi0 = constraint constant
c    i = # of region found with phi value <=(>=) phi0 if id=1(-1)
c       (i <= 2 allowable)
c    xl,xr = starting x and ending x of region with phi <= phi0
c            ( total # of pair = i )
c    i = 0, no region been found with phi value = phi0
      common /b11/id,ilr,iq,itype
      dimension x(1),phi(1),xl(50),xr(50)
C # of allowable intervals found
      i=0
C # of roots(interval endpoinds) found
      ilr = 0
      phi0s=id*phi0
      phi1=id*phi(1)
c iq=2, phi values > phi0s
      iq=2
      if(phi1.le.phi0s) then
c iq=1, phi values <= phi0s
      iq=1
      i=1
      xl(1)=x(1)
      endif
      x1=x(1)
      do 100 k=1,kk-1
      phi2=id*phi(k+1)
      x2=x(k+1)
      go to (110,120),iq
  110 continue
      if(phi2.le.phi0s) go to 130
C find xt whose linearly interpolated phi value is phi0s
      call root(x2,x1,phi2,phi1,phi0s,xt)
      xr(i)=xt
      ilr = ilr + 1
      i=i+1
      iq=2
      go to 130
  120 continue
      if(phi2.gt.phi0s) go to 130
C find xt whose linearly interpolated phi value is phi0s
      call root(x2,x1,phi2,phi1,phi0s,xt)
      if(i.eq.0) i=1
      iq=1
      xl(i)=xt
      ilr = ilr + 1
  130 continue
      x1=x2
      phi1=phi2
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
  400 continue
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
C *******************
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
C       *       CALLED BY:              SMINXP1                                 *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        (NONE)                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       RINTG1(1,nnp,dt,gx(1,1))                *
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
c  subroutine polint to do  n-1 polinomial interpolation
C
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
C	*			CODE    -  error code                           *
C	*			CONTEXT -  error context                        *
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
C	*		  their id's (-1 if '>'; +1 if '<'), from R000.tp3      *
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
C       *          OUTPUT:      KSGN	   -  array of the id's                 *
C       *                       VAL	   -  array of the constraint constants *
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
C       *       CALLS SUBROUTINES:      (NONE)                                  *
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
 
      dimension f(1),um(1)
      n1=n-1
      do 1 i=1,4
      um(i)=0.0
    1 continue
C use the mid-point of the subinterval:
      z=zmin+0.5*dz
      do 2 i=1,n1
C and its linear interpolation:
      fm=0.5*(f(i)+f(i+1))*dz
C for the numerical integration:
      um(1)=um(1)+z*fm
      z=z+dz
    2 continue
C exit if flag for mean only:
      if(id.eq.1) go to 10
C otherwise, continue calculate 2nd-4th moments:
      z=zmin+0.5*dz
      do 3 i=1,n1
      fm=0.5*(f(i)+f(i+1))*dz
      uz=um(1)
      zuz2=(z-uz)**2
      zuz3=zuz2*(z-uz)
      um(2)=um(2)+zuz2*fm
      um(3)=um(3)+zuz3*fm
      um(4)=um(4)+zuz3*(z-uz)*fm
      z=z+dz
    3 continue
C the standard deviation:
      um(2)=sqrt(um(2))
   10 continue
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
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL QSF(ddx(j),gx(1,j),cfx,nn1)                             *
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
