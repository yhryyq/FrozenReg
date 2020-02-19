c LinzFR.f to calculate failure rate after Linz
C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:     LinzFR                                        *
C       *                                                                       *
C       *       PURPOSE:  Calculate failure rate after running Linz.            *
C       *                                                                       *
C       *       METHOD:   Calling NDTR to evaluate.                             *
C       *                                                                       *
C       *       CALLS:    NDTR                                                  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
	character*1 opt
	character*30 aaa
C  Read in zmean, zsigma and constraint condition:
        open(8,file='z_distr.info',status='old')
        rewind(8)
        read(8,*) zmean,zsigma
c       write(6,*) 'zmean,zsigma =',zmean,zsigma
        close(8)
        open(8,file='R000.FRopt',status='old')
        rewind(8)
        read(8,*) opt
c       write(6,*) 'opt =',opt
        close(8)
	if (opt .eq. 'a') then
        open(8,file='R000.FRup',status='old')
        rewind(8)
        read(8,*) zu
c       write(6,*) 'zu = ',zu
        close(8)
	ub=(zu-zmean)/zsigma
C  Call subroutine NDTR to evaluate normal distribution cumprob:
	call ndtr(ub,pb,db)
c       write(6,*) 'pb = ',pb
C  The Failure Rate:
        ieta=1.e6*pb
c       write(6,*) 'ieta = ',ieta
        elseif (opt .eq. 'b') then
        open(8,file='R000.FRlo',status='old')
        rewind(8)
        read(8,*) zl
        close(8)
        ua=(zl-zmean)/zsigma
        call ndtr(ua,pa,da)
        ieta=1.e6*(1.-pa)
        elseif (opt .eq. 'c') then
        open(8,file='R000.FRup',status='old') 
        rewind(8) 
        read(8,*) zu 
        close(8)
	open(8,file='R000.FRlo',status='old')
        rewind(8)
        read(8,*) zl
        close(8)
        ua=(zl-zmean)/zsigma 
        call ndtr(ua,pa,da)  
        ub=(zu-zmean)/zsigma
        call ndtr(ub,pb,db)  
        ieta=1.e6*(pb-pa)     
        elseif (opt .eq. 'd') then
        open(8,file='R000.FRup',status='old')
        rewind(8)
        read(8,*) zu
        close(8)
        open(8,file='R000.FRlo',status='old')
        rewind(8)
        read(8,*) zl
        close(8)
        ub=(zu-zmean)/zsigma
        call ndtr(ub,pb,db)
        ieta=1.e6*pb
        ua=(zl-zmean)/zsigma 
        call ndtr(ua,pa,da) 
        ieta=ieta+1.e6*(1.-pa)
	endif
        open(8,file='LinFR.cstinfo')
	rewind(8)
	read(8,*) aaa
	close(8)
	open(9,file='LinFR.rst')
	rewind(9)
C  Write out result:
        write(9,*) ' '
        write(9,*) ' ***************************************************
     1*************************'
        write(9,*) ' '
        write(9,52) ieta
        write(9,*) ' '
        write(9,*) ' ***************************************************
     1*************************'
  53    format (13x,a30,8x,i7,' / 10**6')
  52    format (  '                    FAILURE RATE = ',i7,' / 10**6')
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
