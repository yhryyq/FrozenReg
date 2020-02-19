c  subroutine for njc = 2
	real function zp2()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP2                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C       *                 the random variable x(2), with variables x(j)(j>2)    *
C	*		  fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the adjusted density function of x(2) over  *
C	*	          related interval(s).                                  *
C       *                                                                       *
C       *       CALLED BY:              SMINX   SMINXP   SXPMAX   SXLXR         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM2   REGION                          *
C	*				SMINXP  SXPMAX  SXLXR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZP                                      *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP(xr(3),3,zp2)                     *
C       *                               SXPMAX(xl(3),3,zp)                      *
C       *                               SXLXR(3,zp2)                            *
C       *                               SMINX(3,zp2)                            *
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
        common /b1/xm(10),dumy(11)
	common /b2/i(10),ep(10),ix(10)
        common /b3/np,l,nn,nn1
	common /b10/xl(10),xr(10)
        common /yarg/phi0(10),ksgn(10),phi(201),xt(201)
	external zp
        dx=(xmax(2)-xmin(2))/(nn1-1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(2)+(ii-1)*dx
C    varying only x(2) along the endpoints
        xt(ii)=xts
        x(2)=xts
C    call the user fuction to calculate phi(ii)
        call xlim2(phi(ii))
C    adjust sign of phi according to ksgn (1 if '<', -1 if '>'): 
C       phi(ii)=ksgn(2)*phi(ii)
   10   continue
C    adjust sign of phi0 according to ksgn (1 if '<', -1 if '>'): 
C       phi0(2)=ksgn(2)*phi0(2)
C assign mean back to x(2)
        x(2)=xm(2)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,phi0(2),i(2),xl(2),xr(2))
C the number of interval(s) is 1:
	if (i(2) .eq. 1) then
	    if ((xr(2) .le. xmin(2)) .or. (xl(2) .ge. xmax(2))) then
		zp2 = 0.0
	    else
		if (xl(2) .le. xmin(2)) then
C the probability from xmin(2) to xr(2):
		    zp2 = sminxp(xr(2),2,zp)
		elseif (xr(2) .ge. xmax(2)) then
C the probability from xl(2) to xmax(2):
		    zp2 = sxpmax(xl(2),2,zp)
		else
C the probability from xl(2) to xr(2):
		    zp2 = sxlxr(2,zp)
		endif
	    endif
C the number of interval(s) is 2:
	else
	    if (xl(2) .le. xmin(2)) then
		z1 = 0.0
	    else
		if (xl(2) .ge. xmax(2)) xl(2) = xmax(2) - ep(2)
C the probability from xmin(2) to xl(2):
		z1 = sminxp(xl(2),2,zp)
	    endif
	    if (xr(2) .ge. xmax(2)) then
		z2 = 0.0
	    else
		if (xr(2) .le. xmin(2)) xr(2) = xmin(2) + ep(2)
C the probability from xr(2) to xmax(2):
		z2 = sxpmax(xr(2),2,zp)
	    endif
C the total probability:
	    zp2 = z1 + z2
	endif
	return
	end
