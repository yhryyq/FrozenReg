c LinFR.f to calculate failure rates after Linear 
C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:     LinFR                                         *
C       *                                                                       *
C       *       PURPOSE:  Calculate failure rate after running Linear and       *
C       *                 (optionally) LinCpk. Also, output datafiles for       *
C       *                 Linear & Log plots.                                   *
C       *                                                                       *
C       *       METHOD:   Calling SEQU to order Cpk values, and NDTR to         *
C       *                 evaluate failure rates.                               *
C       *                                                                       *
C       *       CALLS:    NDTR, SEQU                                            *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
        dimension cpk(20), ieta(20), sigma(20)
	character*1 opt
C  Read in zmean, zsigma, Cpk values and constraint condition:
        open(8,file='z_distr.info',status='old')
        rewind(8)
        read(8,*) zmean,zsigma
        close(8)
        zmin=zmean-3*zsigma
        zmax=zmean+3*zsigma
	index=1
	cpk(1)=1.0
	 sigma(1)=zsigma/cpk(1)
        open(8,file='LinFR.dat',status='old',err=100)
	rewind(8)
        do 10 j=2,50
 	read(8,*,END=15) cpk(j)
        index=index+1
  10    continue
  15    continue
	close(8)
C  Sequence Cpk values in increasing order:
        call sequ(cpk,index)
	do 20 j=2, index
	 sigma(j)=zsigma/cpk(j)
  20    continue
 100    continue
        open(8,file='R000.FRopt',status='old')
        rewind(8)
        read(8,*) opt
        close(8)
	if (opt .eq. 'a') then
        open(8,file='R000.FRup',status='old')
        rewind(8)
        read(8,*) zu
        close(8)
	do 21 j=1, index
	zmin=zmean-3*sigma(j)
	zmax=zmean+3*sigma(j)
	ub=(zu-zmean)/sigma(j)
C  Call subroutine NDTR to evaluate normal distribution cumprob:
	call ndtr(ub,pb,db)
C  The Failure Rate:
        ieta(j)=1.e6*pb
  21	continue
        elseif (opt .eq. 'b') then
        open(8,file='R000.FRlo',status='old')
        rewind(8)
        read(8,*) zl
        close(8)
        do 22 j=1, index 
        zmin=zmean-3*sigma(j) 
        zmax=zmean+3*sigma(j) 
        ua=(zl-zmean)/sigma(j)
        call ndtr(ua,pa,da)
        ieta(j)=1.e6*(1.-pa)
  22    continue
        elseif (opt .eq. 'c') then
        open(8,file='R000.FRup',status='old') 
        rewind(8) 
        read(8,*) zu 
        close(8)
	open(8,file='R000.FRlo',status='old')
        rewind(8)
        read(8,*) zl
        close(8)
        do 23 j=1, index  
        zmin=zmean-3*sigma(j)  
        zmax=zmean+3*sigma(j) 
        ua=(zl-zmean)/sigma(j) 
        call ndtr(ua,pa,da)  
        ub=(zu-zmean)/sigma(j) 
        call ndtr(ub,pb,db)  
        ieta(j)=1.e6*(pb-pa)     
  23    continue
        elseif (opt .eq. 'd') then
        open(8,file='R000.FRup',status='old')
        rewind(8)
        read(8,*) zu
        close(8)
        open(8,file='R000.FRlo',status='old')
        rewind(8)
        read(8,*) zl
        close(8)
        do 24 j=1, index
        zmin=zmean-3*sigma(j)
        zmax=zmean+3*sigma(j)
        ub=(zu-zmean)/sigma(j)
        call ndtr(ub,pb,db)
        ieta(j)=1.e6*pb
  25    continue
        ua=(zl-zmean)/sigma(j) 
        call ndtr(ua,pa,da) 
        ieta(j)=ieta(j)+1.e6*(1.-pa)
  24    continue
	endif
	if (index .gt. 1) then
C  Prepare data files for plot:
	  open(8,file='R000.FRfile')
	  open(9,file='R000.FR_logfile')
	  rewind(8)
	  rewind(9)
	  do 27 j=1,index
	   write(8,*) cpk(j),ieta(j)
	   if (ieta(j) .ne. 0) write(9,*) cpk(j),ieta(j)
  27      continue
          close(8)
          close(9)
	istatus=0
	  do 28 j=1,index
	    istatus=istatus+1
  28      continue
        if (istatus .gt. 1) then
C  Create status file for Linear plot:
          open(8,file='Linear_status')
          rewind(8)
	  write(8,*) istatus
          close(8)
	endif
	istatus=0
	  do 29 j=1,index
	   if (ieta(j) .ne. 0) istatus=istatus+1
  29      continue
        if (istatus .gt. 1) then
C  Create status file for Log plot:
          open(8,file='Log_status') 
          rewind(8) 
          write(8,*) istatus 
          close(8) 
        endif
	endif
	open(9,file='LinFR.rst')
	rewind(9)
C  Write out results:
        write(9,*) ' '
        write(9,*) ' ***************************************************
     1*************************'
        write(9,*) ' '
	if (index .gt. 1) then
        write(9,*) '                           Cpk        Failure Rate'
        write(9,*) '                          -------------------------'
	endif
        if (index .eq. 1) then 
        write(9,52) ieta(1)
	else
        write(9,51) cpk(1),ieta(1)
        do 302 j=2,index 
	if (cpk(j) .ne. 1.0) then
        write(9,51) cpk(j),ieta(j)
	endif
 302    continue 
        endif
        write(9,*) ' '
        write(9,*) ' ***************************************************
     1*************************'
  51    format ( 26x,f4.1,5x,i7,' / 10**6')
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
c **************
C
        subroutine sequ(xn,nrv)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        SEQU                                    *
C       *                                                                       *
C       *       PURPOSE:  Sequence an array together with the indices in order  *
C       *                 of small to large.                                    *
C       *                                                                       *
C       *       METHOD:   Compare the pre-ordered segment with its following    *
C       *                 element and re-arrange the order if necessary.        *
C       *                                                                       *
C       *       CALLED BY:      MAIN PROGRAM                                    *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL SEQU (cpk,index)                                        *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       XN   - the original array                       *
C       *                       NRV  - # of elements                            *
C       *                                                                       *
C       *          OUTPUT:      XN   - the oredered array                       *
C       *                                                                       *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      dimension xn(1)
      do 100 i=2,nrv
C  compare pre-ordered segment with its following element:
      xi=xn(i)
      do 200 j=1,i-1
      xj=xn(j)
C  go to iteration if order remains
      if(xj.le.xi) go to 200
C  otherwise, rearrange order with the element:
      jk=i
      do 300 k=j,i-1
      jk=jk-1
      jk1=jk+1
C    move one step to the right and adjust the index:
      xn(jk1)=xn(jk)
  300 continue
C    set the element and corresponding index to proper places:
      xn(j)=xi
      go to 100
  200 continue
  100 continue
      return
      end
