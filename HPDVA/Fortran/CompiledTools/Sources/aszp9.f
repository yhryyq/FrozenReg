c      subroutine for njc = 9 (szp9.f )
	real function zp9()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP8                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C       *                 the random variable x(8), with variables x(j)(j>8)    *
C       *                 fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the adjusted density function of x(8) over  *
C       *                 related interval(s).                                  *
C       *                                                                       *
C       *       CALLED BY:              SMINX                                   *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM9   REGION                          *
C       *                               SMINXP  SXPMAX  SXLXR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZP8                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINX(10,zp9)                           *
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
	external zp8
        dx=(xmax(9)-xmin(9))/(nn1-1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(9)+(ii-1)*dx
C    varying only x(9) along the endpoints
        xt(ii)=xts
        x(9)=xts
C    call the user fuction to calculate phi(ii)
        call xlim9(phi(ii))
C    adjust sign of phi according to ksgn (1 if '<', -1 if '>'):
c       phi(ii)=ksgn(9)*phi(ii)
   10   continue
C    adjust sign of phi0 according to ksgn (1 if '<', -1 if '>'):
c       phi0(9)=ksgn(9)*phi0(9)
C assign mean back to x(9)
        x(9)=xm(9)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,phi0(9),i(9),xl(9),xr(9))
C the number of interval(s) is 1:
	if (i(9) .eq. 1) then
	    if ((xr(9) .le. xmin(9)) .or. (xl(9) .ge. xmax(9))) then
		zp9 = 0.0
	    else
		if (xl(9) .le. xmin(9)) then
C the probability from xmin(9) to xr(9):
		    zp9 = sminxp(xr(9),9,zp8)
		elseif (xr(9) .ge. xmax(9)) then
C the probability from xl(9) to xmax(9):
		    zp9 = sxpmax(xl(9),9,zp8)
		else
C the probability from xl(9) to xr(9):
		    zp9 = sxlxr(9,zp8)
		endif
	    endif
C the number of interval(s) is 2:
	else
	    if (xl(9) .le. xmin(9)) then
		z1 = 0.0
	    else
		if (xl(9) .ge. xmax(9)) xl(9) = xmax(9) - ep(9)
C the probability from xmin(9) to xl(9):
		z1 = sminxp(xl(9),9,zp8)
	    endif
	    if (xr(9) .ge. xmax(9)) then
		z2 = 0.0
	    else
		if (xr(9) .le. xmin(9)) xr(9) = xmin(9) + ep(9)
C the probability from xr(9) to xmax(9):
		z2 = sxpmax(xr(9),9,zp8)
	    endif
C the total probability:
	    zp9 = z1 + z2
	endif
	return
	end
c  *********
	real function zp8()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP8                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C       *                 the random variable x(8), with variables x(j)(j>8)    *
C       *                 fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the adjusted density function of x(8) over  *
C       *                 related interval(s).                                  *
C       *                                                                       *
C       *       CALLED BY:              SMINX   SMINXP   SXPMAX   SXLXR         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM8   REGION                          *
C       *                               SMINXP  SXPMAX  SXLXR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZP7                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP(xr(9),9,zp8)                     *
C       *                               SXPMAX(xl(9),9,zp8)                     *
C       *                               SXLXR(9,zp8)                            *
C       *                               SMINX(9,zp8)                            *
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
	external zp7
        dx=(xmax(8)-xmin(8))/(nn1-1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(8)+(ii-1)*dx
C    varying only x(8) along the endpoints
        xt(ii)=xts
        x(8)=xts
C    call the user fuction to calculate phi(ii)
        call xlim8(phi(ii))
C    adjust sign of phi according to ksgn (1 if '<', -1 if '>'):
c       phi(ii)=ksgn(8)*phi(ii)
   10   continue
C    adjust sign of phi0 according to ksgn (1 if '<', -1 if '>'):
c       phi0(8)=ksgn(8)*phi0(8)
C assign mean back to x(8)
        x(8)=xm(8)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,phi0(8),i(8),xl(8),xr(8))
C the number of interval(s) is 1:
	if (i(8) .eq. 1) then
	    if ((xr(8) .le. xmin(8)) .or. (xl(8) .ge. xmax(8))) then
		zp8 = 0.0
	    else
		if (xl(8) .le. xmin(8)) then
C the probability from xmin(8) to xr(8):
		    zp8 = sminxp(xr(8),8,zp7)
		elseif (xr(8) .ge. xmax(8)) then
C the probability from xl(8) to xmax(8):
		    zp8 = sxpmax(xl(8),8,zp7)
		else
C the probability from xl(8) to xr(8):
		    zp8 = sxlxr(8,zp7)
		endif
	    endif
C the number of interval(s) is 2:
	else
	    if (xl(8) .le. xmin(8)) then
		z1 = 0.0
	    else
		if (xl(8) .ge. xmax(8)) xl(8) = xmax(8) - ep(8)
C the probability from xmin(8) to xl(8):
		z1 = sminxp(xl(8),8,zp7)
	    endif
	    if (xr(8) .ge. xmax(8)) then
		z2 = 0.0
	    else
		if (xr(8) .le. xmin(8)) xr(8) = xmin(8) + ep(8)
C the probability from xr(8) to xmax(8):
		z2 = sxpmax(xr(8),8,zp7)
	    endif
C the total probability:
	    zp8 = z1 + z2
	endif
	return
	end
c  *********
	real function zp7()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP7                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C       *                 the random variable x(7), with variables x(j)(j>7)    *
C       *                 fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the adjusted density function of x(7) over  *
C       *                 related interval(s).                                  *
C       *                                                                       *
C       *       CALLED BY:              SMINX   SMINXP   SXPMAX   SXLXR         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM7   REGION                          *
C       *                               SMINXP  SXPMAX  SXLXR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZP6                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP(xr(8),8,zp7)                     *
C       *                               SXPMAX(xl(8),8,zp7)                     *
C       *                               SXLXR(8,zp7)                            *
C       *                               SMINX(8,zp7)                            *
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
	external zp6
        dx=(xmax(7)-xmin(7))/(nn1-1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(7)+(ii-1)*dx
C    varying only x(7) along the endpoints
        xt(ii)=xts
        x(7)=xts
C    call the user fuction to calculate phi(ii)
        call xlim7(phi(ii))
C    adjust sign of phi according to ksgn (1 if '<', -1 if '>'):
c       phi(ii)=ksgn(7)*phi(ii)
   10   continue
C    adjust sign of phi0 according to ksgn (1 if '<', -1 if '>'):
c       phi0(7)=ksgn(7)*phi0(7)
C assign mean back to x(7)
        x(7)=xm(7)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,phi0(7),i(7),xl(7),xr(7))
C the number of interval(s) is 1:
	if (i(7) .eq. 1) then
	    if ((xr(7) .le. xmin(7)) .or. (xl(7) .ge. xmax(7))) then
		zp7 = 0.0
	    else
		if (xl(7) .le. xmin(7)) then
C the probability from xmin(7) to xr(7):
		    zp7 = sminxp(xr(7),7,zp6)
		elseif (xr(7) .ge. xmax(7)) then
C the probability from xl(7) to xmax(7):
		    zp7 = sxpmax(xl(7),7,zp6)
		else
C the probability from xl(7) to xr(7):
		    zp7 = sxlxr(7,zp6)
		endif
	    endif
C the number of interval(s) is 2:
	else
	    if (xl(7) .le. xmin(7)) then
		z1 = 0.0
	    else
		if (xl(7) .ge. xmax(7)) xl(7) = xmax(7) - ep(7)
C the probability from xmin(7) to xl(7):
		z1 = sminxp(xl(7),7,zp6)
	    endif
	    if (xr(7) .ge. xmax(7)) then
		z2 = 0.0
	    else
		if (xr(7) .le. xmin(7)) xr(7) = xmin(7) + ep(7)
C the probability from xr(7) to xmax(7):
		z2 = sxpmax(xr(7),7,zp6)
	    endif
C the total probability:
	    zp7 = z1 + z2
	endif
	return
	end
c  *********
	real function zp6()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP6                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C       *                 the random variable x(6), with variables x(j)(j>6)    *
C       *                 fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the adjusted density function of x(6) over  *
C       *                 related interval(s).                                  *
C       *                                                                       *
C       *       CALLED BY:              SMINX   SMINXP   SXPMAX   SXLXR         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM6   REGION                          *
C       *                               SMINXP  SXPMAX  SXLXR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZP5                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP(xr(7),7,zp6)                     *
C       *                               SXPMAX(xl(7),7,zp6)                     *
C       *                               SXLXR(7,zp6)                            *
C       *                               SMINX(7,zp6)                            *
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
	external zp5
        dx=(xmax(6)-xmin(6))/(nn1-1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(6)+(ii-1)*dx
C    varying only x(6) along the endpoints
        xt(ii)=xts
        x(6)=xts
C    call the user fuction to calculate phi(ii)
        call xlim6(phi(ii))
C    adjust sign of phi according to ksgn (1 if '<', -1 if '>'):
c       phi(ii)=ksgn(6)*phi(ii)
   10   continue
C    adjust sign of phi0 according to ksgn (1 if '<', -1 if '>'):
c       phi0(6)=ksgn(6)*phi0(6)
C assign mean back to x(6)
        x(6)=xm(6)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,phi0(6),i(6),xl(6),xr(6))
C the number of interval(s) is 1:
	if (i(6) .eq. 1) then
	    if ((xr(6) .le. xmin(6)) .or. (xl(6) .ge. xmax(6))) then
		zp6 = 0.0
	    else
		if (xl(6) .le. xmin(6)) then
C the probability from xmin(6) to xr(6):
		    zp6 = sminxp(xr(6),6,zp5)
		elseif (xr(6) .ge. xmax(6)) then
C the probability from xl(6) to xmax(6):
		    zp6 = sxpmax(xl(6),6,zp5)
		else
C the probability from xl(6) to xr(6):
		    zp6 = sxlxr(6,zp5)
		endif
	    endif
C the number of interval(s) is 2:
	else
	    if (xl(6) .le. xmin(6)) then
		z1 = 0.0
	    else
		if (xl(6) .ge. xmax(6)) xl(6) = xmax(6) - ep(6)
C the probability from xmin(6) to xl(6):
		z1 = sminxp(xl(6),6,zp5)
	    endif
	    if (xr(6) .ge. xmax(6)) then
		z2 = 0.0
	    else
		if (xr(6) .le. xmin(6)) xr(6) = xmin(6) + ep(6)
C the probability from xr(6) to xmax(6):
		z2 = sxpmax(xr(6),6,zp5)
	    endif
C the total probability:
	    zp6 = z1 + z2
	endif
	return
	end
c  *********
	real function zp5()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP5                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C       *                 the random variable x(5), with variables x(j)(j>5)    *
C       *                 fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the adjusted density function of x(5) over  *
C       *                 related interval(s).                                  *
C       *                                                                       *
C       *       CALLED BY:              SMINX   SMINXP   SXPMAX   SXLXR         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM5   REGION                          *
C       *                               SMINXP  SXPMAX  SXLXR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZP4                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP(xr(6),6,zp5)                     *
C       *                               SXPMAX(xl(6),6,zp5)                     *
C       *                               SXLXR(6,zp5)                            *
C       *                               SMINX(6,zp5)                            *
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
	external zp4
        dx=(xmax(5)-xmin(5))/(nn1-1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(5)+(ii-1)*dx
C    varying only x(5) along the endpoints
        xt(ii)=xts
        x(5)=xts
C    call the user fuction to calculate phi(ii)
        call xlim5(phi(ii))
C    adjust sign of phi according to ksgn (1 if '<', -1 if '>'):
c       phi(ii)=ksgn(5)*phi(ii)
   10   continue
C    adjust sign of phi0 according to ksgn (1 if '<', -1 if '>'):
c       phi0(5)=ksgn(5)*phi0(5)
C assign mean back to x(5)
        x(5)=xm(5)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,phi0(5),i(5),xl(5),xr(5))
C the number of interval(s) is 1:
	if (i(5) .eq. 1) then
	    if ((xr(5) .le. xmin(5)) .or. (xl(5) .ge. xmax(5))) then
		zp5 = 0.0
	    else
		if (xl(5) .le. xmin(5)) then
C the probability from xmin(5) to xr(5):
		    zp5 = sminxp(xr(5),5,zp4)
		elseif (xr(5) .ge. xmax(5)) then
C the probability from xl(5) to xmax(5):
		    zp5 = sxpmax(xl(5),5,zp4)
		else
C the probability from xl(5) to xr(5):
		    zp5 = sxlxr(5,zp4)
		endif
	    endif
C the number of interval(s) is 2:
	else
	    if (xl(5) .le. xmin(5)) then
		z1 = 0.0
	    else
		if (xl(5) .ge. xmax(5)) xl(5) = xmax(5) - ep(5)
C the probability from xmin(5) to xl(5):
		z1 = sminxp(xl(5),5,zp4)
	    endif
	    if (xr(5) .ge. xmax(5)) then
		z2 = 0.0
	    else
		if (xr(5) .le. xmin(5)) xr(5) = xmin(5) + ep(5)
C the probability from xr(5) to xmax(5):
		z2 = sxpmax(xr(5),5,zp4)
	    endif
C the total probability:
	    zp5 = z1 + z2
	endif
	return
	end
c  *********
	real function zp4()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP4                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C       *                 the random variable x(4), with variables x(j)(j>4)    *
C       *                 fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the adjusted density function of x(4) over  *
C       *                 related interval(s).                                  *
C       *                                                                       *
C       *       CALLED BY:              SMINX   SMINXP   SXPMAX   SXLXR         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM4   REGION                          *
C       *                               SMINXP  SXPMAX  SXLXR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZP3                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP(xr(5),5,zp4)                     *
C       *                               SXPMAX(xl(5),5,zp4)                     *
C       *                               SXLXR(5,zp4)                            *
C       *                               SMINX(5,zp4)                            *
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
	external zp3
        dx=(xmax(4)-xmin(4))/(nn1-1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(4)+(ii-1)*dx
C    varying only x(4) along the endpoints
        xt(ii)=xts
        x(4)=xts
C    call the user fuction to calculate phi(ii)
        call xlim4(phi(ii))
C    adjust sign of phi according to ksgn (1 if '<', -1 if '>'):
c       phi(ii)=ksgn(4)*phi(ii)
   10   continue
C    adjust sign of phi0 according to ksgn (1 if '<', -1 if '>'):
c       phi0(4)=ksgn(4)*phi0(4)
C assign mean back to x(4)
        x(4)=xm(4)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,phi0(4),i(4),xl(4),xr(4))
C the number of interval(s) is 1:
	if (i(4) .eq. 1) then
	    if ((xr(4) .le. xmin(4)) .or. (xl(4) .ge. xmax(4))) then
		zp4 = 0.0
	    else
		if (xl(4) .le. xmin(4)) then
C the probability from xmin(4) to xr(4):
		    zp4 = sminxp(xr(4),4,zp3)
		elseif (xr(4) .ge. xmax(4)) then
C the probability from xl(4) to xmax(4):
		    zp4 = sxpmax(xl(4),4,zp3)
		else
C the probability from xl(4) to xr(4):
		    zp4 = sxlxr(4,zp3)
		endif
	    endif
C the number of interval(s) is 2:
	else
	    if (xl(4) .le. xmin(4)) then
		z1 = 0.0
	    else
		if (xl(4) .ge. xmax(4)) xl(4) = xmax(4) - ep(4)
C the probability from xmin(4) to xl(4):
		z1 = sminxp(xl(4),4,zp3)
	    endif
	    if (xr(4) .ge. xmax(4)) then
		z2 = 0.0
	    else
		if (xr(4) .le. xmin(4)) xr(4) = xmin(4) + ep(4)
C the probability from xr(4) to xmax(4):
		z2 = sxpmax(xr(4),4,zp3)
	    endif
C the total probability:
	    zp4 = z1 + z2
	endif
	return
	end
c  *********
	real function zp3()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZP3                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C       *                 the random variable x(3), with variables x(j)(j>3)    *
C       *                 fixed.                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the adjusted density function of x(3) over  *
C       *                 related interval(s).                                  *
C       *                                                                       *
C       *       CALLED BY:              SMINX   SMINXP   SXPMAX   SXLXR         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM3   REGION                          *
C       *                               SMINXP  SXPMAX  SXLXR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZP2                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP(xr(4),4,zp3)                     *
C       *                               SXPMAX(xl(4),4,zp3)                     *
C       *                               SXLXR(4,zp3)                            *
C       *                               SMINX(4,zp3)                            *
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
	external zp2
        dx=(xmax(3)-xmin(3))/(nn1-1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
        xts=xmin(3)+(ii-1)*dx
C    varying only x(3) along the endpoints
        xt(ii)=xts
        x(3)=xts
C    call the user fuction to calculate phi(ii)
        call xlim3(phi(ii))
C    adjust sign of phi according to ksgn (1 if '<', -1 if '>'):
c       phi(ii)=ksgn(3)*phi(ii)
   10   continue
C    adjust sign of phi0 according to ksgn (1 if '<', -1 if '>'):
c       phi0(3)=ksgn(3)*phi0(3)
C assign mean back to x(3)
        x(3)=xm(3)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,phi0(3),i(3),xl(3),xr(3))
C the number of interval(s) is 1:
	if (i(3) .eq. 1) then
	    if ((xr(3) .le. xmin(3)) .or. (xl(3) .ge. xmax(3))) then
		zp3 = 0.0
	    else
		if (xl(3) .le. xmin(3)) then
C the probability from xmin(3) to xr(3):
		    zp3 = sminxp(xr(3),3,zp2)
		elseif (xr(3) .ge. xmax(3)) then
C the probability from xl(3) to xmax(3):
		    zp3 = sxpmax(xl(3),3,zp2)
		else
C the probability from xl(3) to xr(3):
		    zp3 = sxlxr(3,zp2)
		endif
	    endif
C the number of interval(s) is 2:
	else
	    if (xl(3) .le. xmin(3)) then
		z1 = 0.0
	    else
		if (xl(3) .ge. xmax(3)) xl(3) = xmax(3) - ep(3)
C the probability from xmin(3) to xl(3):
		z1 = sminxp(xl(3),3,zp2)
	    endif
	    if (xr(3) .ge. xmax(3)) then
		z2 = 0.0
	    else
		if (xr(3) .le. xmin(3)) xr(3) = xmin(3) + ep(3)
C the probability from xr(3) to xmax(3):
		z2 = sxpmax(xr(3),3,zp2)
	    endif
C the total probability:
	    zp3 = z1 + z2
	endif
        return 
        end
C *************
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
C       *                               SXPMAX(xl(3),3,zp2)                     *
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
c       phi(ii)=ksgn(2)*phi(ii)
   10   continue
C    adjust sign of phi0 according to ksgn (1 if '<', -1 if '>'):
c       phi0(2)=ksgn(2)*phi0(2)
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
