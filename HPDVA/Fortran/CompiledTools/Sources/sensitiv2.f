c  sensitiv2.f:
C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:    SENSIT--version for TAVA w/ high contributors  *
C       *                                                                       *
C       *       PURPOSE:  Same as for Sensit                                    *
C       *                                                                       *
C       *       METHOD:   Same as for Sensit                                    *
C       *                                                                       *
C       *       CALLS:    NDTR, ZZP, BISECT, ROOT, REGION, RANGEN, DZCALC,      *
C       *                 POLINT, ZPA, SMINXP1, SXPMAX1, SXLXR1, RINTG1B,       *
C       *                 RINTG1C, RINTG1, MOMENT, QSF, sendef                  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B6   B9   B10    *
C       *                               B11                                     *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C  Declare interface datafiles & variables:
	character*50 datatmp,datafile,dataout,empfile,denfile,rsltfile
        character*50 varfile,filename(50)
        character*4 nch(5)
        character*7 var(50),id1(50)
        dimension um(5),cfx(201),epss(3),xval(201),gval(201),kdata(3)
        dimension xxr(2)
	common /b1/ xm(50), sgx(50) 
	common /b2/ int(50),ep(50),iy(50)
	common /b3/ np,l,nn,nn1
        common /b5/fv(201,50)
	common /b6/ ddx(50),del(50),dx(50)
        common /b9/ gx(201,50)
	common /b10/ xl(50),xr(50)
        common /b11/id
        common /c1/nflag
	common /xlimc/ xmax(50), xmin(50), x(50)
        dimension cntrb(50),idn(50),sen(50),spdj(50)
c       variables to test format
        character tester*12
        integer   testit
C  RV's density function:
        external zzp
C  3,4,5 sigma cum probabilities:
        data epss/.00135,.000233,.0000317/
C  RV type:
        data nch/'Norm','Unif','Expo','Data','Func '/
C Initialize flag for numerical difficulty (when more than 2 roots found):
        nflag=0
C  Read in RV & z info:
        call getarg(1,datatmp)
        call getarg(2,varfile)
        open(8,file=datatmp,status='old')
        rewind(8)
        read(8,311) datafile
        read(8,311) dataout
        read(8,311) empfile
        read(8,311) denfile
        read(8,311) rsltfile
        read(8,*) in,nrv,njc,l
  311 format(a50)
        read(8,*) int(1)
        close(8)
        if ( nrv.gt.50 ) call exit()
        open(8,file=varfile,status='old')
        rewind(8)
        do 44 i=1,nrv
        read(8,*) var(i)
   44 continue
        close(8)
        open(8,file=empfile,status='old')
        rewind(8)
        read(8,*) (filename(j),j=1,nrv)
        close(8)
        open(7,file=datafile,status='old')
        rewind(7)
	open(9,file='tmp.out')
        open(11,file=dataout)
        rewind(11)
C  Write out RV info in new format:
      write(11,*) ' '
      write(11,*) '     RV              Mean(or Xmin)   Sigma(or Xmax)  
     1 Type'
      write(11,*) ' ----------------------------------------------------
     1-----'
      in=7
      read(7,*) kopt
      do 322 j=1,nrv
      read(7,*) iy(j),xm(j),sgx(j),id1(j)
      ityp=iy(j)
      if(j.le.9) then
        if (ityp .eq. 4) then
      write(11,127) j,var(j),xm(j),sgx(j),nch(ityp),filename(j)
        else
      write(11,27) j,var(j),xm(j),sgx(j),nch(ityp)
        endif
      else
        if (ityp .eq. 4) then
      write(11,131) j,var(j),xm(j),sgx(j),nch(ityp),filename(j)
        else
      write(11,31) j,var(j),xm(j),sgx(j),nch(ityp)
        endif
      endif
  322 continue
   27 format('  x0',i1,' = ',a8,2e18.7,a6)
  127 format('  x0',i1,' = ',a8,2e18.7,a6,'(',a10,')')
  131 format('  x',i2,' = ',a8,2e18.7,a6,'(',a10,')')
   31 format('  x',i2,' = ',a8,2e18.7,a6)
      write(11,*) ' '
      close(11)
        eps=epss(kopt)
        aa=kopt+5
        a=8.0
cc sabina        l=29
        l = 29
c        l=11
      close(7)
C  Assign #'s of various sizes of sub-intervals:
        nout=l-1
	ln = l - 1
        np=4
        nn=(l-1)*np
        nn1=nn+1
C  Internal adjustment for given RV:
	do 3 j = 1,nrv
C    For Normal Distribution:
	    if (iy(j) .eq. 1) then
		xa = .70711/sgx(j)
		ep(j) = .00147 * sgx(j)
C   (no)   internally, use 4 sigma normal distribution:
		asgx = a * sgx(j)
		xmin(j) = xm(j) - asgx / 2.0
		xmax(j) = xmin(j) + asgx
                ddx(j)=asgx/nn
                xn=xmin(j)
C Create the cum array:
      do 701 k=1,nn1
                ub=(xn-xm(j))/sgx(j)
                call ndtr(ub,cfx(k),db)
                xn=xn+ddx(j)
  701 continue
C    For Uniform Distribution:
	    elseif (iy(j) .eq. 2) then
            xmin(j)=xm(j)
            xmax(j)=sgx(j)
            xm(j)=0.5*(xmax(j)+xmin(j))
            sgx(j)=(xmax(j)-xmin(j))/3.4641
		asgx = xmax(j) - xmin(j)
		ep(j) = .000245 * asgx
C    For Exponential Distribution:
	    elseif (iy(j) .eq. 3) then
C      internally, use 6.61 sigma for exponential distribution:
                xmin(j) = xm(j) - sgx(j)
                xmax(j) = xm(j) + 5.61*sgx(j)
                asgx = xmax(j) - xmin(j)
C      here, sensitivity analysis is different than TAVA & FRate:
c               xm(j) = sgx(j)
		ep(j) = .000147 * asgx
                ddx(j)=asgx/nn
                xn=xmin(j)
C Create the cum  array:
      do 703 k=1,nn1
            ub=xn-xmin(j)
            cfx(k)=1.-exp(-ub/sgx(j))
            xn=xn+ddx(j)
  703 continue
C    For internal Data Type Distribution (Data,Func):
            elseif (iy(j) .le. 5) then
            open(8,file=filename(j),status='old')
            rewind(8)
            read(8,*) spread,xmin(j),xmax(j),nout1
C      read in density info:
        do 7 k=1,nout1
        read(8,*) xval(k),gval(k)
    7 continue
            close(8)
            asgx=xmax(j)-xmin(j)
            dx4=asgx/nn
        y=xmin(j)
        do 9 k=1,nn1
C    do linear interpolation:
        call polint(xval,gval,nout1,y,deny,deltay)
C    to get refined density:
        gx(k,j)=deny
        y=y+dx4
    9 continue
C    get the whole array of cum function cfx:
      call qsf(dx4,gx(1,j),cfx,nn1)
      aeps=1.-(eps+eps)
c     write(6,*) ' area = ',cfx(nn1)
C    adjust density to give total cum  to be 1:
      do 46 k=1,nn1
      gx(k,j)=1./cfx(nn1)*gx(k,j)
      cfx(k)=cfx(k)/cfx(nn1)
   46 continue
C  Call subroutine moment:
      call moment(xmin(j),dx4,nn1,gx(1,j),um,2)
C  to get the mean:
      xm(j)=um(1)
            sgx(j)=um(2)
c           sgx(j)=asgx/spread
            ep(j)=0.000147*asgx
	    else
                open(8,file='R000.exit')
                rewind(8)
                write(8,'(a )')' un-spec distr'
                close(8)
c		write(6,'(a)') ' un-spec distr'
		stop
	    endif
	    xl(j) = xmin(j)
	    xr(j) = xmax(j)
C  Assign various sizes of sub-intervals:
	    dx(j) = asgx / ln
            ddx(j)=asgx/nn
            del(j)=0.5*ddx(j)
       do 705 k=1,nn1
            fv(k,j)=cfx(k)
  705 continue
3	continue
        do 15 j=1,nrv
        x(j)=xm(j)
   15   continue
C  Calculate z value at the means':
        call xlim1(z2)
        z2s=z2
        eps4=1.-eps
        s2=0.
        do 2 j=1,nrv
C  Calculate cum  for case '<':
        id=1
C  Find initial rough zmin(z1) & zmax(z3):
        call rangen(j,z1,z3)
        if(z1.eq.0.0.and.z3.eq.0.0) go to 432
        if(z3.ne.0.0.and.abs(z1/z3-1.).gt.1.e-10) go to 431
        if(z1.ne.0.0.and.abs(z3/z1-1.).gt.1.e-10) go to 431
  432 continue
        spdj(j)=0.0
        go to 433
  431 continue
        zx=0.5*(z3-z1)
        z2=0.5*(z1+z3)
  224 continue
        fmm=zzp(z2,j)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         goto 555
       endif
        if(fmm.gt.0.01) go to 223
C  Find z2 so that its cum prob .gt. 0.01:
        z2=z2+0.1*zx
        go to 224
  223 continue
        z1=z1-zx
        z3=z3+zx
        z2=z2+0.01*zx
        fmin=zzp(z1,j)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         goto 555
       endif
        fmax=zzp(z3,j)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         goto 555
       endif
  222   continue
        if(fmin.gt.eps) then
C  Find z1 so that its cum prob .lt. eps:
        z1=z1-zx
        fmin=zzp(z1,j)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         goto 555
       endif
        go to 222
        endif
  333   continue
        if(fmax.lt.eps4) then
C  Find z3 so that its cum prob .ge. eps4:
        z3=z3+zx
        sfmax=fmax
        fmax=zzp(z3,j)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         goto 555
       endif
C    or the increase of cum prob is very small:
        if(abs(sfmax/fmax-1.).lt.0.0001) go to 444
        go to 333
        endif
  444   continue
c       write(6,*) nrv,z1,z2,z3,z2s
c       write(6,*) fmin,fmax
C  Call bisect to find zmin:
        call bisect(zzp,j,eps,z1,z2,zmin,pmin,z2s)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         goto 555
       endif
C  For case '>':
        id=-1
C  Call bisect to find zmax:
        call bisect(zzp,j,eps,z2,z3,zmax,pmax,z2s)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         goto 555
       endif
C  Assign back for case '<':
        id=1
        pmax=zzp(zmax,j)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         goto 555
       endif
	pl = pmin
	pmin = eps
	pmax = 1.-eps
 555   continue
C For numerical difficulty case:
       if (nflag .eq. 1) then
C Use Monte Carlo to calculate spread:
        open(10,file='simul.dat')
        rewind(10)
       ktry=20000
       call itime(kdata)
      ic=kdata(3)+60*(kdata(2)+60*kdata(1))
C Create random selections:
      do 154 k=1,ktry
C First create a random number:
      call mrand(xxr,1,ic)
C Find the corresponding x(j) from xxr(1) using cum :
        if(iy(j).eq.2) then
C then, for unif distrib, select an x value:
        x(j)=xmin(j)+xxr(1)*(xmax(j)-xmin(j))
        else
C for other type of distrib:
        call one(j,xmin,ddx,xxr(1),nn1,x)
        endif
C Calculate the corresponding z value:
        call xlim1(zsave)
C Write the simulated z values to a data file:
        write(10,*) zsave
  154 continue
        close(10)
C To transform simulated data into appropriate histogram:
       call rdhist()
C Calculate spread from the histogram:
       call histspd(zhistm,zsprd)
C Reset flag:
         nflag=0
C Setup zmax, zmin & zspread:
       spdj(j)=zsprd
c      zlmax(j)=zhistm+.5*spdj(j)
c      zlmin(j)=zhistm-.5*spdj(j)
       goto 433
       endif
C  Assign back to mean:
        x(j)=xm(j)
C  Individual spread:
        spdj(j)=zmax-zmin
c     write(6,*) ' j,spdj = ',j,spdj(j)
  433 continue
C  Sum of squares of spreads:
        s2=s2+spdj(j)**2
    2   continue
C  Write out results:
c      write(6,*) ' '
c      write(6,161)
c      write(6,29)
  161 format(    '   RV    %Contrb*   Sensitivity**    Mean        Delta
     1-         Xmin   Distrib')
c      write(6,171)
  171 format(    ' ------------------------------------------------------
     1------------------------')
c     write(9,151)
   29 format(49x,'Delta+',9x,'Xmax',6x,'Type')
      write(9,161)
      write(9,29)
      write(9,171)
        do 65 j=1,nrv
        x(j)=xm(j)
   65   continue
	do 60 j = 1,nrv
c         h=0.1*sgx(j)
          h=0.5*sgx(j)
          idn(j)=0
        if (iy(j).eq.1) then 
          x(j)=xm(j)-0.5*aa*sgx(j) 
        else 
          x(j) = xmin(j)
        endif
C  Partial derivative at xmin(j):
        call xlim1(zl)
        x(j) = x(j) + h
        call xlim1(zr)
        dzl = (zr-zl)/h
        if (iy(j).eq.1) then
          x(j)=xm(j)+0.5*aa*sgx(j)
        else
         x(j) = xmax(j)
        endif
          h=0.5*sgx(j)
C  Partial derivative at xmax(j):
        call xlim1(zr)
        x(j) = x(j) - h
        call xlim1(zl)
        dzh = (zr-zl)/h
c      write(6,*) 'j , dzh =', j, dzh
	  x(j) = xm(j)
          h=0.5*sgx(j)
C  Partial derivative at mean:
	  dzn = dzcalc(h,j)
C  The sensitivity:
	  sen(j) = dzn
          adzn=abs(dzn)
C  Dummy:
          if(adzn.lt.0.75*abs(dzl).or.adzn.lt.0.75*abs(dzh)) idn(j)=1
C  The contribution percentage:
	  cntrb(j) = 100.*spdj(j)**2/s2
          itp=iy(j)
C  Calculate delta- and delta+ :
          if (iy(j).eq.2.or.iy(j).eq.3) then
          delta=0.5*(xmax(j)-xmin(j))
          deltb=delta
          if (iy(j).eq.3) then
          delta=sgx(j)
          deltb=5.61*delta
          endif
  191 format(1x,a7,f7.1,3x,f12.3,f12.4,f14.6,f15.6,3x,a4)
 1191 format(1x,a7,f7.1,3x,f12.3,e12.3,e14.3,e15.3,3x,a4)
  192 format(42x,f14.6,f15.6)
 1192 format(42x,e14.3,e15.3)
          elseif (iy(j).eq.1) then
          xmin(j)=xm(j)-0.5*aa*sgx(j)
          xmax(j)=xm(j)+0.5*aa*sgx(j)
          delta=0.5*(xmax(j)-xmin(j))
          deltb=delta
          else
          delta=xm(j)-xmin(j)
          deltb=xmax(j)-xm(j)
          endif
C  Redo sensitivity
      sen(j) = sendef( sen(j), delta, deltb )
c  test format of mean
      write(tester, 1910) xm(j)
      testit = 0
      if (tester(1:1) .eq. '*') then
          testit = 1   
      endif
 1910 format (f12.4)
      if (testit .eq. 0) then
c      write(6,191) var(j),cntrb(j),sen(j),xm(j),delta,xmin(j),nch(itp)
c      write(6,192) deltb,xmax(j)
      write(9,191) var(j),cntrb(j),sen(j),xm(j),delta,xmin(j),nch(itp)
      write(9,192) deltb,xmax(j)
      else
c      write(6,1191) var(j),cntrb(j),sen(j),xm(j),delta,xmin(j),nch(itp)
c      write(6,1192) deltb,xmax(j)
      write(9,1191) var(j),cntrb(j),sen(j),xm(j),delta,xmin(j),nch(itp)
      write(9,1192) deltb,xmax(j)
      endif
60	continue
c        write(6,171)
        write(9,171)
c        write(6,*) ' '
        write(9,*) ' '
   22 format(    ' * "%Contrb" as calculated here is a more accurate ref
     1lection of the contribution')
   23 format(    '   from each input random variable to the variance of 
     1z than by the usual')
   24 format(    '   linearization method ( when z is linear, they MAY B
     1E the same).')
      write(9,*) ' '
   25 format(' ** Sensitivity IS the sensitivity coef. at mean(Xn) x (Sp
     1read of Xn)/6.')
      write(9,22)
      write(9,23)
      write(9,24)
      write(9,*) ' '
      write(9,25)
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
c ****************
	real function zzp(v,n)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZZP                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty Pr{z<v} w.r.t. the*
C       *                 random variable x(n) only, other variables are fixed, *
C       *                 while id=1, i.e., treating the case '<'. For the case *
C       *                 '>' (id=-1), it calculates Pr{z>v}                    *
C       *                                                                       *
C       *       METHOD:   Integrate the density function of x(n) over related   *
C       *                 interval(s).                                          *
C       *                                                                       *
C       *       CALLED BY:              Main Program                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM1   REGION   NDTR                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        ZPA                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:       ZZP (z2,j)                              *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       V   - the designated point                      *
C       *                       N   - the random variable                       *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B10              *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b1/xm(50),sgx(50)
	common /b2/i(50),ep(50),ix(50)
        common /b3/ np,l,nn,nn1
	common /b10/xl(50),xr(50)
        common /c1/nflag
c       common/yarg/vs,phi(201),xt(201)
        dimension phi(201),xt(201)
        dx=(xmax(n)-xmin(n))/(l-1)
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        do 10 ii=1,l
        xts=xmin(n)+(ii-1)*dx
C    varying only x(n) along the endpoints
        x(n)=xts
        xt(ii)=xts
C    call the user fuction to calculate phi(ii)
        call xlim1(phi(ii))
c       write(6,*) xts,phi(ii)
   10   continue
C assign mean back to x(n)
        x(n)=xm(n)
C determine the number of the allowable interval(s) and the endpoints
c       write(6,*) xt(1),phi(1),xt(l),phi(l),x(1),x(2)
        call region(l,xt,phi,v,i(1),xl(1),xr(1))
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
c       write(6,*) i(1),xl(1),xr(1),v
	if (xr(1) .ge. xmax(n)) xr(1) = xmax(n)
	if (xl(1) .le. xmin(n)) xl(1) = xmin(n)
C the number of interval(s) is 1:
	if (i(1) .eq. 1) then
	 if(xr(1).le.xmin(n).or.xl(1).ge.xmax(n).or.xl(1).eq.xr(1))then
		zzp = 0.0
	  elseif ((xl(1).le.xmin(n)).and.(xr(1).ge.xmax(n))) then
		zzp = 1.0
	  else
C         normal distribution:
	      if (ix(n) .eq. 1) then
	        ub = (xr(1) - xm(n)) / sgx(n)
	        ua = (xl(1) - xm(n)) / sgx(n)
C            calculate the normal distribution probability:
	        call ndtr(ub,pb,db)
	        call ndtr(ua,pa,da)
	        zzp = pb - pa
C         uniform distribution:
	      elseif (ix(n) .eq. 2) then
	        zzp = (xr(1)-xl(1))/(xmax(n)-xmin(n))
C         exponential distribution:
	      elseif (ix(n) .eq. 3) then
c               zzp = exp(-xl(1)/xm(n)) - exp(-xr(1)/xm(n))
                xl(1)=xl(1)-xmin(n)
                xr(1)=xr(1)-xmin(n)
c               zzp = exp(-xl(1)/xm(n)) - exp(-xr(1)/xm(n))
                zzp =(exp(-xl(1)/sgx(n)) - exp(-xr(1)/sgx(n)))/
     1                .998653
C         empirical distribution:
              elseif (ix(n).eq.4 .or. ix(n).eq.5) then
              zzp=zpa(i(1),n)
	      else
                open(8,file='R000.exit')
                rewind(8)
                write(8,'(a )')' unknown distr for X1 '
                close(8)
c	        write(6,'(a )')' unknown distr for X1 '
	        stop
	      endif
	  endif
C the number of interval(s) is 2:
	else
	    if ((xr(1) .le. xmin(n)) .or. (xl(1) .ge. xmax(n))) then
		zzp = 1.0
	    elseif ((xl(1).le.xmin(n)).and.(xr(1).ge.xmax(n))) then
		zzp = 0.0
	    else
C         normal distribution:
	      if (ix(n) .eq. 1) then
		    if (xr(1) .ge. xmax(n)) then
			pb = 0.0
		    else
			ub = (xr(1) - xm(n)) / sgx(n)
C            calculate the normal distribution probability:
			call ndtr(ub,pb,db)
		    endif
		    if (xl(1) .le. xmin(n)) then
			pa = 0.0
		    else
			ua = (xl(1) - xm(n)) / sgx(n)
C            calculate the normal distribution probability:
			call ndtr(ua,pa,da)
		    endif
		    zzp = 1.0 - pb + pa
C         uniform distribution:
	      elseif (ix(n) .eq. 2) then
	        zzp = 1.-(xr(1)-xl(1))/(xmax(n)-xmin(n))
C         exponential distribution:
	      elseif (ix(n) .eq. 3) then
c               zzp = 1.-exp(-xl(1)/xm(n)) + exp(-xr(1)/xm(n))
                xl(1)=xl(1)-xmin(n)
                xr(1)=xr(1)-xmin(n)
c               zzp = 1.-exp(-xl(1)/xm(n)) + exp(-xr(1)/xm(n))
                zzp = 1.-(exp(-xl(1)/sgx(n)) + exp(-xr(1)/sgx(n)))/
     1                .998653
C         empirical distribution:
              elseif (ix(n).eq.4 .or. ix(n).eq.5) then
              zzp=zpa(i(1),n)
	      else
                open(8,file='R000.exit')
                rewind(8)
                write(8,'(a )')' unknown distr for X1 '
                close(8)
c	        write(6,'(a )')' unknown distr for X1 '
	        stop
	      endif
	    endif
	endif
	return
	end
C *************************
      subroutine bisect(denfn,n,eps4,zmin,zm,zl,fl,zmm)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        BISECT                                  *
C       *                                                                       *
C       *       PURPOSE:  Find appropriate minimum or maximum for z with respect*
C       *                 to the random variable x(n) and a reference point zmm,*
C       *                 starting from a roughly chosen range between zmin and *
C       *                 zm.                                                   *
C       *                 It also provides the cumulative probability by using  *
C       *                 the given function denfn.                             *
C       *                                                                       *
C       *       METHOD:   Through iteration and comparison                      *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL BISECT (ZZP,J,EPS,Z1,Z2,ZMIN,PMIN,Z2S)                  *
C       *          CALL BISECT (ZZP,J,EPS,Z2,Z3,ZMAX,PMAX,Z2S)                  *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       DENFN  - the density function                   *
C       *                       N      - the random variable                    *
C       *                       EPS4   - the target cumulative probability      *
C       *                       ZMIN   - the starting left-endpoint             *
C       *                       ZM     - the starting right-endpoint            *
C       *                       ZMM    - the reference point to be compared     *
C       *                                                                       *
C       *          OUTPUT:      ZL     - the point determined                   *
C       *                       FL     - the cumulative probability             *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  B11                                     *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      common/b11/id
      common /c1/nflag
      eps=0.000001
      z1=zmin
      z2=zm
      iter=0
    2 continue
      ic=0
    1 continue
      ic=ic+1
C choose the new candidate in between
      zl=0.5*(z1+z2)
C calculate its cumulative probability
      fl=denfn(zl,n)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
C subtract the target probability
      del=fl-eps4
      if(ic.eq.1) del1=del
      if(ic.eq.2) then
C test it with the previous difference
c     write(6,*) ' del =',del
c     write(6,*) ' z1,z2,fl,del=',z1,z2,fl,del
      test=del/del1
      if(test.gt.0.) then
C    for the case '>':
        if(id.lt.0) then
C      adjust the interval accordingly:
        if(del.lt.0.) then
c  modification due to the case when z1 negative:
c          z1=0.5*z1
           z1=z1-0.5*abs(z2-z1)
c       write(6,*) ' z1=0.5*z1, new start'
        else
        z1=zl
C      loop back for bisection
c       write(6,*) ' z1=zl, new start'
        go to 1
        endif
C      start it over again
        go to 2
C    for the case '<':
        else
        endif
       endif
      endif
c     write(6,*) ' z1,z2,fl,del=',z1,z2,fl,del
      iter=iter+1
C quit if iterate for more than 50 times
      if(iter.gt.50) go to 10
C exit if very close to the target
      if(abs(del)/eps4.lt.0.005) go to 10
C or very close to endpoint relative to the reference point
      if(abs(abs((zl-zmm)/(z2-zmm))-1.).lt.0.00001) go to 10
C bisect the interval for iteration:
      if(id*del.gt.0.) then
      z2=zl
      go to 1
      else
      z1=zl
      go to 1
      endif
   10 continue
      return
      end
C *********************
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
C       *       CALLED BY:      REGION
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
c     root finder of phi=a+b*x
c     given two points (x1,phi1), (x2,phi2) and phi0
c     solve for xt
      dx=x2-x1
      b=(phi2-phi1)/dx
      a=phi2-b*x2
      xt=(phi0-a)/b
      return
      end
C ***********************
      subroutine region(kk,x,phi,phi0,i,xll,xrr)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        REGION                                  *
C       *                                                                       *
C       *       PURPOSE:  Find at most two intervals within [xmin,xmax] for     *
C       *                 distribution integration:                             *
C       *                   if i=1, one interval is determined: [xll,xrr]       *
C       *                   if i=2, two intervals are found:                    *
C       *                       [xmin,xll] and [xrr,xmax]                       *
C       *                 It will cause exit from the program while other types *
C       *                 are found.                                            *
C       *                                                                       *
C       *       METHOD:   Use the data points (x,phi)'s to determine the region *
C       *                 below phi0.                                           *
C       *                                                                       *
C       *       CALLED BY:              ZZP                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      ROOT                                    *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL REGION (L,XT,PHI,V,I(1),XL(1),XR(1))                    *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       KK     - # of data points                       *
C       *                       X,PHI  - data points (in pairs)                 *
C       *                       PHI0   - constraint constant                    *
C       *                                                                       *
C       *          OUTPUT:      I      - # of intervals determined              *
C       *                       XLL    - first endpoint determined              *
C       *                       XRR    - second endpoint determined             *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  B11                                     *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
        common /c1/nflag
c    kk = # of data points
c    x,phi = data points ( total # of pair = kk )
c    phi0 = constraint constant
c    i = # of region found with phi value <= phi0
c    xl,xr = starting x and ending x of region with phi <= phi0
c            ( total # of pair = i )
c    i = 0, no region been found with phi value = phi0
      common/b11/id
      dimension x(1),phi(1),xl(50),xr(50)
C # of allowable intervals found
      i=0
C # of roots(interval endpoinds) found
      nroot=0
c      iq=2, phi value > phi0
      iq=2
      phi0s=id*phi0
      phi1=id*phi(1)
      if(phi1.le.phi0s) then
c     iq=1, phi value <= phi0
      iq=1
      i=1
      xl(1)=x(1)
      endif
      x1=x(1)
      do 100 k=1,kk-1
      phi2=id*phi(k+1)
c     phi1=id*phi(k)
      x2=x(k+1)
c     x1=x(k)
      go to (110,120),iq
  110 continue
      if(phi2.le.phi0s) go to 130
C find xt whose linearly interpolated phi value is phi0s
      call root(x2,x1,phi2,phi1,phi0s,xt)
      xr(i)=xt
      nroot=nroot+1
      i=i+1
      iq=2
      go to 130
  120 continue
      if(phi2.gt.phi0s) go to 130
C find xt whose linearly interpolated phi value is phi0s
      call root(x2,x1,phi2,phi1,phi0s,xt)
      if(i.eq.0) i=1
      iq=1
      xl(i)=xt
      nroot=nroot+1
  130 continue
      x1=x2
      phi1=phi2
  100 continue
c     if(nroot.gt.2) go to 400
      if(nroot.gt.2) then
         i=nroot
         goto 200
      endif
      if(iq.eq.1) xr(i)=x(kk)
      if(iq.eq.2) i=i-1
      if(i.ne.-1) go to 200
      i=1
      sgn=sign(1.,x(1))
      xr(1)=(1.-.05*sgn)*x(1)
      xl(1)=(1.-.1*sgn)*x(1)
  200 continue
c     write(6,*) ' # of roots =',i
      if(i.eq.1) then
         xll=xl(1)
         xrr=xr(1)
      elseif(i.eq.2) then
         xll=xr(1)
         xrr=xl(2)
      else
  400 continue
         nflag=1
c        write(6,*) ' more than 2 roots found, exit'
c  3 or more roots were found during one particular integration region finding.
c  Computation is stopped at this point for main program. (TAVA will proceed to
c  do sensitivity analysis, which may also encounter similar situation). Any
c  results obtained and shown on screen are ok.
      open(8,file='R000.exit')
      rewind(8)
      write(8,*) '*** Rare difficulty encountered (see manual,PART B).'
      write(8,*) '    Any results shown on screen are ok. '
      close(8)
c     write(6,*) ' '
c     write(6,*) '*** Rare difficulty encountered (see manual,PART B).'
c     write(6,*) '    Any results shown on screen are ok. '
c     write(6,*) ' '
c     write(6,*) ' '
c     write(6,*) '*** Please ignore the following system message: '
c     write(6,*) ' '
c     write(6,*) ' # of roots =',i
c        write(6,*) i,(xl(k),xr(k),k=1,i)
        call exit()
      endif
      return
      end
C ***************
      subroutine rangen(j,zmin,zmax)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        RANGEN                                  *
C       *                                                                       *
C       *       PURPOSE:  Find zmin and zmax with respect to the random variable*
C       *                 x(j) varying among xmin(j)+kdx(j), k=0,1,...,6, where *
C       *                 dx(j)=(xmaz(j)-xmin(j))/6.                            *
C       *                                                                       *
C       *       METHOD:   Straightforward comparison through calling xlim1 on   *
C       *                 the 7 endpoinds.                                      *
C       *                                                                       *
C       *       CALLED BY:              Main Program                            *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL RANGEN (j,z1,z3)                                        *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       J     - the related random variable             *
C       *                                                                       *
C       *          OUTPUT:      ZMIN  - the minimum of z                        *
C       *                       ZMAX  - the maximum of z                        *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2                         *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
        common /xlimc/xxmax(50),xxmin(50),x(50)
        common /b1/xm(50),sgx(50)
        common /b2/int(50),ep(50),id(50)
          xmin=xxmin(j)
          xmax=xxmax(j)
	    dx = (xmax-xmin)/6.
	    zmin = 1.e08
	    zmax = -1.e08
C start at xmin(j)
	    x(j) = xmin
	    do 48 k = 1,7
              call xlim1(zx)
c sabina	      write(8,'(6e13.5)') (x(l),l=1,nrv),zx
	      if (zx .lt. zmin) zmin=zx
	      if (zx .gt. zmax) zmax=zx
C increment with dx
	      x(j) = x(j) + dx
48	    continue
C assign mean back to x(j)
	    x(j) = xm(j)
	return
	end
C *************************
c  function subroutine to compute partial at x
C *************************
	real function dzcalc(h,j)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     DZCALC                                       *
C       *                                                                       *
C       *       PURPOSE:  Calculate the partial derivative of z with respect to *
C       *                 the random variable x(j) at the mean vector Xmean, as *
C       *                 the sensitivity coefficient.                          *
C       *                                                                       *
C       *       METHOD:   For a chosen distance h from xm(j), calculate z at    *
C       *                 xm(j)+h and xm(j)-h. Then dz is defined to be the     *
C       *                 difference divided by 2h, h is normally set as 0.1 of *
C       *                 sigma(j).                                             *
C       *                                                                       *
C       *       CALLED BY:              Main Program                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      XLIM1                                   *
C       *                                                                       *
C       *       CALLS FUNCTIONS:                                                *
C       *                                                                       *
C       *       CALLING SEQUENCE:       DZCALC(h,j)                             *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       H    - the increment                            *
C       *                       J    - the related random variable              *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC                                   *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
        common/xlimc/xmax(50),xmin(50),x(50)
	y = x(j)
c       write(6,*) ' h =',h
10	x(j) = y + h
C find z-value at the mean xm(j)+h with other variables fixed at their mean
        call xlim1(zr)
c       write(6,*) ' x,zr =',x(j),zr
	x(j) = y - h
C find z-value at the mean xm(j)-h with other variables fixed at their mean
        call xlim1(zl)
c       write(6,*) ' x,zl =',x(j),zl
C numerical differentiation
	dz = (zr-zl)/h/2.
	x(j) = y
	  dzcalc = dz
	return
	end
C       *********
c  subroutine polint to do  n-1 polinomial interpolation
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
C       *          DUMMY:       DY
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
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
5	  if (x .le. xa(i)) then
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
C ************************
c  subroutine for njc = 1, distr. code = 4
	real function zpa(i,n)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     ZPA                                          *
C       *                                                                       *
C       *       PURPOSE:  Calculate the cumulative probabilty of the random     *
C       *                 variable x(n) over allowable interval(s) (one or two),*
C       *                 while the random variable is empirical.               *
C       *                                                                       *
C       *       METHOD:   Use the induced density function values to integrate  *
C       *                 numerically over the interval(s) by linear inter-     *
C       *                 polation.                                             *
C       *                                                                       *
C       *       CALLED BY:              ZZP                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        SMINXP1   SXPMAX1   SXLXR1              *
C       *                                                                       *
C       *       CALLING SEQUENCE:       ZPA (I,N)                               *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       I   - the # of integration/failure intervals.   *
C       *                       N   - the random variable                       *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B2   B10                        *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b2/ii(50),ep(50),ix(50)
	common /b10/xxl(50),xxr(50)
C assign endpoinds of the interval(s)
        xl=xxl(1)
        xr=xxr(1)
C one interval case:
	if (i .eq. 1) then
	    if ((xr .le. xmin(n)) .or. (xl .ge. xmax(n))) then
		zpa = 0.0
	    else
		if (xl .le. xmin(n)) then
C    integrate from xmin to xr
		    zpa = sminxp1(xr,n)
		elseif (xr .ge. xmax(n)) then
C    integrate from xl to xmax
		    zpa = sxpmax1(xl,n)
		else
C    integrate from xl to xr
		    zpa = sxlxr1(n)
		endif
	    endif
C two intervals case:
	else
	    if (xl .le. xmin(n)) then
C z1 = integral over left interval
		z1 = 0.0
	    else
C    adjust xl to make integration over well-defined region
		if (xl .ge. xmax(n)) xl = xmax(n) - ep(n)
C    integrate from xmin to xl
		z1 = sminxp1(xl,n)
	    endif
	    if (xr .ge. xmax(n)) then
C z2 = integral over right interval
		z2 = 0.0
	    else
C    adjust xr to make integration over well-defined region
		if (xr .le. xmin(n)) xr = xmin(n) + ep(n)
C    integrate from xr to xmax
		z2 = sxpmax1(xr,n)
	    endif
C    sum up for total integration
	    zpa = z1 + z2
	endif
	return
	end
C ***************
	real function sminxp1(xp,n)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SMINXP1                                      *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability of the random variable*
C       *                 x(n) from xmin(n) to the given point xp.              *
C       *                                                                       *
C       *       METHOD:   Properly determine the interval for numerical inte-   *
C       *                 gration of the density function, and, then call RINTG1*
C       *                 for integration.                                      *
C       *                                                                       *
C       *       CALLED BY:              ZPA                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG1                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SMINXP1(xr,n)                           *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       XP  - the designated point                      *
C       *                       N   - the random variable index                 *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B6   B9               *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b2/i(50),ep(50),ix(50)
	common /b3/np,l,nn,nn1
	common /b6/ddx(50),del(50),dx(50)
	common /b9/gx(201,50)
C adjust xp to make integration over well-defined region
	if (xp .ge. xmax(n)) xp = xmax(n) - ep(n)
	dt = xp - xmin(n)
	nnp = dt / ddx(n) + 1
C numerical integration
	sminxp1 =  rintg1(n,nnp,dt,gx(1,n))
	return
	end
c  ***********
	real function sxpmax1(xp,n)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SXPMAX1                                      *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability of the random variable*
C       *                 x(n) from the given point xp to xmax(n).              *
C       *                                                                       *
C       *       METHOD:   Properly determine the interval for numerical inte-   *
C       *                 gration of the density function, and, then call       *
C       *                 RINTG1B for integration.                              *
C       *                                                                       *
C       *       CALLED BY:              ZPA                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG1B                                 *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SXPMAX1(xl,n)                           *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       XP  - the designated point                      *
C       *                       N   - the random variable                       *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B6   B9               *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b2/i(50),ep(50),ix(50)
	common /b3/np,l,nn,nn1
	common /b6/ddx(50),del(50),dx(50)
	common /b9/gx(201,50)
C adjust xp to make integration over well-defined region
	if (xp .le. xmin(n)) xp = xmin(n) + ep(n)
	dt = xmax(n) - xp
	dtp = xp - xmin(n)
	nnp = dtp / ddx(n) + 1
C numerical integration
	sxpmax1 =  rintg1b(n,nnp,dt,gx(1,n))
	return
	end
c  ***********
	real function sxlxr1(n)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     SXLXR1                                       *
C       *                                                                       *
C       *       PURPOSE:  Calculate the total probability of the random variable*
C       *                 x(n) from xl to xr.                                   *
C       *                                                                       *
C       *       METHOD:   Properly determine the interval for numerical inte-   *
C       *                 gration of the density function, and, then call       *
C       *                 RINTG1C for integration.                              *
C       *                                                                       *
C       *       CALLED BY:              ZPA                                     *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        RINTG1C                                 *
C       *                                                                       *
C       *       CALLING SEQUENCE:       SXLXR1(n)                               *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       N       -  the random variable index            *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B6   B8   B9   B10              *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b6/ddx(50),del(50),dx(50)
        common /b8/ nnpl,nnplp,nnpr,nnprp,exl,exr
	common /b9/gx(201,50)
	common /b10/xl(50),xr(50)
C the size of the region left to xr
	dtr = xr(1) - xmin(n)
C the size of the region left to xl
	dtl = xl(1) - xmin(n)
	nnpr = dtr / ddx(n) + 1
	nnprp = nnpr + 1
	nnpl = dtl / ddx(n) + 1
	nnplp = nnpl + 1
C extra length on the left end, within the region
	exl = nnpl * ddx(n) + xmin(n) - xl(1)
C extra length on the right end, within the region
	exr = xr(1) - (nnpr-1) * ddx(n) - xmin(n)
C the region lies within a same subinterval:
	if (nnpr .eq. nnpl) then
	    sl = ((gx(nnplp,n)-(gx(nnplp,n)-gx(nnpl,n))
     1  * exl/ddx(n))+gx(nnplp,n))*exl/2.0
	    sr = ((gx(nnpr,n)+(gx(nnprp,n)-gx(nnpr,n))
     1  * exr/ddx(n))+gx(nnpr,n))*exr/2.0
	    s1 = (gx(nnprp,n)+gx(nnpl,n))*ddx(n)/2.0
	    sxlxr1 = sl + sr - s1
	else
C otherwise, numerical integration
	    sxlxr1 = rintg1c(n,gx(1,n))
	endif
	return
	end
C *****************
	real function rintg1b(m,n,dt,gh)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     RINTG1B                                      *
C       *                                                                       *
C       *       PURPOSE:  Integrate the function gh from xp to xmax(m)          *
C       *                 with width dt=(xmax(m)-xp).                           *
C       *                                                                       *
C       *       METHOD:   Numerical integration by linear interpolation.        *
C       *                                                                       *
C       *       CALLED BY:              SXPMAX1                                 *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        (NONE)                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       RINTG1B(n,nnp,dt,gx)                    *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   - the random variable index                 *
C       *                       N   - the least number of small subintervals    *
C       *                             from xmin(m), which would reach xp.       *
C       *                       DT  - the distance from xp to xmax(m)           *
C       *                       GH  - the integrand                             *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  B3   B6                                 *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /b3/np,ll,nn,nn1
	common /b6/ddx(50),del(50),dx(50)
	dimension gh(1)
	integer*2 rql
	rql=nn-n
C extra length on the left-end
	ex=dt-rql*ddx(m)
	    n1=n+1
C linear interpolation at the left endpoint of the region
	    xg=gh(n1)-(gh(n1)-gh(n))*ex/ddx(m)
	if (rql.eq.0) then
C if the region lies within the last subinterval:
c           rintg1b=gh(nn)*ex*ex/(2.*ddx(m))
	    rintg1b=ex*(gh(n1)+xg)/2.
	else
C otherwise:
	    s=0.0
	    do 2 l=n1,nn
		s=s+ddx(m)*(gh(l+1)+gh(l))/2.
2	    continue
	    rintg1b=s+ex*(gh(n1)+xg)/2.
	endif
	return
	end
C *****************
	real function rintg1c(m,gh)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     RINTG1C                                      *
C       *                                                                       *
C       *       PURPOSE:  Integrate the function gh from xl to xr.              *
C       *                                                                       *
C       *       METHOD:   Numerical integration by linear interpolation.        * 
C       *                                                                       *
C       *       CALLED BY:              SXLXR1                                  * 
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLS FUNCTIONS:        (NONE)                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:       RINTG1C(n,gx)                           *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   - the random variable index                 *
C       *                       GH  - the integrand                             *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  B6   B8                                 *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /b6/ddx(50),del(50),dx(50)
        common /b8/ nnpl,nnplp,nnpr,nnprp,exl,exr
        dimension gh(1)
	if (nnpl.eq.1) then
C sl = the area of the extra left-end region
c if the left-end lies within the first subinterval:
c           sl=((gh(2)*(ddx(m)-exl)/ddx(m))+gh(2))*exl/2.
      sl=(2.*gh(2)-(gh(2)-gh(1))*exl/ddx(m))*exl/2.
	else
	    nnprn=nnpr-1
	    sl=((gh(nnplp)-(gh(nnplp)-gh(nnpl))*exl/
     1	ddx(m))+gh(nnplp))*exl/2.
	endif
C linear interpolation of the right end-point fo the region
	xgr=gh(nnpr)+(gh(nnprp)-gh(nnpr))*exr/ddx(m)
	s=0.0
C area of the middle regular region
	do 2 j=nnplp,nnprn
	    s=s+ddx(m)*(gh(j+1)+gh(j))/2.
2	continue
C the total numerical integration
	rintg1c=sl+s+exr*(gh(nnpr)+xgr)/2.
	return
	end
C *******************
	real function rintg1(m,n,dt,gh)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     RINTG1                                       *
C       *                                                                       *
C       *       PURPOSE:  Integrate the function gh from xmin(m) to xp          *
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
C       *       CALLING SEQUENCE:       RINTG1(n,nnp,dt,gx)                     *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       M   - the random variable index                 *
C       *                       N   - [dt/ddx(m)]+1                             *
C       *                       DT  - the distance from xmin(m) to xp           *
C       *                       GH  - the integrand                             *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  B6                                      *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	common /b6/ddx(50),del(50),dx(50)
	dimension gh(1)
	nq=n-1
	ex=dt-nq*ddx(m)
	if (n.eq.1) then
C if the region lies within the first subinterval:
c           rintg1=gh(2)*ex*ex/(2.*ddx(m))
      rintg1=(2.*gh(1)+(gh(2)-gh(1))*ex/ddx(m))*ex/2.
	else
C linear interpolation for the right end-point of the region
	    xg=gh(n)+(gh(n+1)-gh(n))*ex/ddx(m)
	    s=0.0
	    do 2 l = 1, nq
C the area of the left regular region
		s=s+ddx(m)*(gh(l+1)+gh(l))/2.
2	    continue
C the total numerical integration
	    rintg1=s+ex*(gh(n)+xg)/2.
	endif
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
C       *       CALLS SUBROUTINES:      QSF                                     *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL MOMENT(xmin(j),dx4,nn1,gx,um,1)                         *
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
      dimension zz(201),tmp2(201),tmp3(201),tmp4(201),f(1),um(1)
      n1=n-1
c     write(6,*) ' density function'
c     write(6,*) (f(i),i=1,n)
      z=zmin
      do 1 i=1,n
C create the integrand
      tmp2(i)=z*f(i)
c      write(6,*) ' z = ',z,'  z*f(z) = ',tmp2(i)
      z=z+dz
    1 continue
C numerical integration
      call qsf(dz,tmp2,zz,n)
C the mean:
c     write(6,*) (zz(i),i=1,n)
      um(1)=zz(n)
C exit if flag for mean only
      if(id.eq.1) go to 3
c     write(6,*) ' z  f(z)*(z-mu)**2  f(z)*(z-mu)**3  f(z)*(z-mu)**4'
      z=zmin
      do 2 i=1,n
C build up integrands for higher mements
      zu=z-um(1)
      c2=zu*zu*f(i)
      c3=zu*c2
      c4=zu*c3
      tmp2(i)=c2
      tmp3(i)=c3
      tmp4(i)=c4
c     write(6,*) z,tmp2(i),tmp3(i),tmp4(i)
      z=z+dz
    2 continue
C numerical integration
      call qsf(dz,tmp2,zz,n)
C standard deviation:
c     write(6,*) ' integration of f(z)*(z-mu)**2'
c     write(6,*) (zz(i),i=1,n)
      um(2)=sqrt(zz(n))
C numerical integration
      call qsf(dz,tmp3,zz,n)
C the third moment:
c     write(6,*) ' integration of f(z)*(z-mu)**3'
c     write(6,*) (zz(i),i=1,n)
      um(3)=zz(n)
C numerical integration
      call qsf(dz,tmp4,zz,n)
C the fourth moment:
c     write(6,*) ' integration of f(z)*(z-mu)**4'
c     write(6,*) (zz(i),i=1,n)
      um(4)=zz(n)
c     do 1 i=1,4
c     um(i)=0.0
c   1 continue
c     z=zmin+0.5*dz
c     do 2 i=1,n1
c     fm=0.5*(f(i)+f(i+1))*dz
c     um(1)=um(1)+z*fm
c     z=z+dz
c   2 continue
c     z=zmin+0.5*dz
c     do 3 i=1,n1
c     fm=0.5*(f(i)+f(i+1))*dz
c     uz=um(1)
c     zuz2=(z-uz)**2
c     zuz3=zuz2*(z-uz)
c     um(2)=um(2)+zuz2*fm
c     um(3)=um(3)+zuz3*fm
c     um(4)=um(4)+zuz3*(z-uz)*fm
c     z=z+dz
    3 continue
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
C       *       CALLED BY:              MAIN PROGRAM    MOMENT                  *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL QSF(dx4,gx,cfx,nn1)                                     *
C       *          CALL QSF(dz,tmp2,zz,n)                                       *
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
c sabina changed for gnu
        DIMENSION Y(201),Z(201)
cwas      DIMENSION Y(1),Z(1)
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
c**********************************
      subroutine one(j,xmin,ddx,xr,nn1,x)
C     *************************************************************************
C Given a number xr between 0 & 1, using the cum distrib to determine the     *
C corresponding x value:                                                      *
C     *************************************************************************
      dimension xmin(1),ddx(1),x(1)
      common /b5/fv(201,50)
      ts=xmin(j)
      n=1
      fs=xr-fv(n,j)
      if(fs.gt.0.0) go to 13
      x(j)=ts
      go to 500
   13 continue
c     write(6,*) ' ts,fs =',ts,fs
      dt=ddx(j)
      te=ts
  310 continue
      n=n+1
      te=te+dt
      fe=xr-fv(n,j)
      if(n.ne.nn1) go to 14
      if(fe.lt.0.0) go to 400
      x(j)=te
      go to 500
   14 continue
c     write(6,*) 'te,fe =',te,fe
      if(fe.lt.0.0) go to 400
      ts=te
      fs=fe
      go to 310
  400 continue
      x(j)=ts+fs/(fs-fe)*ddx(j)
  500 continue
      return
      end
c**********************************
      subroutine mrand(x,nrv,ic)
C     *************************************************************************
C     *      Generate random numbers:                                         *
C     *************************************************************************
      dimension x(1)
      do 200 ivar=1,nrv
      x(ivar)=rand(ic)
      ic=0
  200 continue
      return
      end
c**********************************
      subroutine rdhist()
C     *************************************************************************
C     *     To transform simulated data into appropriate histogram:           *
C     *************************************************************************
      dimension nct(799),tbd(800),thist(799)
c      open(7,file='hist.dat')
c      rewind(7)
C The histogram density file to be created:
      open(19,file='ff.den')
      rewind(19)
C The simulation data file:
      open(8,file='simul.dat',status='old')
      rewind(8)
      ic=0
      tmax=-1.e+20
      tmin=-tmax
  220 continue
C Read in each simulated input:
      read(8,*,end=520) tsv
C Adjust data minimum and maximum:
      if(tsv.lt.tmin) tmin=tsv
      if(tsv.gt.tmax) tmax=tsv
C Keep the head count:
      ic=ic+1
      go to 220
  520 continue
c     impression=tmax
c     write(6,*) ' tmin,tmax=',tmin,tmax
C To determine number of subintervals:
      kkk=1.+3.322*alog10(float(ic))+0.5
c     write(6,*) ' computed kkk=',kkk
ccc      write(6,*) ' Key in kkk'
ccc      read(5,*) kkk
      kt=kkk-kkk/2*2
      if(kt.eq.0) kkk=kkk+1
c     write(6,*) ' class intervals =',kkk
c     npt=kkk
C The number of subintervals:
      npt=3*kkk
      time=tmax-tmin
C The width of each subinterval:
      delt=time/npt
      ts=tmin
      hdelt=0.5*delt
      do 100 i=1,npt
      nct(i)=0
      tbd(i)=ts
C Set the histogram reference point be the center of subinterval:
      thist(i)=ts+hdelt
      ts=ts+delt
  100 continue
      tbd(npt+1)=tmax
c     write(6,*) 'tbd=',(tbd(i),i=1,npt+1)
c     write(6,*) 'thist=',(thist(i),i=1,npt)
C To count the number of events, nct(i), at each half-closed, half-open subinterval,
C except the last one being closed subinterval:
      rewind(8)
  200 continue
      read(8,*,end=500) tsv
      nst=1
      nend=npt+1
      nhf=npt/2
  210 continue
      if(tsv.lt.tbd(nhf)) then
         nend=nhf
         nhf=(nst+nend)/2
c         write(6,*) 'nst,nhf,nend=',nst,nhf,nend
         go to 210
      else if(tsv.ne.tbd(nhf)) then
         if(tsv.gt.tbd(nhf+1)) then
            nst=nhf+1
            nhf=(nst+nend)/2
c            write(6,*) 'nst,nhf,nend=',nst,nhf,nend
            go to 210
         else
            nct(nhf)=nct(nhf)+1
c            write(6,*) ' nhf,nct(nhf),tsv=',nhf,nct(nhf),tsv
         endif
      else
         nct(nhf)=nct(nhf)+1
c         write(6,*) ' nhf,nct(nhf),tsv=',nhf,nct(nhf),tsv
      endif
      go to 200
  500 continue
c      write(6,*) (nct(i),i=1,npt)
C Write out the histogram file:
      do 600 i=1,npt
      write(19,*) thist(i),nct(i)
  600 continue
      close(8)
      close(19)
      return
      end
c**********************************
       subroutine histspd(zhistm,zsprd)
C     *************************************************************************
C     *     Calculate z mean & z spread from the histogram:                   *
C     *************************************************************************
      dimension z(500),f(500)
C given histogram file:
      open(8,file='ff.den')
      rewind(8)
      n=1
      sum=0.0
      sum2=0.0
      sumf=0.0
  100 continue
      read(8,*,end=200) z(n),f(n)
      sumf=sumf+f(n)
      sum=sum+z(n)*f(n)
      n=n+1
      go to 100
  200 continue
      n=n-1
      sum=sum/sumf
      do 130 i=1,n
      ff=f(i)
      tmp=z(i)-sum
      tmp2=tmp*tmp
      sum2=sum2+ff*tmp2
  130 continue
      sum2=sum2/sumf
      zsprd=6.*sqrt(sum2)
      zhistm=sum
      close(8)
      return
      end
