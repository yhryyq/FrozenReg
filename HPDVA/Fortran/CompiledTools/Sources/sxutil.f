C ***************
	real function sminxp2(xp,n)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     SMINXP2                                      *
C      *                                                                       *
C      *       PURPOSE:  Calculate the total probability of the random variable*
C      *                   x(n) from xmin(n) to the given point xp.            *
C      *                                                                       *
C      *       METHOD:   Properly determine the interval for numerical         *
C      *                   integration of the density function, and, then      *
C      *                   call RINTG1 for integration.                        * 
C      *                                                                       *
C      *       CALLED BY:              ZZZP                                    *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        RINTG1                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       SMINXP2(xp,n)                           *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       XP  - the designated point                      *
C      *                       N   - the random variable index                 *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B6   B9               *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *************************************************************************

	common /xlimc/xmax(50),xmin(50),x(50)
	common /b2/i(10),ep(10),ix(10)
	common /b3/np,l,nn,nn1
	common /b6/ddx(10),del(10),dx(10)
	common /b9/gx(201,10)
C adjust xp to make integration over well-defined region
	if (xp .ge. xmax(n)) xp = xmax(n) - ep(n)
	dt = xp - xmin(n)
	nnp = dt / ddx(n) + 1
C numerical integration
	sminxp2 = rintg1(n,nnp,dt,gx(1,n))
	return
	end
c  ***********
	real function sxpmax2(xp,n)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     SXPMAX2                                      *
C      *                                                                       *
C      *       PURPOSE:  Calculate the total probability of the random variable*
C      *                 x(n) from the given point xp to xmax(n).              *
C      *                                                                       *
C      *       METHOD:   Properly determine the interval for numerical inte-   *
C      *                 gration of the density function, and, then call       *
C      *                 RINTG1B for integration.                              *
C      *                                                                       *
C      *       CALLED BY:              ZZZP                                    *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        RINTG1B                                 *
C      *                                                                       *
C      *       CALLING SEQUENCE:       SXPMAX2(xp,n)                           *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       XP  - the designated point                      *
C      *                       N   - the random variable                       *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B6   B9               *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *************************************************************************

	common /xlimc/xmax(50),xmin(50),x(50)
	common /b2/i(10),ep(10),ix(10)
	common /b3/np,l,nn,nn1
	common /b6/ddx(10),del(10),dx(10)
	common /b9/gx(201,10)
C adjust xp to make integration over well-defined region
	if (xp .le. xmin(n)) xp = xmin(n) + ep(n)
	dt = xmax(n) - xp
	dtp = xp - xmin(n)
	nnp = dtp / ddx(n) + 1
C numerical integration
	sxpmax2 =  rintg1b(n,nnp,dt,gx(1,n))
	return
	end
c  ***********
	real function sxlxr2(xxl,xxr)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     SXLXR2                                       *
C      *                                                                       *
C      *       PURPOSE:  Calculate the total probability of the random variable*
C      *                 x(1) from xxl to xxr.                                 *
C      *                                                                       *
C      *       METHOD:   Properly determine the interval for numerical inte-   *
C      *                 gration of the density function, and, then call       *
C      *                 RINTG1C for integration.                              *
C      *                                                                       *
C      *       CALLED BY:              ZPA                                     *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        RINTG1C                                 *
C      *                                                                       *
C      *       CALLING SEQUENCE:       SXLXR2(xxl,xxr)                         *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       xxl      -  left end of interval                *
C      *                       xxr      -  right end of interval               *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B6   B8   B9   B10              *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************

	common /xlimc/xmax(50),xmin(50),x(50)
	common /b6/ddx(10),del(10),dx(10)
        common /b8/ nnpl,nnplp,nnpr,nnprp,exl,exr
	common /b9/ gx(201,10)
c	common /b10/ xl(10),xr(10)
C the size of the region left to xxr
	dtr = xxr - xmin(1)
C the size of the region left to xxl
	dtl = xxl - xmin(1)
	nnpr = dtr / ddx(1) + 1
	nnprp = nnpr + 1
	nnpl = dtl / ddx(1) + 1
	nnplp = nnpl + 1
C extra length on the left end, within the region
	exl = nnpl * ddx(1) + xmin(1) - xxl
C extra length on the right end, within the region
	exr = xxr - (nnpr-1) * ddx(1) - xmin(1)
C the region lies within a same subinterval:
	if (nnpr .eq. nnpl) then
	    sl = ((gx(nnplp,1)-(gx(nnplp,1)-gx(nnpl,1))
     1  * exl/ddx(1))+gx(nnplp,1))*exl/2.0
	    sr = ((gx(nnpr,1)+(gx(nnprp,1)-gx(nnpr,1))
     1  * exr/ddx(1))+gx(nnpr,1))*exr/2.0
	    s1 = (gx(nnprp,1)+gx(nnpl,1))*ddx(1)/2.0
	    sxlxr2 = sl + sr - s1
	else
C otherwise, numerical integration
	    sxlxr2 = rintg1c(1,gx(1,1))
	endif
	return
	end
C *****************
	real function rintg1b(m,n,dt,gh)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     RINTG1B                                      *
C      *                                                                       *
C      *       PURPOSE:  Integrate the density function gh from xp to xmax(m)  *
C      *                 with width dt=(xmax(m)-xp).                           *
C      *                                                                       *
C      *       METHOD:   Numerical integration by linear interpolation.        *
C      *                                                                       *
C      *       CALLED BY:              SXPMAX2                                 *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        (NONE)                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       RINTG1B(n,nnp,dt,gx)                    *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   - the random variable index                 *
C      *                       N   - the least number of small subintervals    *
C      *                             from xmin(m), which would reach xp.       *
C      *                        DT  - the distance from xp to xmax(m)          *
C      *                        GH  - the density function                     *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  B3   B6                                 *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************

	common /b3/np,ll,nn,nn1
	common /b6/ddx(10),del(10),dx(10)
	dimension gh(1)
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
2            continue
	    rintg1b=s+ex*(gh(n1)+xg)/2.
	endif
	return
	end
C *****************
	real function rintg1c(m,gh)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     RINTG1C                                      *
C      *                                                                       *
C      *       PURPOSE:  Integrate the density function gh from xxl to xxr.    *
C      *                                                                       *
C      *       METHOD:   Numerical integration by linear interpolation         *
C      *       CALLED BY:              SXLXR2                                  * 
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        (NONE)                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       RINTG1C(n,gx)                           *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   - the random variable index                 *
C      *                       GH  - the density function                      *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  B6   B8                                 *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************

        common /b6/ddx(10),del(10),dx(10)
        common /b8/ nnpl,nnplp,nnpr,nnprp,exl,exr
        dimension gh(1)
        if (nnpl.eq.1) then
C sl = the area of the extra left-end region
c if the left-end lies within the first subinterval:
         sl=((gh(2)-gh(1))*(ddx(m)-exl)/ddx(m)+gh(1)+gh(2))*exl/2.
        else
            nnprn=nnpr-1
            sl=((gh(nnplp)-(gh(nnplp)-gh(nnpl))*exl/
     1      ddx(m))+gh(nnplp))*exl/2.
        endif
C linear interpolation of the right end-point fo the region
        xgr=gh(nnpr)+(gh(nnprp)-gh(nnpr))*exr/ddx(m)
        s=0.0
C area of the middle regular region
        do 2 j=nnplp,nnprn
	        s=s+ddx(m)*(gh(j+1)+gh(j))/2.
2        continue
C the total numerical integration
        rintg1c=sl+s+exr*(gh(nnpr)+xgr)/2.
        return
        end
C *******************
	real function rintg1(m,n,dt,gh)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     RINTG1                                       *
C      *                                                                       *
C      *       PURPOSE:  Integrate the density function gh from xmin(m) to xp  *
C      *                 with width dt=(xp-xmin(m)).                           *
C      *                                                                       *
C      *       METHOD:   Numerical integration by linear interpolation.        *
C      *                                                                       *
C      *       CALLED BY:              SMINXP2                                 *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        (NONE)                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       RINTG1(m,n,dt,gh)                       *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   - the random variable index                 *
C      *                       N   - [dt/ddx(m)]+1                             *
C      *                       DT  - the distance from xmin(m) to xp           *
C      *                       GH  - the density function                      *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  B6                                      *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************

	common /b6/ddx(10),del(10),dx(10)
	dimension gh(1)
	nq=n-1
	ex=dt-nq*ddx(m)
	if (n.eq.1) then
C if the region lies within the first subinterval:
	    rintg1=(2.*gh(1)+(gh(2)-gh(1))*ex/ddx(m))*ex/2
	else
C linear interpolation for the right end-point of the region
	    xg=gh(n)+(gh(n+1)-gh(n))*ex/ddx(m)
	    s=0.0
	    do 2 l = 1, nq
C the area of the left regular region
		s=s+ddx(m)*(gh(l+1)+gh(l))/2.
2            continue
C the total numerical integration
	    rintg1=s+ex*(gh(n)+xg)/2.
	endif
	return
	end
C *******************

