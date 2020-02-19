c  subroutine for njc = 1, distr. code = 4 
	real function zpa(i)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZPA                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty of the random     *
C       *                 variable x(1) over allowable interval(s) (one or two),*
C       *                 while the random variable is empirical.               *
C       *                                                                       *
C       *       METHOD:   Use the induced density function values to integrate  *
C       *                 numerically over the interval(s) by linear inter-     *
C       *                 polation.                                             *
C       *                                                                       *
C       *       CALLED BY:              ZZP                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        SMINXP1   SXPMAX1   SXLXR1              *
C       *                                                                       *
C       *       CALLING SEQUENCE:       ZPA (i(1))                              *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       I   - the # of intervals.                       *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B2   B10                        *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************

	common /xlimc/xmax(50),xmin(50),x(50)
	common /b2/ii(10),ep(10),ix(10)
	common /b10/xxl(10),xxr(10)
C assign endpoinds of the interval(s)
        xl=xxl(1)
        xr=xxr(1)
C one interval case:
	if (i .eq. 1) then
	    if ((xr .le. xmin(1)) .or. (xl .ge. xmax(1))) then
		zpa = 0.0
	    else
		if (xl .le. xmin(1)) then
C    integrate from xmin to xr
		    zpa = sminxp1(xr)
		elseif (xr .ge. xmax(1)) then
C    integrate from xl to xmax
		    zpa = sxpmax1(xl)
		else
C    integrate from xl to xr
		    zpa = sxlxr1()
		endif
	    endif
C two intervals case:
	else
	    if (xl .le. xmin(1)) then
C z1 = integral over left interval
		z1 = 0.0
	    else
C    adjust xl to make integration over well-defined region
		if (xl .ge. xmax(1)) xl = xmax(1) - ep(1)
C    integrate from xmin to xl
		z1 = sminxp1(xl)
	    endif
	    if (xr .ge. xmax(1)) then
C z2 = integral over right interval
		z2 = 0.0
	    else
C    adjust xr to make integration over well-defined region
		if (xr .le. xmin(1)) xr = xmin(1) + ep(1)
C    integrate from xr to xmax
		z2 = sxpmax1(xr)
	    endif
C    sum up for total integration
	    zpa = z1 + z2
	endif
	return
	end
C ***************
	real function sminxp1(xp)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SMINXP1                                      *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability of the random variable*
C       *                 x(1) from xmin(1) to the given point xp.              *
C       *                                                                       *
C       *       METHOD:   Properly determine the interval for numerical inte-   *
C       *                 gration of the density function, and, then call RINTG1*
C       *                 for integration.                                      *
C       *                                                                       *
C       *       CALLED BY:              ZPA                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG1                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP1(xr)                             *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       XP  - the designated point                      *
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
C adjust xp to make integration over well-defined region
	if (xp .ge. xmax(1)) xp = xmax(1) - ep(1)
	dt = xp - xmin(1)
	nnp = dt / ddx(1) + 1
C numerical integration
	sminxp1 =  rintg1(1,nnp,dt,gx(1,1))
	return
	end
c  ***********
	real function sxpmax1(xp)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SXPMAX1                                      *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability of the random variable*
C       *                 x(1) from the given point xp to xmax(1).              *
C       *                                                                       *
C       *       METHOD:   Properly determine the interval for numerical inte-   *
C       *                 gration of the density function, and, then call       *
C       *                 RINTG1B for integration.                              *
C       *                                                                       *
C       *       CALLED BY:              ZPA                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG1B                                 *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SXPMAX1(xl)                             *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       XP  - the designated point                      *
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
C adjust xp to make integration over well-defined region
	if (xp .le. xmin(1)) xp = xmin(1) + ep(1)
	dt = xmax(1) - xp
	dtp = xp - xmin(1)
	nnp = dtp / ddx(1) + 1
C numerical integration
	sxpmax1 =  rintg1b(1,nnp,dt,gx(1,1))
	return
	end
c  ***********
	real function sxlxr1()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SXLXR1                                       *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability of the random variable*
C       *                 x(1) from xl to xr.                                   *
C       *                                                                       *
C       *       METHOD:   Properly determine the interval for numerical inte-   *
C       *                 gration of the density function, and, then call       *
C       *                 RINTG1C for integration.                              *
C       *                                                                       *
C       *       CALLED BY:              ZPA                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG1C                                 *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SXLXR1()                                *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       	(NONE)                                  *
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
C the size of the region left to xr
	dtr = xr(1) - xmin(1)
C the size of the region left to xl
	dtl = xl(1) - xmin(1)
	nnpr(1) = dtr / ddx(1) + 1
	nnprp(1) = nnpr(1) + 1
	nnpl(1) = dtl / ddx(1) + 1
	nnplp(1) = nnpl(1) + 1
C extra length on the left end, within the region
	exl(1) = nnpl(1) * ddx(1) + xmin(1) - xl(1)
C extra length on the right end, within the region
	exr(1) = xr(1) - (nnpr(1)-1) * ddx(1) - xmin(1)
C the region lies within a same subinterval:
	if (nnpr(1) .eq. nnpl(1)) then
	    sl = ((gx(nnplp(1),1)-(gx(nnplp(1),1)-gx(nnpl(1),1))
     1  * exl(1)/ddx(1))+gx(nnplp(1),1))*exl(1)/2.0
	    sr = ((gx(nnpr(1),1)+(gx(nnprp(1),1)-gx(nnpr(1),1))
     1  * exr(1)/ddx(1))+gx(nnpr(1),1))*exr(1)/2.0
	    s1 = (gx(nnprp(1),1)+gx(nnpl(1),1))*ddx(1)/2.0
	    sxlxr1 = sl + sr - s1
	else
C otherwise, numerical integration
	    sxlxr1 = rintg1c(1,gx(1,1))
	endif
	return
	end
C *****************
        real function rintg1b(m,n,dt,gh)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     RINTG1B                                      *
C       *                                                                       *
C       *       PURPOSE:  Integrate the density function gh from xp to xmax(1)  *
C       *                 with width dt=(xmax(1)-xp).                           *
C       *                                                                       *
C       *       METHOD:   Numerical integration by linear interpolation.        *
C       *                                                                       *
C       *       CALLED BY:              SXPMAX1                                 *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        (NONE)                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       RINTG1B(1,nnp,dt,gx(1,1))               *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   - the random variable index                 *
C       *                       N   - the least number of small subintervals    *
C       *                             from xmin(1), which would reach xp.       *
C       *                       DT  - the distance from xp to xmax(1)           *
C       *                       GH  - the density function                      *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  B3   B6                                 *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
 
	common /b3/np,ll,nn,nn1
	common /b6/ddx(10),del(10),dx(10)
	dimension gh(41)
	integer*2 rql
	rql=nn-n
C extra length on the left-end
	ex=dt-rql*ddx(m)
	    n1=n+1
C linear interpolation at the left endpoint of the region
	    xg=gh(n1)-(gh(n1)-gh(n))*ex/ddx(m)
	if (rql.eq.0) then
C if the region lies within the last subinterval:
	    rintg1b=ex*(gh(n1)+xg)/2.
	else
C otherwise:
	    s=0.0
	    do 2 l=n1,nn
		s=s+ddx(m)*(gh(l+1)+gh(l))/2.
2	    continue
	    rintg1b=s+ex*(gh(n1)+xg)/2.
	endif
	return
	end
C *****************
        real function rintg1c(m,gh)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     RINTG1C                                      *
C       *                                                                       *
C       *       PURPOSE:  Integrate the density function gh from xl to xr.      *
C       *                                                                       *
C       *       METHOD:   Numerical integration by linear interpolation.        *
C       *                                                                       *
C       *       CALLED BY:              SXLXR1                                  *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        (NONE)                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       RINTG1C(1,gx(1,1))                      *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   - the random variable index                 *
C       *                       GH  - the density function                      *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  B6   B8                                 *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
 
	common /b6/ddx(10),del(10),dx(10)
	common /b8/nnpl(10),nnplp(10),nnpr(10),nnprp(10),exl(10),exr(10)
	dimension gh(41),nnprn(10)
	if (nnpl(m).eq.1) then
C sl = the area of the extra left-end region
c if the left-end lies within the first subinterval:
      sl=(2.*gh(2)-(gh(2)-gh(1))*exl(m)/ddx(m))*exl(m)/2.
	else
	    nnprn(m)=nnpr(m)-1
	    sl=((gh(nnplp(m))-(gh(nnplp(m))-gh(nnpl(m)))*exl(m)/
     1	ddx(m))+gh(nnplp(m)))*exl(m)/2.
	endif
C linear interpolation of the right end-point fo the region
	xgr=gh(nnpr(m))+(gh(nnprp(m))-gh(nnpr(m)))*exr(m)/ddx(m)
	s=0.0
C area of the middle regular region
	    nnprn(m)=nnpr(m)-1
	do 2 j=nnplp(m),nnprn(m)
	    s=s+ddx(m)*(gh(j+1)+gh(j))/2.
2	continue
C the total numerical integration
	rintg1c=sl+s+exr(m)*(gh(nnpr(m))+xgr)/2.
	return
	end
