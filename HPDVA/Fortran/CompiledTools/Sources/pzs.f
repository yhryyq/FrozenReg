c pzs.f
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     PZ1                                          *
C      *                                                                       *
C      *       PURPOSE:  Support ZZZP  in computing the failure probability    *
C      *                                                                       *
C      *       METHOD:                                                         * 
C      *                                                                       *
C      *       CALLED BY:              ZZZP                                    *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      NDTR                                    *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        SMINXP2                           *
C      *                                                                       *
C      *       CALLING SEQUENCE:       PZ1(xxl,xxr)                            *
C      *       ARGUMENTS:              xxl - the left point                    *
C      *                               xxr - the right point                   *
C      *                                                                       *
C      *          INPUT:               xxl, xxr                                *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1   B2                         *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *************************************************************************

        real function PZ1(xxl,xxr)
        real xxr,xxl
	common /b1/     xm(10),sgx(10) 
c                                   iy is the distribution type
	common /b2/     inta(10),ep(10),iy(10)

	common /xlimc/  xmax(50), xmin(50), x(50)
c       ur is a point
c       pr is the cumulative probability
c       dr is the density probability
	real   ur, pr, dr	
        select case (iy(1))
        case (1) 	
C normal distrib:
		ur = (xxr - xm(1)) / sgx(1) 
		Call ndtr(ur,pr,dr)         
		pz1  = pr
        case (2)
C uniform dist:
		pz1  = (xxr - xmin(1))/(xmax(1) - xmin(1))
        case (3)
C exponential dist:
		xxr2 = xxr - xmin(1)	 		
		pz1  = (1.0  - exp(-xxr2/xm(1)))/.998653
        case (4)
C  empirical dist:
		pz1  = sminxp2(xxr, 1)
        case default
               open(8,file='R000.exit')
               rewind(8)
               write(8,*)' unknown distribution for X1 '
               close(8)	
	end select
        return
        end 

C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     PZ2                                          *
C      *                                                                       *
C      *       PURPOSE:  Support ZZZP  in computing the failure probability    *
C      *                                                                       *
C      *       METHOD:                                                         * 
C      *                                                                       *
C      *       CALLED BY:              ZZZP                                    *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      NDTR                                    *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        SXLXR2                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       PZ1(xxl,xxr)                            *
C      *       ARGUMENTS:              xxl - the left point                    *
C      *                               xxr - the right point                   *
C      *                                                                       *
C      *          INPUT:               xxl, xxr                                *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1   B2                         *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *************************************************************************
        Real Function PZ2(xxl,xxr)
        real xxr,xxl
	common /b1/     xm(10),sgx(10) 
c                                   iy is the distribution type
	common /b2/     inta(10),ep(10),iy(10)

	common /xlimc/  xmax(50), xmin(50), x(50)
c       ur is a point
c       pr is the cumulative probability
c       dr is the density probability
	real   ur, pr, dr
        real   ul, pl, dl	
        select case (iy(1))
        case(1)	
C normal distrib:
		ur = (xxr - xm(1)) / sgx(1) 
		ul = (xxl - xm(1)) / sgx(1)
		Call ndtr(ur,pr,dr)    
     		Call ndtr(ul,pl,dl)    
		pz2  = pr - pl
        case(2)
C uniform dist:
		pz2  = (xxr-xxl)/(xmax(1) - xmin(1))
        case(3)
C exponential dist:
                xxl2 = xxl - xmin(1)	
		xxr2 = xxr - xmin(1)	 		
		pz2  = (exp (- xxl2/xm(1)) - exp(-xxr2/xm(1)))/.998653
        case(4)
C  empirical dist:
		pz2  = sxlxr2(xxl,xxr)
        case default
               open(8,file='R000.exit')
               rewind(8)
               write(8,*)' unknown distribution for X1 '
               close(8)	
	end select
        return
        end 

C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     PZ3                                          *
C      *                                                                       *
C      *       PURPOSE:  Support ZZZP  in computing the failure probability    *
C      *                                                                       *
C      *       METHOD:                                                         * 
C      *                                                                       *
C      *       CALLED BY:              ZZZP                                    *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      NDTR                                    *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        SXPMAX2                                 *
C      *                                                                       *
C      *       CALLING SEQUENCE:       PZ3(xxl,xxr)                            *
C      *       ARGUMENTS:              xxl - the left point                    *
C      *                               xxr - the right point                   *
C      *                                                                       *
C      *          INPUT:               xxl, xxr                                *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1   B2                         *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *************************************************************************
        Real Function PZ3(xxl,xxr)
        real xxr,xxl
	common /b1/     xm(10),sgx(10) 
c                                   iy is the distribution type
	common /b2/     inta(10),ep(10),iy(10)

	common /xlimc/  xmax(50), xmin(50), x(50)
c       ur is a point
c       pr is the cumulative probability
c       dr is the density probability
	real   ur, pr, dr	
        select case (iy(1))
        case(1)	
C normal distrib:
               ul = (xxl - xm(1)) / sgx(1)
               Call ndtr(ul,pl,dl)
               pz3  = 1.0 - pl
        case(2)
C uniform dist:
               pz3  = (xmax(1) - xxl)/(xmax(1) - xmin(1))
        case(3)
C exponential dist:
                xxl2 = xxl - xmin(1)	
		xxr2 = xmax(1) - xmin(1)	 		
		pz3  = (exp (- xxl2/xm(1)) - exp(-xxr2/xm(1)))/.998653
        case(4)
C  empirical dist:
		pz3  = sxpmax2(xxl,1)
        case default
               open(8,file='R000.exit')
               rewind(8)
               write(8,*)' unknown distribution for X1 '
               close(8)	
	end select
        return
        end 
 
 
