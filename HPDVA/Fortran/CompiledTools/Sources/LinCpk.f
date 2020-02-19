c LinCpk.f to calculate various Cpk's for Linear 
C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:     LinCpk                                        *
C       *                                                                       *
C       *       PURPOSE:  Adjust Linear results with user provided Cpk's.       *
C       *                                                                       *
C       *       METHOD:   Adjust results divided by Cpk (in increasing order).  *
C       *                 Result for Cpk = 1.0 is always provided first.        *
C       *                                                                       *
C       *       CALLS:    SEQU                                                  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
        dimension cpk(20), sigma(20)
        open(8,file='z_distr.info',status='old')
        rewind(8)
C  Read in Linear results:
        read(8,*) zmean,zsigma,tolm,tolp
        close(8)
        zmin=zmean-3*zsigma
        zmax=zmean+3*zsigma
	index=0
        open(8,file='LinFR.dat',status='old',err=100)
	rewind(8)
        do 10 j=1,20
C  Read in Cpk values:
 	read(8,*,END=15) cpk(j)
        index=index+1
  10    continue
  15    continue
C  Order Cpk's values in increasing order:
        call sequ(cpk,index)
	do 20 j=1, index
C  Adjust sigma accordingly:
	 sigma(j)=zsigma/cpk(j)
  20    continue
        close(8)
 100    continue
  50    format('                       MEAN   =   ',f12.5)
  52    format('    ',f4.1,5f12.5)
	open(9,file='LinCpk.rst')
	rewind(9)
C  Write out results:
        write(9,*) ' '
        write(9,*) ' ****************************************************
     1************************'
        write(9,*) ' '
        write(9,50) zmean
        write(9,*) '     -----------------------------------------------
     1------------------'
        write(9,*) '         |        Normal Distribution        |      
     1Worst Case        |'
        write(9,*) '     -----------------------------------------------
     1------------------'
        write(9,*) '     Cpk |   Sigma        Zmin        Zmax   |     M
     1in         Max    |'
        write(9,*) '  -------------------------------------------------- 
     1---------------------'
C  Results for Cpk = 1.0:
        write(9,52) 1.0,zsigma,zmin,zmax,zmean-tolm,zmean+tolp
	do 300 j=1,index
        if (Cpk(j) .eq. 1.0) goto 300
C  Other results:
        write(9,52) Cpk(j),sigma(j),zmean-3*sigma(j),zmean+3*sigma(j),zm 
     1ean-tolm/cpk(j),zmean+tolp/cpk(j)
 300    continue
        write(9,*) ' '
        write(9,*) ' ****************************************************
     1************************'
        close(9)
	stop
	end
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
