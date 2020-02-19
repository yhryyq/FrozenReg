c pz.f
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     PZ1                                          *
C      *                                                                       *
C      *       PURPOSE:  Calculate the failure probability                     *
C      *                                                                       *
C      *       METHOD:                                                         * 
C      *                                                                       *
C      *       CALLED BY:              ZZZP                                    *
C      *                                                                       *
C      *       CALLS SUBROUTINES:     SMINXP2                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        NDTR, SMINXP2                           *
C      *                                                                       *
C      *       CALLING SEQUENCE:       PZ1()                                   *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:      Uses data in common blocks                       *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B10                   *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *************************************************************************

        Real Function PZ1()
	common /b1/     xm(10),sgx(10) 
c                                   iy is the distribution type
	common /b2/     inta(10),ep(10),iy(10)
	common /b10/    xl(10),xr(10)
	common /xlimc/  xmax(50), xmin(50), x(50)
c       ur is a point
c       pr is the cumulative probability
c       dr is the density probability
	real   ur, pr, dr		
C normal distrib:
	if (iy(1) .eq. 1) then
		ur = (xr(1) – xm(1)) / sgx(1) 
		Call ndtr(ur,pr,dr)         
		pz1  = pr
C uniform dist:
	Else if (iy(1) .eq. 2) then
		pz1  = (xr(1) – xmin(1))/(xmax(1) – xmin(1))
C exponential dist:
	Else if (iy(1) .eq. 3) then
c  ? why not just set xl to 0
		xl(1) = xmin(1) – xmin(1)	 
		xr(1) = xr(1) – xmin(1)
		pz1  = (1  – exp(-xr(1)/xm(1))/.998653
C  empirical dist:
	Else if (iy(1) .eq. 4) then
		pz1  = sminxp2(xr(1), 1)
        else
               open(8,file='R000.exit')
               rewind(8)
               write(8,'(a )')' unknown distrribution for X1 '
               close(8)	
	end if 
        return
        end 
