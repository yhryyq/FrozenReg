C ******************* from prog1N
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
