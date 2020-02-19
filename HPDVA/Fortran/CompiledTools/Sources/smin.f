	subroutine hj(m,z,h)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        HJ                                      *
C       *                                                                       *
C       *       PURPOSE:  Refine the iterated integral array z at the m-th RV   *
C       *                 level to a new array h, from xmin(m) to xmax(m).      *
C       *                                                                       *
C       *       METHOD:   Use linear interpolation.                             *
C       *                                                                       *
C       *       CALLED BY:      SMINX                                           *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL HJ(m,z(1,m-1),h)x                                       *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   -  the random variable index                *
C       *                       Z   -  the iterated integral array up to m      *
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
C the increment unit for the subinterval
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
	real function rintg(m,n,gh)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     RINTG                                        *
C       *                                                                       *
C       *       PURPOSE:  Integrate the density function gh from xmin(m) to     *
C       *                 xmax(m) with n integration points.                    *
C       *                                                                       *
C       *       METHOD:   Numerical integration by linear interpolation.        *
C       *                                                                       *
C       *       CALLED BY:              SMINX                                   *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        (NONE)                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       RINTG(m,nnpp(m),gxh(1,m))               *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   - the random variable index                 *
C       *                       N   - # of integration points                   *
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
	    s=0.0
	    do 2 l = 1, nq
C sum up areas
		s=s+ddx(m)*(gh(l+1)+gh(l))/2.
2	    continue
            rintg=s
	return
	end
c  ********
	real function sminx(m,zpp,zval)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SMINX                                        *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability up to the random      *
C       *                 variable x(m) from xmin(m) to xmax(m).                *
C       *                                                                       *
C       *       METHOD:   Determine and refine the density function. Then call  *
C       *                 RINTG for integration.                                *
C       *                                                                       *
C       *       CALLED BY:              FDENF   ZP[2-9]                         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      HJ                                      *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG                                   *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINX(10,zp9) ... SMINX(2,zp)           *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   - the random variable index                 *
C       *                       ZPP - the density function                      *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B4   B6   B9          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
        dimension zval(1)
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b2/i(10),ep(10),ix(10)
	common /b3/np,l,nn,nn1
	common /b4/lp(10),lpp(10)
	common /b6/ddx(10),del(10),dx(10)
	common /b9/gx(201,10)
	dimension gxh(201,10),z(51,49),h(201),nnpp(10)
	lpp(m) = l
	nnpp(m) = nn1
	x(m) = xmin(m)
C create the density array z
	do 2 jm = 1, lpp(m)
	    z(jm,m-1) = zpp(zval)
	    x(m) = x(m) + dx(m)
2	continue
C refine z into h
	call hj(m,z(1,m-1),h)
C combine into m-th RV density function
c        write(6,*) ' In sminx, array gx = ',(gx(jm,m),jm=1,nn1)
	do 3 k = 1, nnpp(m)
3	    gxh(k,m) = h(k) * gx(k,m)
c        write(6,*) ' In sminx, array gxh = ',(gxh(jm,m),jm=1,nn1)
C numerical integration
	sminx =  rintg(m,nnpp(m),gxh(1,m))
c        write(6,*) ' In sminx, sminx = ',sminx
	return
	end
