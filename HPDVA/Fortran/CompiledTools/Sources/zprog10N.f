c  zprog10N.f:
C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:  FRate-2:  for 2..9  RVs                          * 
C       *                     ( for za and zb in data form & #RV > 1)           *
C       *           (FRate-2 is for when za & zb both depend on x1..x9)         *
C       *                                                                       *
C       *       PURPOSE:  Calculate failure rate for from 2 RVs to              *
C       *                 9 RVs with 2 constraints                              *
C       *                                                                       *
C       *       METHOD:   Using user provided RV distribution info, z  datafile *
C       *                 and the constraint conditions do the search and calcu-*
C       *                 lation. All z values are calculated through Lagrange  *
C       *                 interpolation.                                        *
C       *                                                                       *
C       *       CALLS:    NDTR, ZZZP, ROOT, REGION2, RINTG1, POLINT, MYHANDLER, *
C       *                 GETZ0, MOMENT, QSF, prog1N, ZREAD                     *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B6   B9   B10    *
C       *                               B11     YARG                            *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *************************************************************************
C
C  Declare interface datafiles & variables:
	character*50 datatmp,datafile,dataout,empfile,denfile,rsltfile
        character*50 varfile,filename(10)
        character*7  var(10),id1(10)
        character*4  nch(5)
        dimension zzx(10)
        dimension um(5),cfx(201),epss(3),xval(201),gval(201)
	common /b1/ xm(10),sgx(10) 
c                                   iy is the distribution type
	common /b2/ inta(10),ep(10),iy(10)
	common /b3/ np,l,nn,nn1
	common /b6/ ddx(10),del(10),dx(10)
        common /b9/ gx(201,10)
        common /b11/ id,ilr,iq
	common /xlimc/ xmax(50), xmin(50), x(50)
        common /yarg/ val(10),ksgn(10),phi(201),xt(201)
C  ZZZP computes cum probability; myhandler handles Numerical Problems:
        external zzzp,myhandler
C  3,4,5 sigma cum probabilities:
        data epss/.00135,.000233,.0000317/
C  RV type:
        data nch/'Norm','Unif','Expo','Data','Func'/
        gp(a,b,c)=a*(.56422*exp(-(a*(c-b))**2))
        ihdl=ieee_handler('set','common',myhandler)
C  Read in RV, Constraint & z info:
        call getarg(1,datatmp)
        open(8,file=datatmp,status='old')
        rewind(8)
c  In tmp.dat (the name of the file is provided in the first argument 
c       to the main program), read the names of the files that hold
c       the data and results
        read(8,311) datafile
        read(8,311) dataout
        read(8,311) empfile
        read(8,311) denfile
        read(8,311) rsltfile
  311 format(a50)
c       Read tool number, itool; number random variables, nrv
c            number constraints, njc; and number for integration, l
        read(8,*) itool,nrv,njc,l
c   read z-data and modify them
        call zread
c
c       For each constraint, read a number -- what use?
        read(8,*) (inta(j),j=1,njc)
        close(8)

c       Protect against more than 10 random variables
        if(nrv.gt.10) call exit()
        open(8,file=empfile,status='old')
        rewind(8)
c       Read the names of the data files for the random variables
c       that are defined by emperical data
        read(8,*) (filename(j),j=1,nrv)
        close(8)
        call getarg(2,varfile)
        open(8,file=varfile)
        rewind(8)
c       In var.dat (the name of the file is provided in the second
c          argument to the main program), the external names of the
c          variables are read and stored in the var array
        do 44 j=1,nrv
        read(8,*) var(j)
   44 continue
        close(8)
        open(7,file=datafile,status='old')
        rewind(7)
	open(9,file=rsltfile)
        open(11,file=dataout) 
c       Read the value of kopt, normally set to '1' in  R000.dat
        read(7,*) kopt
c       Then read the distribution type, iy, 
c                 the first parameter (usually the mean) xm,
c                 the second parameter (usually the sigma), sgx,
c                 the internal name (x01..x09), id1 for each
c                 random variable
        do 322 j=1,nrv
          read(7,*) iy(j),xm(j),sgx(j),id1(j)
  322   continue
c    
C  Write out data just read in:
        write(11,*) ' '
      write(11,*) '     RV              Mean(or Xmin)    Sigma(or Xmax) 
     1 Type'
      write(11,*) ' ----------------------------------------------------
     1-----'
      do 61 j=1,nrv
      jj=iy(j)
      if(j.le.9) then
        if (jj.eq.4) then
          write(11,123) j,var(j),xm(j),sgx(j),nch(jj),filename(j)
        else
          write(11,23) j,var(j),xm(j),sgx(j),nch(jj)
        endif
      else
        if (jj.eq.4) then
          write(11,129) j,var(j),xm(j),sgx(j),nch(jj),filename(j)
        else
          write(11,29) j,var(j),xm(j),sgx(j),nch(jj)
        endif
      endif
   61 continue
   23 format('  x0',i1,' = ',a8,2e18.7,a6)
  123 format('  x0',i1,' = ',a8,2e18.7,a6,'(',a10,')')
  129 format('  x',i2,' = ',a8,2e18.7,a6,'(',a10,')')
   29 format('  x',i2,' = ',a8,2e18.7,a6)
      write(11,*) ' '
      close(11)
   62 continue
      eps=epss(kopt)
      aeps=1.-(eps+eps)
c     kopt is not used
c     a=kopt+5
      a=8.
C  Get constraint constant and ksgn (-1 if '>'; +1 if '<'):
      call getz0(denfile,ksgn,val) 	
      do 99 j=1, njc			
	val(j)=ksgn(j)*val(j)		
   99 continue        
      close(7)
C  Assign #'s of various sizes of sub-intervals:
      nn=(l-1)*4
      ln = l - 1
      np = nn / ln
      nn1 = nn + 1
C  The major loop on random variables
      do 3 j = 1,nrv
        x(j)=xm(j)
C    For Normal Distribution:
	if (iy(j).eq. 1) then
C      internally, use 3 sigma normal distribution:
	    asgx = a * sgx(j)
	    xmin(j) = xm(j) - asgx / 2.0
	    xmax(j) = xmin(j) + asgx
	    xa = .70711/sgx(j)
C    For Uniform Distribution:
	elseif (iy(j) .eq. 2) then
	    xmin(j) = xm(j)
	    xmax(j) = sgx(j)
	    xm(j) = (xmax(j)+xmin(j))/2.
	    sgx(j) = (xmax(j)-xmin(j))/3.4641
	    asgx = xmax(j)-xmin(j)
C    For Exponential Distribution:
	elseif (iy(j) .eq. 3) then
C      internally, use 6.61 sigma for exponential distribution:
            xmin(j)=xm(j)-sgx(j)
            xmax(j)=xm(j)+5.61*sgx(j)
            asgx=xmax(j)-xmin(j)
C      modify here for the density function zp (not a good fix):
            xm(j)=sgx(j)
C    For internal Data Type Distribution (Data,Func):
	elseif (iy(j) .le. 5) then
            open(8,file=filename(j),status='old')
            rewind(8)
	    read(8,*) spread,xmin(j),xmax(j),nout1
	    xm(j) = (xmax(j)+xmin(j))/2.
	    sgx(j) = (xmax(j)-xmin(j))/spread
	    asgx = xmax(j)-xmin(j)
C      read in density array:
	    do 1 k = 1, nout1
	      read(8,*) xval(k),gval(k)
1	    continue
            close(8)
C    Dummy case (segmented):
         elseif ( iy(j) .eq. 6) then
           open(8,file=filename(j),status='old')
           rewind(8)
           read(8,*) spread,xmin(j),xmax(j),nout1
           do 21 k = 1,nout1
            read(8,*) xval(k),gval(k)
   21      continue
           close(8)
           xm(j)=(xmax(j)+xmin(j))/2.
           sgx(j)=(xmax(j)-xmin(j))/spread
           asgx=xmax(j)-xmin(j)
        else
            open(8,file='R000.exit')
            rewind(8)
            write(8,'(a )')' unknown distr '
            close(8)
	    stop
        endif
C  Assign various sizes of sub-intervals:
	dx(j) = asgx / ln
	ddx(j) = asgx / nn
        del(j) = ddx(j) / 2.0
	y = xmin(j)
C  Create finer density array:
	do 2 k = 1, nn1
	   if (iy(j) .eq. 1) then
              gx(k,j) = gp(xa, xm(j), y)
	   elseif (iy(j) .eq. 2) then
              gx(k,j) = 1./(xmax(j)-xmin(j))
	   elseif (iy(j) .eq. 3) then
              ye=y-xmin(j)
              gx(k,j) = exp(-ye/xm(j))/xm(j)
           elseif ( iy(j) .le. 5 ) then
C    linear interpolation:
        if (y .gt. xval(nout1)) y=xval(nout1)
 	call polint(xval,gval,nout1,y,deny,deltay)
            gx(k,j) = deny
          elseif (iy(j) .eq. 6) then
               if (nn1.eq.nout1) then
                  gx(k,j)=gval(k)
               else
c    linear interpolation:
               if (y .gt. xval(nout1)) y=xval(nout1)
                  call polint(xval,gval,nout1,y,deny,deltay) 
                  gx(k,j)=deny
               endif
          else
	 endif
		y = y + ddx(j)
2       continue
        if(iy(j).ge.4) then
           kopt=spread+.1-5.
           aeps=1.-2.*epss(kopt)
C    get the whole array of cum function cfx:
           call qsf(ddx(j),gx(1,j),cfx,nn1)
C    adjust density to give total cum density to be 1:
      do 46 k=1,nn1
         gx(k,j)=1./cfx(nn1)*gx(k,j)
   46 continue
c     Call subroutine moment:
            call moment(xmin(j),ddx(j),nn1,gx(1,j),um,1)
C  to get the mean:
            xm(j)=um(1)
            endif

3	continue
c  
C  Always consider case '<':
        id=1
C  fdenf() (in sprogs#.f) is obtained from the sequence of innermost
c           integrations 

        s=fdenf()
C  Transform into failure rate per million:
	ieta = 1.0e6 * s
C  Write out the result:
60    format(1x,76('*')//25x,'FAILURE RATE = ',i7,'/10**6'//1x,76('*'))
        write(9,60) ieta
        close(9)
	stop
	end
c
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
C       *       CALLED BY:      ZZZP                                            *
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
    1    P=1.0-P
    2    RETURN
      END
c ****************
	real function zzzp()
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZZZP                                         *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<v} w.r.t. the*
C       *                 random variable x(1) only, other variables are fixed. *
C       *                 Treating the the case Pr{z>v} is taken care of by     *
C       *                 "ksgn"                                                *
C       *                                                                       *
C       *       METHOD:   Integrate the density function of x(n) over related   *
C       *                 interval(s).                                          *
C       *                                                                       *
C       *       CALLED BY:              Main Program                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM1   REGION2   NDTR                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:                                                *
C       *                                                                       *
C       *       CALLING SEQUENCE:       ZZZP()                                  *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       V   - an array with the designated constraints  *
C       *                       N   - the random variable identifier            *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B10  B11         *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       ************************************************************************* 
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b1/xm(10),sgx(10)
	common /b2/i(10),ep(10),iy(10)
        common /b3/ np,l,nn,nn1
        common /b11/id,ilr,iq
        common /yarg/v(10),ksgn(10),phi(201),xt(201)

c        dimension v(1)
        real xxl, xxr
c       setting n to 1
        n = 1
        xminn = xmin(1)
        xmaxx = xmax(1)
        ddx=(xmax(1)-xmin(1))/nn
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,nn1
         xts=xmin(1)+(ii-1)*ddx
C    varying only x(1) along the endpoints
         x(1)=xts
         xt(ii)=xts
C    call the user function to calculate phi(ii)
         call xlim1(phi(ii))
   10   continue
C assign mean back to x(1)
        x(1)=xm(1)
C determine the number of the allowable interval(s) and the endpoints
        call region2(nn1,xt,phi,v(1),itype,xll,xrr)
        ka=itype
C  There will be re-labeling below of xll & xrr for itypes 1 & 2 
C  in order to use previous written logic 
	if ((ka .ne. 0)  .or. (ka .ne. 5))  then
	   if (ka .eq. 1) then  
              xla=xrr 
	   elseif (ka .eq. 2) then 
              xra=xll
	   else 
              xla = xll
              xra = xrr
	   endif
       endif
C-----------------------------------------Below for zb------------	
	do 11 ii=1, nn1						
           xts=xmin(n)+(ii-1)*ddx					
           x(n)=xts				
           xt(ii)=xts
           call xlim2(phi(ii))
   11   continue
        call region2(nn1,xt,phi,v(2),itype,xll,xrr)			
        kb = itype
        if ( (kb .ne. 0) .or. (kb .ne. 5)) then
           if (kb .eq. 1)  then
               xlb=xrr
           elseif (kb  .eq. 2) then
               xrb=xll
           else 
               xlb= xll
               xrb = xrr
           endif
        endif

        if ((ka .eq. 0) .OR. (kb .eq. 0)) then 
            zzzp = 0.0
            go to 123
        end if
        if (ka .eq. 5) then
        select case (kb)
        case (1)
             xxl  = xminn
             xxr  = xlb
             zzzp = pz1(xxl,xxr)
        case (2) 
             xxl  = xrb
             xxr  = xmaxx
             zzzp = pz3(xxl,xxr)
        case (3) 
             xxl  = xlb
             xxr  = xrb
             zzzp = pz2(xxl,xxr)
        case (4) 
             xxl  = xminn
             xxr  = xlb
             zzzp = pz1(xxl,xxr)
             xxl  = xrb
             xxr  = xmaxx
             zzzp = zzzp + pz3(xxl,xxr)
        case (5)
             zzzp = 1.0
        end select
        go to 123
        end if
        if (kb .eq. 5) then
        select case (ka)
        case (1)
             xxl  = xminn
             xxr  = xla
             zzzp = pz1(xxl,xxr)
        case (2)
             xxl  = xra
             xxr  = xmaxx
             zzzp = pz3(xxl,xxr)
        case (3) 
             xxl  = xla
             xxr  = xra
             zzzp = pz2(xxl,xxr)
        case (4) 
             xxl  = xminn
             xxr  = xla
             zzzp = pz1(xxl,xxr)
             xxl  = xra
             xxr  = xmaxx
             zzzp = zzzp + pz3(xxl,xxr)
        end select
        go to 123
        end if
C   Computing zzzp for the 56 possible cases of the 16 Combos of 
C   Failure Intervals of x(1) for ka & kb = 1,2,3,4:
C   Computing Prob for each combo of ka & kb
        select case (ka)
        case (1)
           select case (kb)
           case (1)
                if (xla .lt. xlb) then
                    xxl  = xminn
                    xxr  = xla
                    zzzp = pz1(xxl,xxr)
                else 
                    xxl  = xminn
                    xxr  = xlb
                    zzzp = pz1(xxl,xxr) 
                endif
           case (2)
                if (xla .lt. xrb) then
                    zzzp = 0.0 
                else 
                    xxl  = xrb
                    xxr  = xla
                    zzzp = pz2(xxl,xxr)  
                endif
           case (3)
                if (xla .lt. xlb) then
                   zzzp = 0.0 
                else
                   if  (xla .lt. xrb) then
                        xxl  = xlb
                        xxr  = xla
                        zzzp = pz2(xxl,xxr) 
                   else 
                        xxl  = xlb
                        xxr  = xrb
                        zzzp = pz2(xxl,xxr) 
                   endif
                endif
           case (4)
                if (xla .lt. xlb) then
                    xxl  = xminn
                    xxr  = xla
                    zzzp = pz1(xxl,xxr)
                else 
                   if (xla .lt. xrb) then 
                        xxl  = xminn
                        xxr  = xlb
                        zzzp = pz1(xxl,xxr) 
                   else 
                        xxl  = xminn
                        xxr  = xlb
                        zzzp = pz1(xxl,xxr) 
                        xxl  = xrb
                        xxr  = xla
                        zzzp = zzzp + pz2(xxl,xxr) 
                   endif
                endif
           end select
        case (2)
           select case (kb)
           case (1)
                if (xra .lt. xlb) then
                    xxl  = xra
                    xxr  = xlb
                    zzzp = pz2(xxl,xxr) 
                else
                    zzzp = 0.0
                endif
           case (2)
                if (xra .lt. xrb) then
                    xxl  = xrb
                    xxr  = xmaxx
                    zzzp = pz3(xxl,xxr) 
                else 
                    xxl  = xra
                    xxr  = xmaxx
                    zzzp = pz3(xxl,xxr) 
                endif  
           case (3)
                if (xra .lt. xlb) then
                    xxl  = xlb
                    xxr  = xrb
                    zzzp = pz2(xxl,xxr)
                else
                    if (xra .lt. xrb) then
                        xxl=xra
                        xxr=xrb
                        zzzp = pz2(xxl,xxr) 
                    else 
                        zzzp = 0.0
                    endif
                endif
           case (4)
                if (xra .lt. xlb) then
                    xxl  = xra
                    xxr  = xlb
                    zzzp = pz2(xxl,xxr) 
                    xxl  = xrb
                    xxr  = xmaxx
                    zzzp = zzzp + pz3(xxl,xxr)    
                else 
                    if (xra .lt. xrb) then
                        xxl  = xrb
                        xxr  = xmaxx
                        zzzp = pz3(xxl,xxr)  
                    else 
                        xxl  = xra
                        xxr  = xmaxx
                        zzzp = pz3(xxl,xxr)  
                    endif
                endif
           end select
        case (3)
           select case (kb)
           case (1)
                if  (xla .lt. xlb) then
                    if (xra .lt. xlb) then
                        xxl = xla
                        xxr = xra
                        zzzp = pz2(xxl,xxr)    
                    else
                        xxl  = xla
                        xxr  = xlb
                        zzzp = pz2(xxl,xxr)    
                    endif
                else 
                    zzzp = 0.0
                endif
           case (2)
                if  (xla .lt. xrb) then
                    if (xra .lt. xrb) then
                        zzzp = 0.0
                    else 
                        xxl  = xrb
                        xxr  = xra
                        zzzp = pz2(xxl,xxr)  
                    endif
                else 
                    xxl=xla
                    xxr=xra
                    zzzp=pz2(xxl,xxr) 
                endif
           case (3)
                if  (xla .lt. xlb) then
                    if (xra .lt. xlb) then
                        zzzp = 0.0
                    else
                        if (xra .lt. xrb) then 
                            xxl  = xlb
                            xxr  = xra
                            zzzp = pz2(xxl,xxr) 
                        else
                            xxl  = xlb
                            xxr  = xrb
                            zzzp = pz2(xxl,xxr) 
                        endif
                    endif
                else 
                    if (xla .lt. xrb) then 
                        if (xra .lt. xrb) then 
                            xxl  = xla
                            xxr  = xra
                            zzzp = pz2(xxl,xxr) 
                        else
                            xxl  = xla
                            xxr  = xrb
                            zzzp = pz2(xxl,xxr)  
                        endif
                    else 
                        zzzp = 0.0
                    endif
                endif
           case (4)
                if  (xla .lt. xlb) then
                    if (xra .lt. xlb) then
                        xxl  = xla
                        xxr  = xra
                        zzzp = pz2(xxl,xxr) 
                    else 
                        if (xra .lt. xrb) then 
                            xxl  = xla
                            xxr  = xlb
                            zzzp = pz2(xxl,xxr)
                        else
                            xxl  = xla
                            xxr  = xlb
                            zzzp = pz2(xxl,xxr) 
                            xxl  = xrb
                            xxr  = xra
                            zzzp = zzzp + pz2(xxl,xxr)
                        endif
                    endif
                else 
                    if (xla .lt. xrb) then
                        if (xra .lt. xrb) then
                            zzzp = 0.0
                        else
                            xxl  = xrb
                            xxr  = xra
                            zzzp = pz2(xxl,xxr)
                        endif
                    else 
                        xxl  = xla
                        xxr  = xra
                        zzzp = pz2(xxl,xxr)    
                    endif
                endif
           end select
        case (4)
           select case (kb)
           case (1)
                if  (xla .lt. xlb) then
                    if (xra .lt. xlb) then
                        xxl  = xminn
                        xxr  = xla
                        zzzp = pz1(xxl,xxr)
                        xxl  = xra	
                        xxr  = xlb
                        zzzp = zzzp + pz2(xxl,xxr)
                    else
                        xxl  = xminn	
                        xxr  = xla
                        zzzp = pz1(xxl,xxr)
                    endif
                else 
                    xxl  = xminn
                    xxr  = xlb
                    zzzp = pz1(xxl,xxr) 
                endif
           case (2)
                if  (xla .lt. xrb) then
                    if (xra .lt. xrb) then
                        xxl  = xrb	
                        xxr  = xmaxx
                        zzzp = pz3(xxl,xxr)    
                    else
                        xxl  = xra
                        xxr  = xmaxx
                        zzzp = pz3(xxl,xxr) 
                    endif
                else
                   xxl  = xrb
                   xxr  = xla
                   zzzp = pz2(xxl,xxr)
                   xxl  = xra
                   xxr  = xmaxx
                   zzzp = zzzp + pz3(xxl,xxr)
                endif
           case (3)
                if  (xla .lt. xlb) then
                    if (xra .lt. xlb) then
                        xxl  = xlb
                        xxr  = xrb
                        zzzp = pz2(xxl,xxr) 
                    else 
                        if (xra .lt. xrb) then 
                            xxl  = xra
                            xxr  = xrb
                            zzzp = pz2(xxl,xxr) 
                        else 
                            zzzp = 0.0
                        endif
                    endif
                else 
                    if (xla .lt. xrb) then
                        if (xra .lt. xrb) then 
                            xxl  = xlb
                            xxr  = xla
                            zzzp = pz2(xxl,xxr) 
                            xxl  = xra
                            xxr  = xrb
                            zzzp = zzzp + pz2(xxl,xxr)
                        else 
                            xxl  = xlb
                            xxr  = xla
                            zzzp = pz2(xxl,xxr)
                        endif
                    else 
                        xxl  = xlb
                        xxr  = xrb
                        zzzp = pz2(xxl,xxr)
                    endif
                endif
           case (4)
                if  (xla .lt. xlb) then
                    if (xra .lt. xlb) then 
                        xxl  = xminn
                        xxr  = xla
                        zzzp = pz1(xxl,xxr)
                        xxl  = xra
                        xxr  = xlb
                        zzzp = zzzp + pz2(xxl,xxr) 
                        xxl  = xrb
                        xxr  = xmaxx
                        zzzp = zzzp + pz3(xxl,xxr) 
                    else
                        if (xra .lt. xrb) then 
                            xxl  = xminn
                            xxr  = xla
                            zzzp = pz1(xxl,xxr)  
                            xxl  = xrb
                            xxr  = xmaxx
                            zzzp = zzzp + pz3(xxl,xxr) 
                        else 
                            xxl  = xminn
                            xxr  = xla
                            zzzp = pz1(xxl,xxr) 
                            xxl  = xra
                            xxr  = xmaxx
                            zzzp = zzzp + pz3(xxl,xxr) 
                        endif
                    endif
                else 
                    if (xla .lt. xrb) then
                       if (xra .lt. xrb)  then
                           xxl  = xminn
                           xxr  = xlb
                           zzzp = pz1(xxl,xxr)  
                           xxl  = xrb
                           xxr  = xmaxx
                           zzzp = zzzp + pz3(xxl,xxr)  
                       else
                           xxl  = xminn
                           xxr  = xlb
                           zzzp = pz1(xxl,xxr)  
                           xxl  = xra
                           xxr  = xmaxx
                           zzzp = zzzp + pz3(xxl,xxr)  
                       endif
                    else 
                       xxl  = xminn
                       xxr  = xlb
                       zzzp = pz1(xxl,xxr)  
                       xxl  = xrb
                       xxr  = xla
                       zzzp = zzzp + pz2(xxl,xxr)  
                       xxl  = xra
                       xxr  = xmaxx
                       zzzp = zzzp + pz3(xxl,xxr)  
                    endif
                endif
           end select
        end select	
  123	continue

	return
	end
C *********************
C
        subroutine root(x2,x1,phi2,phi1,phi0,xt)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        ROOT                                    *
C       *                                                                       *
C       *       PURPOSE:  Find the root x for the linear equation y=a+bx formed *
C       *                 from two given points in a plane.                     *
C       *                                                                       *
C       *       METHOD:   Solving the linear equation                           *
C       *                                                                       *
C       *       CALLED BY:      REGION2                                         *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL ROOT (x2,x1,phi2,phi1,phi0s,xt)                         *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       X2    - x coordinate of a given point           *
C       *                       X1    - x coordinate of another given point     *
C       *                       PHI2  - y coordinate of the first point         *
C       *                       PHI1  - y coordinate of the second point        *
C       *                       PHI0  - an arbitrary given y coordinate         *
C       *                                                                       *
C       *          OUTPUT:      XT    - the x coordinate corresponding to PHI0  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
c     given two points (x1,phi1), (x2,phi2) and phi0
c     set up the linear equation coefficients and solve for xt
      dx=x2-x1
      b=(phi2-phi1)/dx
      a=phi2-b*x2
      xt=(phi0-a)/b
      return
      end
C ***********************
C
        subroutine region2(kk,y,phi,V,itype,xll,xrr)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        REGION2                                 *
C       *                                                                       *
C       *       PURPOSE:  Find at most two intervals w/i [xmin(1),xmax(1)]      *
C       *                  for distribution integration:                        *
C       *                   if i=1, one interval is determined: [xll,xrr]       *
C       *                   if i=2, two intervals are found:                    *
C       *                       [xmin(1),xll] and [xrr,xmax(1)]                 *
C       *                                                                       *
C       *                 It will cause exit from the program while other types *
C       *                 are found.                                            *
C       *                                                                       *
C       *       METHOD:   Use the data points (y,phi)'s to determine the region *
C       *                 below phi0.                                           *
C       *                                                                       *
C       *       CALLED BY:             ZZZP                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      ROOT                                    *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL REGION2(KK,y,PHI,V,ITYPE,XLL,XRR)                      *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       KK      - # of data points                      *
C       *                       Y,PHI  - data points (in pairs)                *
C       *                       V       - constraint constant                   *
C       *                                                                       *
C       *          OUTPUT:      ITYPE  - 0 to 5 types of intervals              *
C       *                       XLL    - first endpoint determined              *
C       *                       XRR    - second endpoint determined             *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  B11 and XLIMC                           *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *************************************************************************
c    kk = # of data points
c    y  = x(1) where '1' is the rv identifier
c    y,phi = data points ( total # of pair = kk )
c    phi0 = constraint constant
c    i = # of region found with phi value <=(>=) phi0 if id=1(-1)
c       (i <= 2 allowable)
c    itype = the type of failure intervals (=0,...,5)
c    xl,xr = starting x and ending x of region with phi <= phi0
c            ( total # of pair = i )
c    itype = 0 means no region been found with phi value = phi0
c      common /b11/id,ilr,iq,itype
      common /b11/id,ilr,iq
      common /xlimc/ xmax(50), xmin(50), x(50)  
      dimension y(1),phi(1),xl(3),xr(3)
C # of allowable intervals found
      i=0
C # of roots(interval endpoinds) found
      ilr = 0
      phi0 = V
c      phi0s=id*phi0
      phi0s=phi0
c      phi1=id*phi(1)
      phi1=phi(1)
c iq=2, phi values > phi0s
      iq=2
      if(phi1.le.phi0s) then
c iq=1, phi values <= phi0s
      iq=1
      i=1
      xl(1)=y(1)
      endif
      x1=y(1)
      do 100 k=1,kk-1
c      phi2=id*phi(k+1)
      phi2=phi(k+1)
      x2=y(k+1)
      go to (110,120),iq
  110 continue
      if(phi2.le.phi0s) go to 130
C find xt whose linearly interpolated phi value is phi0s
      call root(x2,x1,phi2,phi1,phi0s,xt)
c      write(6,*) 'x1,x2,xt,iq=',x1,x2,xt,iq
c      write(6,*) 'phi1,phi2,phi0s=',phi1,phi2,phi0s
      xr(i)=xt
      ilr = ilr + 1
      i=i+1
      iq=2
      go to 130
  120 continue
      if(phi2.gt.phi0s) go to 130
C find xt whose linearly interpolated phi value is phi0s
      call root(x2,x1,phi2,phi1,phi0s,xt)
c      write(6,*) 'x1,x2,xt,iq=',x1,x2,xt,iq
c     write(6,*) 'phi1,phi2,phi0s=',phi1,phi2,phi0s
      if(i.eq.0) i=1
      iq=1
      xl(i)=xt
      ilr = ilr + 1
  130 continue
      x1=x2
      phi1=phi2
  100 continue
      if (ilr .gt. 2) then
c  3 or more roots were found during one particular integration region finding.
c  Computation is stopped at this point for main program. (TAVA will proceed to
c  do sensitivity analysis, which may also encounter similar situation). Any
c  results obtained and shown on screen are ok.
         open(8,file='R000.exit')
         rewind(8)
         write(8,*) ' more than 2 roots found, exit'
         close(8)
         call exit()
      end if
      if(iq.eq.1) xr(i)=y(kk)
      if(iq.eq.2 .and. i .gt. 0) i=i-1
c      write(6,*) 'i,iq,ilr=',i,iq,ilr
      if(i.eq.1) then
         xll=xl(1)
         xrr=xr(1)
      else
         xll=xr(1)
         xrr=xl(2)
      end if
C 	Identifying itypes below
      if (i .eq. 0 .and. ilr .eq. 0) then
          itype = 0
C         No root, just set xll and xrr to 0
          xll = 0.0
          xrr = 0.0
      else
        if (i .eq. 1) then
	  if (ilr .eq.  0)  then
              itype = 5
              xll = xmin(1)
              xrr = xmax(1)
          elseif ((xll .eq. xmin(1)) .and. (xrr .lt. xmax(1))) then
              itype = 1

          elseif ((xll .gt. xmin(1)) .and. (xrr .eq. xmax(1))) then
               itype = 2
          else
              itype = 3
          endif
       else 
            itype = 4
       end if
      end if
      return
      end
C *******************
c  subroutine polint to do  n-1 polinomial interpolation
C
        SUBROUTINE POLINT(XA,YA,N,X,Y,DY)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        POLINT                                  *
C       *                                                                       *
C       *       PURPOSE:  Use linear interpolation and given data arrays xa,ya  *
C       *                 to determine the value y corresponding to a given x.  *
C       *                 Array xa is assumed to be ordered and if x falls      *
C       *                 outside the range of xa, 0 will be assigned to y.     *
C       *                                                                       *
C       *       METHOD:   Linear interpolation                                  *
C       *                                                                       *
C       *       CALLED BY:      MAIN PROGRAM                                    *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL POLINT (xval,gval,nout1,y,deny,deltay)                  *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       XA   - the ordered array                        *
C       *                       YA   - the corresponding y-value array          *
C       *                       N    - the # of elements in arrays xa, ya       *
C       *                       X    - the given point                          *
C       *                                                                       *
C       *          OUTPUT:      Y    - the interpolated corresponding y-value   *
C       *                                                                       *
C       *          DUMMY:       DY                                              *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
 
      DIMENSION XA(1),YA(1)
        if (x .lt. xa(1) .or. x .gt. xa(n)) then
C assign 0 to y if x lies outside the range of xa
          y = 0.0
        else
          i = 1
5         if (x .le. xa(i)) then
C find the subregion x lies within
            ns = i
          else
            i = i + 1
            goto 5
          endif
C assign value to y through linear interpolation
          if (x .eq. xa(ns)) then
	    y = ya(ns)
	  else
	    y = ya(ns-1)+(x-xa(ns-1))*(ya(ns)-ya(ns-1))/(xa(ns)-xa(ns-1))
	  endif
	endif
      RETURN
      END
c **************
        integer function myhandler(sig,code,context)
C
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:        MYHANDLER                                 *
C       *                                                                       *
C       *       PURPOSE:  Handle numerical difficulties.                        *
C       *                                                                       *
C       *       METHOD:   Use the IEEE exception trap handler mechanism.        *
C       *                                                                       *
C       *       CALLED BY:      MAIN PROGRAM                                    *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLS FUNCTIONS:                (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:   IEEE_HANDLER('set','common',myhandler)      *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       SIG     -  error signal                         *
C	*			CODE    -  error code                           *
C	*			CONTEXT -  error context                        *
C       *                                                                       *
C       *          OUTPUT:      EXIT from execution with message                *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *************************************************************************
C
      integer sig,code,context(5)
      open(8,file='R000.exit')
      rewind(8)
      write(8,*) '*** Numerical difficulties encountered;'
      write(8,*) '*** Please contact Jean Parks '
      close(8)
      call abort()
      myhandler = 1
      return
      end
c **************
C
        subroutine getz0(filename,ksgn,val)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        GETZ0                                   *
C       *                                                                       *
C       *       PURPOSE:  Get the array of constraint constant(s) together with *
C	*		  their id's (-1 if '>'; +1 if '<'), from R000.tp3      *
C       *                                                                       *
C       *       METHOD:   Read from R000.tp3 and, then assign valus & id.       *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL GETZ0(denfile,ksgn,val)                                 *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       FILENAME   -  R000.tp3                          *
C       *                                                                       *
C       *          OUTPUT:      KSGN	   -  array of the id's                 *
C       *                       VAL	   -  array of the constraint constants *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
       dimension ksgn(1),val(1)
       character*3 ch1
       character*1 ch2
       character*50 filename
C open R000.tp3
       open(8,file=filename,status='old')
       rewind(8)
       i=0
   20 continue
C read one line from R000.tp3
       read(8,*,end=10) ch1,ch2,data
       i=i+1
       id=-1
       if(ch2.eq.'<') id=1
C assign value and id:
       val(i)=data
       ksgn(i)=id
       go to 20
   10 continue
       close(8)
       return
       end
C *******************
        subroutine moment(zmin,dz,n,f,um,id)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        MOMENT                                  *
C       *                                                                       *
C       *       PURPOSE:  Calculates the mean of x(j)                           *
C       *                                                                       *
C       *       METHOD:   Integrate z*f from zmin to zmin+(n-1)dz with equal    *
C       *                 increment of dz. When id .ne. 1, it will also output  *
C       *                 standard deviation, third and fourth moments.         *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL MOMENT(xmin(j),ddx(j),nn1,gx(1,j),um,1)                 *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       ZMIN  - starting point                          *
C       *                       DZ    - increment                               *
C       *                       N     - number of integration points            *
C       *                       F     - the density array                       *
C       *                       ID    - flag if calculate the mean only         *
C       *                                                                       *
C       *          OUTPUT:      UM    - array of mean, standard deviation,      *
C       *                               third and fourth moments                *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
 
      dimension f(1),um(1)
      n1=n-1
      do 1 i=1,4
      um(i)=0.0
    1 continue
C use the mid-point of the subinterval:
      z=zmin+0.5*dz
      do 2 i=1,n1
C and its linear interpolation:
      fm=0.5*(f(i)+f(i+1))*dz
C for the numerical integration:
      um(1)=um(1)+z*fm
      z=z+dz
    2 continue
C exit if flag for mean only:
      if(id.eq.1) go to 10
C otherwise, continue calculate 2nd-4th moments:
      z=zmin+0.5*dz
      do 3 i=1,n1
      fm=0.5*(f(i)+f(i+1))*dz
      uz=um(1)
      zuz2=(z-uz)**2
      zuz3=zuz2*(z-uz)
      um(2)=um(2)+zuz2*fm
      um(3)=um(3)+zuz3*fm
      um(4)=um(4)+zuz3*(z-uz)*fm
      z=z+dz
    3 continue
C the standard deviation:
      um(2)=sqrt(um(2))
   10 continue
      return
      end
C *****************
        SUBROUTINE QSF(H,Y,Z,NDIM)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        QSF                                     *
C       *                                                                       *
C       *       PURPOSE:  Compute the vector of integral values z(i) of the     *
C       *                 function values y(j)'s, from x(1) to x(i), at equi-   *
C       *                 distant points x(i) with the increment h.             *
C       *                                                                       *
C       *       METHOD:   Apply the Simpson's rule and the Newton's 3/8 rule.   *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL QSF(ddx(j),gx(1,j),cfx,nn1)                             *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       H     - the common increment                    *
C       *                       Y     - array of the function values            *
C       *                       NDIM  - # of elements in Y                      *
C       *                                                                       *
C       *          OUTPUT:      Z     - array of the integrals                  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      DIMENSION Y(1),Z(1)
      HT=.3333333*H
      IF(NDIM-5)7,8,1
c     NDIM IS GREATER THAN 5. PREPARATIONS OF INTEGRATION LOOP
    1 SUM1=Y(2)+Y(2)
      SUM1=SUM1+SUM1
      SUM1=HT*(Y(1)+SUM1+Y(3))
      AUX1=Y(4)+Y(4)
      AUX1=AUX1+AUX1
      AUX1=SUM1+HT*(Y(3)+AUX1+Y(5))
      AUX2=HT*(Y(1)+3.875*(Y(2)+Y(5))+2.625*(Y(3)+Y(4))+Y(6))
      SUM2=Y(5)+Y(5)
      SUM2=SUM2+SUM2
      SUM2=AUX2-HT*(Y(4)+SUM2+Y(6))
      Z(1)=0.
      AUX=Y(3)+Y(3)
      AUX=AUX+AUX
      Z(2)=SUM2-HT*(Y(2)+AUX+Y(4))
      Z(3)=SUM1
      Z(4)=SUM2
      IF(NDIM-6)5,5,2
c     INTEGRATION LOOP
    2 DO 4 I=7,NDIM,2
      SUM1=AUX1
      SUM2=AUX2
      AUX1=Y(I-1)+Y(I-1)
      AUX1=AUX1+AUX1
      AUX1=SUM1+HT*(Y(I-2)+AUX1+Y(I))
      Z(I-2)=SUM1
      IF(I-NDIM)3,6,6
    3 AUX2=Y(I)+Y(I)
      AUX2=AUX2+AUX2
      AUX2=SUM2+HT*(Y(I-1)+AUX2+Y(I+1))
    4 Z(I-1)=SUM2
    5 Z(NDIM-1)=AUX1
      Z(NDIM)=AUX2
      RETURN
    6 Z(NDIM-1)=SUM2
      Z(NDIM)=AUX1
      RETURN
c     END OF INTEGRATION LOOP
    7 IF(NDIM-3)12,11,8
c     NDIM IS EQUAL TO 4 OR 5
    8 SUM2=1.125*HT*(Y(1)+Y(2)+Y(2)+Y(2)+Y(3)+Y(3)+Y(3)+Y(4))
      SUM1=Y(2)+Y(2)
      SUM1=SUM1+SUM1
      SUM1=HT*(Y(1)+SUM1+Y(3))
      Z(1)=0.
      AUX1=Y(3)+Y(3)
      AUX1=AUX1+AUX1
      Z(2)=SUM2-HT*(Y(2)+AUX1+Y(4))
      IF(NDIM-5)10,9,9
    9 AUX1=Y(4)+Y(4)
      AUX1=AUX1+AUX1
      Z(5)=SUM1+HT*(Y(3)+AUX1+Y(5))
   10 Z(3)=SUM1
      Z(4)=SUM2
      RETURN
c     NDIM IS EQUAL TO 3
   11 SUM1=HT*(1.25*Y(1)+Y(2)+Y(2)-.25*Y(3))
      SUM2=Y(2)+Y(2)
      SUM2=SUM2+SUM2
      Z(3)=HT*(Y(1)+SUM2+Y(3))
      Z(1)=0.
      Z(2)=SUM1
   12 RETURN
      END
