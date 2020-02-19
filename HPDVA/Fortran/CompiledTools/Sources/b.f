from sensit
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
C      *       CALLED BY:              SMINXP1                                 *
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

	common /b6/ddx(50),del(50),dx(50)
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
C      *       CALLED BY:              SXPMAX1                                 *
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
	common /b6/ddx(50),del(50),dx(50)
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
C      *       PURPOSE:  Integrate the density function gh from xl to xr.      *
C      *                                                                       *
C      *       METHOD:   Numerical integration by linear interpolation         *
C      *       CALLED BY:              SXLXR1                                  * 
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

        common /b6/ddx(50),del(50),dx(50)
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

