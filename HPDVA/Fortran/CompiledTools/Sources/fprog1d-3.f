C  fprog1d-3.f:
C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:     TAVA:  for 1 RV                               *
C       *                                                                       *
C       *       PURPOSE:  To find min/max, cumulative & density probabilities,  *
C       *                 moments, and, total adjusted spread in case of running*
C       *                 TAVA after Sensit.                                    *
C       *                                                                       *
C       *       METHOD:   Using user provided RV distribution info and z repre- *
C       *                 sentation do the search and calculation.              *
C       *                                                                       *
C       *       CALLS:    NDTR, ZZP, ROOT, REGION, RANGEN, NUMDIFFR, RINTG1,    *
C       *                 QSF, POLINT, MOMENT, BISECT, ADD, QUADFIT, MYHANDLER, *
C       *                 NUMINTEG                                              *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B4   B6   B9     *
C       *                               B10     B11  YARG                       *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
C  Declare interface datafiles & variables:
	character*50 datatmp,datafile,dataout,empfile,denfile,rsltfile
        character*50 varfile,filename(10)
        character*7 var(10),id1(10)
        character*4 nch(6)
        real*8 um2,um3,um4,a3(3)
        dimension um(5),epss(3),xval(201),gval(201)
        dimension zval(201)
        dimension cntrb(20)
	dimension zfx(201),dfx(201),cfx(301),bfx(201)
	common /b1/ xm(10), sgx(10) 
	common /b2/ int(10),ep(10),iy(10)
	common /b3/ np,l,nn,nn1
	common /b6/ ddx(10),del(10),dx(10)
        common /b9/gx(201,10)
	common /b10/ xl(10),xr(10)
        common /b11/id
	common /xlimc/ xmax(50), xmin(50), x(50)
        common/yarg/iddd
        dimension adjdfx(201),y2(201),xfx(301)
C  ZZP computes cum probability; myhandler handles Numerical Problems:
        external zzp,myhandler
C  3,4,5 sigma cum probabilities:
        data epss/.00135,.000233,.0000317/
C  RV type:
        data nch/'Norm','Unif','Expo','Data','Func','Calc'/
        ihdl=ieee_handler('set','common',myhandler)
C  Read in RV & z info:
        call getarg(1,datatmp)
        open(8,file=datatmp,status='old')
        rewind(8)
        read(8,311) datafile
        read(8,311) dataout
        read(8,311) empfile
        read(8,311) denfile
        read(8,311) rsltfile
  311 format(a50)
        read(8,*) in,nrv,njc,l
        read(8,*) int(1)
        close(8)
        open(8,file=empfile,status='old')
        rewind(8)
        read(8,*) (filename(j),j=1,nrv)
        close(8)
c       write(6,*) (filename(j),j=1,nrv)
      call getarg(2,varfile)
      open(8,file=varfile)
      rewind(8)
      do 44 j=1,nrv
      read(8,*) var(j)
   44 continue
      close(8)
        open(7,file=datafile,status='old')
      rewind(7)
	open(9,file=rsltfile)
        open(11,file=dataout)
c       write(6,*) ' nrv =',nrv
      in=7
      read(7,*) kopt
      do 322 j=1,nrv
      read(7,*) iy(j),xm(j),sgx(j),id1(j)
  322 continue
C  Write out RV info in new format:
      write(11,*) ' '
      write(11,*) '     RV              Mean(or Xmin)    Sigma(or Xmax) 
     1 Type'
      write(11,*) ' ----------------------------------------------------
     1-----'
      do 61 j=1,nrv
      jj=iy(j)
      if (jj .eq. 4) then
      write(11,123) j,var(j),xm(j),sgx(j),nch(jj),filename(j)
      else
      write(11,23) j,var(j),xm(j),sgx(j),nch(jj)
      endif
   61 continue
   23 format('  x0',i1,' = ',a8,2e18.7,a6)
  123 format('  x0',i1,' = ',a8,2e18.7,a6,'(',a10,')')
      write(11,*) ' '
      close(11)
   62 continue
C  Assign desired endpoint cum probability:
        eps=epss(kopt)
        aeps=1.-(eps+eps)
c        a=kopt+5
        a=8.
c        if(nrv.le.3) a=8.
   63 continue
      close(7)
C  Assign #'s of various sizes of sub-intervals:
        nout=l-1
	ln = l - 1
        nn=(l-1)*4
	np = nn / ln
	nn1 = nn + 1
        j=1
C  Internal adjustment for given RV:
C    For Normal Distribution:
	    if (iy(j) .eq. 1) then
C		xa = .70711/sgx(j)
C      ep(j) apparently not required for 1 RV:
		ep(j) = .00147 * sgx(j)
C      internally, use 4 sigma normal distribution:
		asgx = a * sgx(j)
		xmin(j) = xm(j) - asgx / 2.0
		xmax(j) = xmin(j) + asgx
C    For Uniform Distribution:
	    elseif (iy(j) .eq. 2) then
            xmin(j)=xm(j)
            xmax(j)=sgx(j)
            xm(j)=0.5*(xmax(j)+xmin(j))
C      sgx(j) apparently never been used:
            sgx(j)=(xmax(j)-xmin(j))/3.4641
		asgx = xmax(j) - xmin(j)
		ep(j) = .000245 * asgx
C    For Exponential Distribution:
	    elseif (iy(j) .eq. 3) then
C      internally, use 6.61 sigma for exponential distribution:
                xmin(j) = xm(j) - sgx(j)
                xmax(j) = xm(j) + 5.61*sgx(j)
                asgx = xmax(j) - xmin(j)
C      modify here for the density function zzp (not a good fix):
                xm(j) = sgx(j)
		ep(j) = .000147 * asgx
C    For internal Data Type Distribution (Data,Func or Calc):
	    elseif (iy(j) .le. 6) then
                open(8,file=filename(j),status='old')
                rewind(8)
		read(8,*) spread,xmin(j), xmax(j),nout1
		asgx = xmax(j) - xmin(j)
C      just a dummy one:
		xm(j) = (xmax(j) + xmin(j))/2.0
		sgx(j) = asgx/spread
		ep(j) = 0.000147*asgx
                do 1 k=1,nout1
                read(8,*) xval(k),gval(k)
    1 continue
		close(8)
	    else
                open(8,file='R000.exit')
                rewind(8)
                write(8,'(a)') ' un-spec distr'
                close(8)
c		write(6,'(a)') ' un-spec distr'
		stop
	    endif
	    xl(j) = xmin(j)
	    xr(j) = xmax(j)
C  Assign various sizes of sub-intervals:
	    dx(j) = asgx / ln
            ddx(j)=asgx/nn
            del(j)=ddx(j)/2.
C  Calculate mean for internal Data Type (4 or 5) Distribution:
            if (iy(j).ge.4) then
            y=xmin(j)
            do 2 k=1,nn1
C    do linear interpolation:
        if (y .gt. xval(nout1)) y=xval(nout1)
            call polint(xval,gval,nout1,y,deny,deltay)
C    to get refined density:
            gx(k,j)=deny
            y=y+ddx(j)
    2       continue
C    get the whole array of cum function cfx:
        call qsf(ddx(j),gx(1,j),cfx,nn1)
c       if(abs(cfx(nn1)-aeps).gt.0.001) then
c       write(6,*) ' area = ',cfx(nn1)
        do 46 k=1,nn1
c       gx(k,j)=aeps/cfx(nn1)*gx(k,j)
C    adjust density to give total cum density to be 1:
        gx(k,j)=1./cfx(nn1)*gx(k,j)
   46 continue
c       endif
C  Call subroutine moment:
        call moment(xmin(j),ddx(j),nn1,gx(1,j),um,1)
C  to get the mean:
        xm(j)=um(1)
            endif
          j=1
        x(j)=xm(j)
C  Calculate z value at mean:
        call xlim1(z2)
        z2s=z2
        eps4=1.-eps
        j=1
C  Calculate cum density for case '<':
        id=1
C  Find initial rough zmin(z1) & zmax(z3):
        call rangen(j,z1,z3)
        zx=0.5*(z3-z1)
        z2=0.5*(z1+z3)
C  Indicate the first time calling zzp to create the z-value array zval:
       iddd=0
  224 continue
c       write(6,*) ' first time call zzp'
       fmm=zzp(z2,j,zval)
C  Indicate that the array zval has been created:
        iddd=1
c      write(6,*) ' z2,fmm=',z2,fmm
       if(fmm.gt.0.01) go to 223
C  Find z2 so that its cum prob .gt. 0.01:
       z2=z2+0.1*zx
       go to 224
  223 continue
        z1=z1-zx
        z3=z3+zx
        z2=z2+0.01*zx
        fmin=zzp(z1,j,zval)
c       id=1
        fmax=zzp(z3,j,zval)
c       id=1
  222   continue
        if(fmin.gt.eps) then
C  Find z1 so that its cum prob .lt. eps:
        z1=z1-zx
        fmin=zzp(z1,j,zval)
c       write(6,*) ' z1,fmin=',z1,fmin
        go to 222
        endif
c       id=-1
  333   continue
        if(fmax.lt.eps4) then
C  Find z3 so that its cum prob .ge. eps4:
        z3=z3+zx
        sfmax=fmax
        fmax=zzp(z3,j,zval)
c       write(6,*) ' z3,fmax=',z3,fmax
C    or the increase of cum prob is very small:
        if(abs(sfmax/fmax-1.).lt.0.0001) go to 444
        go to 333
        endif
  444   continue
c       id=1
c       write(6,*) nrv,z1,z2,z3,z2s
c       write(6,*) fmin,fmax
C  Call bisect to find zmin:
        call bisect(zzp,j,eps,z1,z2,zmin,pmin,z2s,zval)
C  For case '>':
        id=-1
C  Call bisect to find zmax:
        call bisect(zzp,j,eps,z2,z3,zmax,pmax,z2s,zval)
        id=1
        pmax=zzp(zmax,j,zval)
c       pmax=1.-pmax
c       write(6,*) zmin,zmax,pmin,pmax
	pl = pmin
        fmult=aeps/(pmax-pmin)
	pmin = eps
	pmax = 1.-eps
C  Write out the results:
c      write(9,*) ' '  sabina elimate extra space because of blow up in
c                      data2.exe in optimization
        write(9,*) '****************************************************
     1**************************'
        write(9,*) ' '
      write(9,113) kopt+5,pmin,pmax
  113 format( ' For spread EQUIVALENT to',i2,
     1' sigma ( i.e., F(zmin)=',f8.5,'  F(zmax)=',f8.5,' ),')
      write(9,*) ' '
      write(9,112) zmin,zmax
  112 format( ' THE LOWER & UPPER z VALUES ARE:  zmin =',f14.6,',  zmax
     1=',f14.6)
      write(9,*) ' '
      write(9,*) ' THE TOTAL SPREAD OF z IS:',zmax-zmin
        write(9,*) ' '
        write(9,*) '****************************************************
     1**************************'
c      write(6,*) ' '
c        write(6,*) '****************************************************
c     1**************************'
c      write(6,*) ' '
c      write(6,113) kopt+5,pmin,pmax
c      write(6,*) ' '
c      write(6,112) zmin,zmax
c      write(6,*) ' '
c      write(6,*) ' The total spread of z is:',zmax-zmin
c        write(6,*) ' '
c        write(6,*) '****************************************************
c     1**************************'
        x(j)=xm(j)
	zint = (zmax - zmin)/nout
	nout1 = nout+ 1
	dfx(1) = 0.0
	dfx(nout1) = 0.0
	bfx(1) = pmin
	bfx(nout1) = pmax
        zfx(1)=zmin
        zfx(nout1)=zmax
	do 40 i = 1, nout-1
	    w = zmin + i*zint
            zfx(i+1)=w
C  Calculate the array of cum probability:
 40	    bfx(i+1) = eps + fmult*(zzp(w,1,zval)-pl)
c        write(6,*) ' cum. func'
c         write(6,*) (bfx(i),i=1,nout1)
C  Create the cum data file:
       open(7,file='R000.cum')
       rewind(7)
       spread=kopt+5
       write(7,*) spread,zmin,zmax,nout1
        do 401 i=1,nout1
       write(7,*)  zfx(i),bfx(i)
401    continue
       close(7)
        zx=(zmax-zmin)/nn
C  Make quadratic adjustment on tails, if necessary:
        zint10=.1*zint
        w=zmin-zint
        d10=eps+fmult*(zzp(w,1,zval)-pl)
        if(d10.lt.0.) d10=0.
        fzmin=0.5*(bfx(2)-d10)/zint
c       dfx(1)=0.5*(bfx(2)-d10)/zint
c       write(6,*) ' bfx(0),dfx(1)=',d10,dfx(1)
        w=zmax+zint
        d10=eps+fmult*(zzp(w,1,zval)-pl)
        if(d10.gt.1.) d10=1.
        fzmax=0.5*(d10-bfx(nout))/zint
c       dfx(nout1)=0.5*(d10-bfx(nout))/zint
c       write(6,*) ' bfx(nout1+1),dfx(nout1)=',d10,dfx(nout1)
        z10=zmin+zint10
        p10=eps+fmult*(zzp(z10,1,zval)-pl)
        dfx(1)=(p10-pmin)/zint10
c       write(6,*) ' at zmin z10,p10 = ',z10,p10,'  dfx(1) = ',dfx(1)
        z10=zmax-zint10
        p10=eps+fmult*(zzp(z10,1,zval)-pl)
        dfx(nout1)=(pmax-p10)/zint10
c       write(6,*) ' at zmax p10 = ',p10,'  dfx(nout1) = ',dfx(nout1)
        if (dfx(nout1) .lt. 0.) dfx(nout1)=0.
c
c Flags for extraporation at head & tail:
        kflgh=0
        kflgt=0
        sum1=0.0
        sum2=0.0
        nst=1
        nend=nout1
C    create dfx(2),...,dfx(nout):
        call numdiffr(nout1,zint,bfx,dfx)
c       write(6,*) 'dfx(1) = ',dfx(1)
c       write(6,*) 'dfx(2) = ',dfx(2)
c       write(6,*) 'dfx(3) = ',dfx(3)
c       write(6,*) 'fzmin  = ',fzmin
        test=dfx(2)-dfx(3)
        if (test .ge. 0.) then
         nst=2
         goto 55
        endif
        test1=abs((dfx(1)-dfx(2))/test-1.)
        test2=abs((fzmin-dfx(2))/test-1.)
        if(test1.gt.test2) dfx(1)=fzmin
c       write(6,*) ' After adjustment: dfx(1) = ',dfx(1)
   57 continue
c       write(6,*) 'dfx(nout1) = ',dfx(nout1)
c       write(6,*) 'dfx(nout) = ',dfx(nout)
c       write(6,*) 'dfx(nout-1) = ',dfx(nout-1)
c       write(6,*) 'fzmax  = ',fzmax
        test=dfx(nout)-dfx(nout-1)
        if (test .ge. 0.) then
         nend=nout
         goto 56
        endif
        test1=abs((dfx(nout1)-dfx(nout))/test-1.)
        test2=abs((fzmax-dfx(nout))/test-1.)
        if(test1.gt.test2) dfx(nout1)=fzmax
c       write(6,*) ' After adjustment: dfx(nout1) = ',dfx(nout1)
        goto 58
c       call diff5(nout1,bfx,zint,dfx)
c       write(6,*) ' densitiy'
c       write(6,*) (dfx(i),i=1,nout1)
c       zx=(zmax-zmin)/nn
c       nst=1
c       nend=nout1
c       sum1=0.0
c       sum2=0.0
c       zint10=0.1*zint
c       itest=0
c       if(dfx(2).lt.dfx(3)) goto 55
c       p10=zzp(zmin+zint10,j,zval)
c       d10=(p10-pmin)/zint10
c       write(6,*) ' p10 = ',p10,'  d10 = ',d10
c       test=dfx(2)-dfx(3)
c       if(test.gt.0.0) then
   55 continue
C    do quadratic adjustment at zmin:
c       itest=1
        um(1)=zmin+zint
        um(2)=um(1)+zint
        um(3)=um(2)+zint
        call quadfit(um,dfx(2),zmin,d10,a3)
        dfx(1)=d10
c       write(6,*) ' After adjustment: dfx(1) = ',dfx(1)
c       write(6,*) 'dfx(1) revised',d10
        um(1)=d10
c       zx=(zmax-zmin)/nn
        z1=zmin+zx
        z2=z1+zx
        z3=z2+zx
        um2=a3(1)+z1*(a3(2)+z1*a3(3))
        um3=a3(1)+z2*(a3(2)+z2*a3(3))
        um4=a3(1)+z3*(a3(2)+z3*a3(3))
        ccfh2=um2
        ccfh3=um3
        ccfh4=um4
C set flag for head extraporation:
        kflgh=1
        um(2)=um2
        um(3)=um3
        um(4)=um4
c       um(2)=a3(1)+z1*(a3(2)+z1*a3(3))
c       um(3)=a3(1)+z2*(a3(2)+z2*a3(3))
c       um(4)=a3(1)+z3*(a3(2)+z3*a3(3))
        um(5)=dfx(2)
c       write(6,*) ' um =',(um(i),i=1,5)
        call numinteg(5,zx,um,sum1)
c       write(6,*) ' sum1 =',sum1
c       write(6,*) ' dfx(1) revised = ',d10
c       nst=2
c       else
c       if(dfx(2).gt.abs(test)) go to 55
        goto 57
c       endif
c       if(itest.eq.0) then
c       if(dfx(nout).lt.dfx(nout-1)) goto 56
c       p10=zzp(zmax-zint10,j,zval)
c       d10=(p10-pmax)/zint10
c       write(6,*) ' p10 = ',p10,'  d10 = ',d10
c       test=dfx(nout)-dfx(nout-1)
c       if(test.gt.0.0) dfx(nout1)=d10
c       if(test.gt.0.0) then
   56 continue
C    do quadratic adjustment at zmax:
        um(3)=zmax-zint
        um(2)=um(3)-zint
        um(1)=um(2)-zint
        call quadfit(um,dfx(nout-2),zmax,d10,a3)
        dfx(nout1)=d10
c       write(6,*) 'dfx(nout1) revised',d10
c       nend=nend-1
        um(1)=dfx(nout)
c       zx=(zmax-zmin)/nn
        z3=zmax-zx
        z2=z3-zx
        z1=z2-zx
c       um(2)=a3(1)+z1*(a3(2)+z1*a3(3))
c       um(3)=a3(1)+z2*(a3(2)+z2*a3(3))
c       um(4)=a3(1)+z3*(a3(2)+z3*a3(3))
        um2=a3(1)+z1*(a3(2)+z1*a3(3))
        um3=a3(1)+z2*(a3(2)+z2*a3(3))
        um4=a3(1)+z3*(a3(2)+z3*a3(3))
C set flag for tail extraporation:
        kflgt=1
        ccft2=um2
        ccft3=um3
        ccft4=um4
        um(2)=um2
        um(3)=um3
        um(4)=um4
        um(5)=d10
        call numinteg(5,zx,um,sum2)
c       else
c       if(dfx(nout).gt.abs(test)) go to 56
c       endif
c       endif
   58 continue
c       nst=1
c       nend=nout1
        call numinteg(nend-nst+1,zint,dfx(nst),sum3)
c       write(6,*) ' nst,nend=',nst,nend
c       write(6,*) ' sum =',sum1,sum2,sum3
C  Adjusted total cum probability:
        cfx(nout1)=sum1+sum2+sum3
c       call qsf(zint,dfx,cfx,nout1)
c       write(6,*) ' aeps =',aeps
c       write(6,*) ' cfx(nout1) =', cfx(nout1)
c       if (abs(cfx(nout1)-aeps) .gt. .001) then
	    do 45 i = 1, nout1
c 		dfx(i) = aeps*dfx(i)/cfx(nout1)
C  Modify densities so that the total cum probability will be 1:
  		dfx(i) = dfx(i)/cfx(nout1)
c       write(6,*) ' dfx(',i,') =',dfx(i) 
 45     continue
          ccfh2=ccfh2/cfx(nout1)
          ccfh3=ccfh3/cfx(nout1)
          ccfh4=ccfh4/cfx(nout1)
          ccft2=ccft2/cfx(nout1)
          ccft3=ccft3/cfx(nout1)
          ccft4=ccft4/cfx(nout1)
c       endif
c       write(6,*) ' density'
c       write(6,*) (dfx(i),i=1,nout1)
C  Create density data file:
C Use spline to create density file:
c        open(8,file=denfile)
c        rewind(8)
c        spread=kopt+5
c        write(8,*) spread,zmin,zmax,nout1
	do 50 i = 1,nout1
	    w = zmin + (i-1)  * zint
c    write(8,'(2e14.6)') w, dfx(i)
            zfx(i)=w
50	continue
c y' of first point ( half of the y' of first interval )
       yp1=0.5*(dfx(2)-dfx(1))/(zfx(2)-zfx(1))
c y' of last point ( half of th y' of last interval )
       ypn=0.5*(dfx(nout1)-dfx(nout))/(zfx(nout1)-zfx(nout))
c y2 = y'' of datapoint ( output)
      call spline(zfx,dfx,nout1,yp1,ypn,y2)
c       y=zmin
C  Create finer density array, cfx, with sub-interval length zx:
c       do 51 i=1,nn1
c       if (y .gt. zfx(nout1)) y=zfx(nout1)
c       call polint(zfx,dfx,nout1,y,deny,deltay)
c       cfx(i)=deny
c       y=y+zx
c  51 continue
         open(8,file=denfile)
         rewind(8)
         spread=kopt+5
         write(8,*) spread,zmin,zmax,4*nout+1
       do 551 k=1,nout1
         dddx=dfx(k+1)-dfx(k)
         ddxx=zfx(k+1)-zfx(k)
        xfx(4*(k-1)+1)=zfx(k)
        xfx(4*(k-1)+2)=zfx(k)+.25*ddxx
        xfx(4*(k-1)+3)=zfx(k)+.5*ddxx
        xfx(4*(k-1)+4)=zfx(k)+.75*ddxx
        cfx(4*(k-1)+1)=dfx(k)
c
         xx=xfx(4*(k-1)+2)
         call splint(zfx,dfx,y2,nout1,xx,yy)
         if (yy .lt. 0.) then
        cfx(4*(k-1)+2)=dfx(k)+.25*dddx
        cfx(4*(k-1)+3)=dfx(k)+.5*dddx
        cfx(4*(k-1)+4)=dfx(k)+.75*dddx
c       cfx(4*(k-1)+2)=dfx(k)+.25*(dfx(k+1)-dfx(k))
c       cfx(4*(k-1)+3)=dfx(k)+.5*(dfx(k+1)-dfx(k))
c       cfx(4*(k-1)+4)=dfx(k)+.75*(dfx(k+1)-dfx(k))
         goto 550
         else
         cfx(4*(k-1)+2)=yy
         endif
c
         xx=xfx(4*(k-1)+3)
         call splint(zfx,dfx,y2,nout1,xx,yy)
         if (yy .lt. 0.) then
        cfx(4*(k-1)+2)=dfx(k)+.25*dddx
        cfx(4*(k-1)+3)=dfx(k)+.5*dddx
        cfx(4*(k-1)+4)=dfx(k)+.75*dddx
         goto 550
         else
         cfx(4*(k-1)+3)=yy
         endif
c
         xx=xfx(4*(k-1)+4)
         call splint(zfx,dfx,y2,nout1,xx,yy)
         if (yy .lt. 0.) then
        cfx(4*(k-1)+2)=dfx(k)+.25*dddx
        cfx(4*(k-1)+3)=dfx(k)+.5*dddx
        cfx(4*(k-1)+4)=dfx(k)+.75*dddx
         goto 550
         else
         cfx(4*(k-1)+4)=yy
         endif
 550   continue
 551   continue
         xfx(4*nout+1)=zfx(nout1)
         cfx(4*nout+1)=dfx(nout1)
c      If (kflgh .eq. 1) then
c       cfx(2)=ccfh2
c       cfx(3)=ccfh3
c       cfx(4)=ccfh4
c      endif  
c      If (kflgt .eq. 1) then
c       cfx(nn-2)=ccft2
c       cfx(nn-1)=ccft3
c       cfx(nn)=ccft4
c      endif
C  Make quadratic adjustment on both ends for the refined density array(cfx):
c      call add(nout1,nn1,zmin,zmax,zfx,dfx,zx,cfx)
        call numinteg(4*nout+1,zx,cfx,area)
        do 556 k=1,4*nout+1
         cfx(k)=cfx(k)/area
         write(8,*) xfx(k),cfx(k)
 556    continue
C  Calculate the moments:
        call moment(zmin,zx,4*nout+1,cfx,um,4)
c       call moment(zmin,zx,2*nn+1,cfx,um,4)
C  Treating case for higher contributors out of Sensit:
       open(11,file='R000.sense',status='old',err=99)
       read(11,*) istatus
       if (istatus .eq. 2) then
        close(11)
c       open(11,file='R000.cntrb',status='old')
        open(11,file='R000.CNTRB',status='old')
C  Read in contribution percentages:
        read(11,*) (cntrb(j),j=1,nrv)
        close(11)
        tcntrb=0.
        do 98 k=1,nrv
C  Calulate total contributions:
         tcntrb=tcntrb+cntrb(k)
  98    continue
c       adjzmax=um(1)+(zmax-um(1))*100./tcntrb
c       adjzmin=um(1)+(zmin-um(1))*100./tcntrb
C  Calculate adjusted total spread:
        totsprd=10.*(zmax-zmin)/(sqrt(tcntrb))
c       write(6,*) 'zmin = ', zmin
c       write(6,*) 'zmax = ', zmax
c       write(6,*) 'tcntrb =',tcntrb
c       write(6,*) 'sqrt(tcntrb) =', sqrt(tcntrb)
c       write(6,*) 'totsprd = ',totsprd
C  Calculate adjusted zmin & zmax:
        alpha=(um(1)-zmin)/(zmax-zmin)
        adjzmin=um(1)-alpha*totsprd
        adjzmax=adjzmin+totsprd
C Create adjusted density file, R000.DENA  :
        adjzint=totsprd/nout/4.
        call numinteg(4*nout+1,adjzint,cfx,sumz)
        do 151 i = 1,4*nout+1
        adjdfx(i)=cfx(i)/sumz
 151    continue
c       write(6,*) ' sumz = ', sumz
        open(11,file='R000.DENA')
        rewind(11)
        spread=kopt+5
         write(11,*) spread,adjzmin,adjzmax,4*nout+1
        do 51 i = 1,4*nout+1
            w = adjzmin + (i-1) * adjzint
            write(11,'(2e14.6)') w, adjdfx(i)
51      continue
c       call numinteg(nout1,adjzint,adjdfx,adjsumz)
c       write(6,*) ' adjsumz = ', adjsumz
        close(11)
        write(9,*) ' ***'
c       write(6,*) ' ***'
        write(9,981) tcntrb
c       write(6,981) tcntrb
        write(9,982) adjzmin,adjzmax
c       write(6,982) adjzmin,adjzmax
        write(9,*) ' '
c       write(6,*) ' '
 981  format( ' Since the above only accounted for ',f5.1,'% of contribu
     1tion, the total effect of')
 982  format( ' all the RVs would yield approx.:   zmin =',f14.6,',   zm
     1ax=',f14.6)
C  Write out results:
      write(9,*) ' And the TOTAL ADJUSTED SPREAD OF z IS:',totsprd
c      write(6,*) ' And the TOTAL ADJUSTED SPREAD OF z IS:',totsprd
        write(9,*) ' '
c        write(6,*) ' '
      endif
C  Write out moments:
        write(9,*) '****************************************************
     1**************************'
c       write(6,*) '****************************************************
c    1**************************'
  99    continue
c       write(6,*) ' '
c     write(6,77) um(1),um(2)
   77 format(' Mean          =',e12.4,',  Sigma          =',e12.4)
c     write(6,*) ' '
c     write(6,78) um(3),um(4)
   78 format(' 3rd C. Moment =',e12.4,',  4th C. Moment  =',e12.4)
c       write(6,*) ' '
        write(9,*) ' '
        write(9,*) '     Mean            Sigma        3rd C. Moment
     1   4th C. Moment'
        write(9,*) ' ---------------------------------------------------
     1--------------'
      write(9,11) (um(j),j=1,4)
   11 format(e12.4,5x,e12.4,5x,e12.4,5x,e12.4)
        write(9,*) ' '
        write(9,*) '****************************************************
     1**************************'
        write(9,*) ' '
        close(8)
        close(9)
c       write(6,*) ' '
c       write(6,*) ' '
c       write(6,*) ' *** Please IGNORE the following SYSTEM MESSAGE ***'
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
	real function zzp(v,n,zval)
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
C       *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B10   YARG       *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
        dimension zval(1)
        dimension phi(201),xt(201)
	common /xlimc/xmax(50),xmin(50),x(50)
	common /b1/xm(10),sgx(10)
	common /b2/i(10),ep(10),ix(10)
        common /b3/ np,l,nn,nn1
	common /b10/xl(10),xr(10)
c       common/yarg/vs,phi(201),xt(201)
        common/yarg/idd
        dx=(xmax(n)-xmin(n))/(nn1-1)
c       the dx above is really ddx in the main program
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
        if(idd.eq.0) then
        do 10 ii=1,nn1
        xts=xmin(n)+(ii-1)*dx
C    varying only x(n) along the endpoints
        x(n)=xts
        xt(ii)=xts
C    call the user fuction to calculate phi(ii)
        call xlim1(phi(ii))
        zval(ii)=phi(ii)
   10   continue
        else
C  The 11 do loop is extra. In fact, l should be replaced by nn1 to make sense:
css        do 11 ii=1,l
c       xts=xmin(1)+(ii-1)*dx
css        xts=xmin(n)+(ii-1)*dx
css        xt(ii)=xts
css        phi(ii)=zval(ii)
css   11 continue
c       write(6,*) ' read zval, itt=',itt
c       write(6,*) (phi(ii),ii=1,l)
        endif
c       write(6,*) (phi(ii),ii=1,l)
C assign mean back to x(n)
        x(n)=xm(n)
C determine the number of the allowable interval(s) and the endpoints
        call region(nn1,xt,phi,v,i(1),xl(1),xr(1))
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
                xl(1)=xl(1)-xmin(n)
                xr(1)=xr(1)-xmin(n)
                zzp =(exp(-xl(1)/xm(n)) - exp(-xr(1)/xm(n)))/
     1                .998653
C         empirical distribution:
              elseif (ix(n).le.5) then
                zzp=zpa(i(1))
	      else
                open(8,file='R000.exit')
                rewind(8)
                write(8,'(a)') ' unknown distr for X1 '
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
                xl(1)=xl(1)-xmin(n)
                xr(1)=xr(1)-xmin(n)
                zzp = 1.-(exp(-xl(1)/xm(n)) + exp(-xr(1)/xm(n)))/
     1                .998653
C         empirical distribution:
              elseif(ix(n).le.6) then
                zzp=zpa(i(1))
	      else
                open(8,file='R000.exit')
                rewind(8)
                write(8,'(a)') ' unknown distr for X1 '
                close(8)
c	        write(6,'(a )')' unknown distr for X1 '
	        stop
	      endif
	    endif
	endif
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
C       *       CALLED BY:      REGION                                          *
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
C       *                 below phi0 (for id =1).                               *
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
c    kk = # of data points
c    x,phi = data points ( total # of pair = kk )
c    phi0 = constraint constant
c    i = # of region found with phi value <=(>=) phi0 if id=1(-1)
c       (i <= 2 allowable)
c    xl,xr = starting x and ending x of region with phi <= phi0
c            ( total # of pair = i )
c    i = 0, no region been found with phi value = phi0
      common/b11/id
      dimension x(1),phi(1),xl(50),xr(50)
C # of allowable intervals found
      i=0
C # of roots(interval endpoinds) found
      ilr = 0
      phi0s=id*phi0
      phi1=id*phi(1)
c iq=2, phi values >= phi0s
      iq=2
      if(phi1.le.phi0s) then
c iq=1, phi values <= phi0s
      iq=1
      i=1
      xl(1)=x(1)
      endif
      x1=x(1)
      do 100 k=1,kk-1
      phi2=id*phi(k+1)
      x2=x(k+1)
      go to (110,120),iq
  110 continue
      if(phi2.le.phi0s) go to 130
C find xt whose linearly interpolated phi value is phi0s
      call root(x2,x1,phi2,phi1,phi0s,xt)
      xr(i)=xt
      ilr = ilr + 1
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
      ilr = ilr + 1
  130 continue
      x1=x2
      phi1=phi2
  100 continue
c     if (ilr .gt. 2) go to 400
      if (ilr .gt. 2) then
        i=ilr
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
      if(i.eq.1) then
         xll=xl(1)
         xrr=xr(1)
      elseif(i.eq.2) then
         xll=xr(1)
         xrr=xl(2)
      else
  400 continue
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
c      write(6,*) ' '
c      write(6,*) '*** Rare difficulty encountered (see manual,PART B).'
c      write(6,*) '    Any results shown on screen are ok. '
c      write(6,*) ' '
c      write(6,*) ' '
c      write(6,*) '*** Please ignore the following system message: '
c      write(6,*) ' '
         call exit()
      endif
      return
      end
C ***************
C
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
        common /b1/xm(10),sgx(10)
        common /b2/int(10),ep(10),id(10)
          xmin=xxmin(j)
          xmax=xxmax(j)
	    dx = (xmax-xmin)/6.
	    zmin = 1.e08
	    zmax = -1.e08
C start at xmin(j)
	    x(j) = xmin
	    do 48 k = 1,7
              call xlim1(zx)
	      write(8,'(6e13.5)') (x(l),l=1,nrv),zx
	      if (zx .lt. zmin) zmin=zx
	      if (zx .gt. zmax) zmax=zx
C increment with dx
	      x(j) = x(j) + dx
48	    continue
C assign mean back to x(j)
	    x(j) = xm(j)
	return
	end
C ***************
C
	subroutine numdiffr(n,dx,y,g)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        NUMDIFFR                                *
C       *                                                                       *
C       *       PURPOSE:  Perform a numerical differentiation.                  *
C       *                                                                       *
C       *       METHOD:   Use two neighboring points to calculate the Newton    *
C	*		  difference.                                           *
C       *                                                                       *
C       *       CALLED BY:              Main Program                            *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL NUMDIFFR(nout1,zint,bfx,dfx)                            *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       N    - # of elements of the given array y       *
C	*			DX   - the equal increment for the x coordinate *
C	*			Y    - the y-value array                        *
C       *                                                                       *
C       *          OUTPUT:      G    - the derivative array for the mid n-2 pts *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
	dimension y(1),g(1)
	do 10 i = 2, n-1
C the Newton difference
	  g(i) = (y(i+1) -y(i-1))/2.0/dx
10	continue
	return
	end
C *******************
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
c ****************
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
C *******************
        subroutine moment(zmin,dz,n,f,um,id)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        MOMENT                                  *
C       *                                                                       *
C       *       PURPOSE:  Calculates the mean, standard deviation, third and    *
C	*		  fourth mements of z.                                  *
C       *                                                                       *
C       *       METHOD:   Integrate z*f from zmin to zmin+(n-1)dz with equal    *
C       *                 increment of dz to calculate the mean zm. When id .ne.*
C	*		  1, it will also output standard deviation, third and  *
C	*		  fourth moments by integrating f*(z-mz)**2, f*(z-mz)**3*
C	*		  and f*(z-mz)**4.                                      *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      (NONE)                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL MOMENT(xmin(j),ddx(j),nn1,gx(1,j),um,1)                 *
C       *          CALL MOMENT(zmin,zx,nn1,cfx,um,4)                            *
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
C *************************
C
        subroutine bisect(denfn,n,eps4,zmin,zm,zl,fl,zmm,zval)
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
C       *                       ZMM    - the reference point to be compared to  *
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
      dimension zval(1)
      common/b11/id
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
      fl=denfn(zl,n,zval)
C subtract the target probability
      del=fl-eps4
      if(ic.eq.1) del1=del
      if(ic.eq.2) then
C test it with the previous difference
      test=del/del1
      if(test.gt.0.) then
C    for the case '>':
       if(id.lt.0) then
C      adjust the interval accordingly:
        if(del.lt.0.) then
c 9-17-93 modification due to the case when z1 negative:
c          z1=0.5*z1
           z1=z1-0.5*abs(z2-z1)
        else
        z1=zl
C      loop back for bisection
        go to 1
        endif
C      start it over again
        go to 2
C    for the case '<':
        else
        endif
       endif
      endif
      iter=iter+1
C quit if iterate for more than 50 times
      if(iter.gt.50) go to 10
C exit if very close to the target
      if(abs(del)/eps4.lt.0.005) go to 10
C or very close to endpoint relative to the reference point
c     if(abs(abs((zl-zmm)/(z2-zmm))-1.).lt.0.00001) go to 10
      if(abs(zl-z2).lt.0.00001*zl) go to 10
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
C ***************
        subroutine add(nout1,nn1,xmin,xmax,xval,gval,ddx,gx)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        ADD                                     *
C       *                                                                       *
C       *       PURPOSE:  Modify the first and last 2-4 elements of the density *
C       *                 array gx, by using the quadratic forms created from   *
C       *                 the first and last three elements of the original     *
C       *                 density array gval, respectively                      *
C       *                                                                       *
C       *       METHOD:   Use the quadratic form created from three points to   *
C       *                 the modification.                                     *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:      CUBFIT                                  *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL ADD(nout1,nn1,xmin(j),xmax(j),xval,gval,dx4,gx)         *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       NOUT1  - # of elements in array gval            *
C       *                       NN1    - # of elements in array gx              *
C       *                       XMIN   - the minimum value of the RV            *
C       *                       XMAX   - the maximum value of the RV            *
C       *                       XVAL   - the corresponding x-values of gval     *
C       *                       GVAL   - the original density array             *
C       *                       DDX    - the refined increment                  *
C       *                       GX     - the refined density array              *
C       *                                                                       *
C       *          OUTPUT:      GX     - the refined density array              *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      dimension a3(3),um(3),xval(1),gval(1),gx(1)
      um(1)=xmin+ddx
      um(2)=um(1)+ddx
      um(3)=um(2)+ddx
C create quadratic form from (xval(i),gval(i)), i=1,2,3
      call quadfit(xval(1),gval(1),um(1),deny,a3)
C to modify gx(i+1)
      gx(2)=deny
      gx(3)=a3(1)+um(2)*(a3(2)+um(2)*a3(3))
      gx(4)=a3(1)+um(3)*(a3(2)+um(3)*a3(3))
C do the same for the other end
      um(1)=xmax-ddx
      um(2)=um(1)-ddx
      um(3)=um(2)-ddx
      call quadfit(xval(nout1-2),gval(nout1-2),um(1),deny,a3)
      gx(nn1-1)=deny
      gx(nn1-2)=a3(1)+um(2)*(a3(2)+um(2)*a3(3))
      gx(nn1-3)=a3(1)+um(3)*(a3(2)+um(3)*a3(3))
      return
      end
C ****************
        subroutine quadfit(x3,z3,x,z,a3)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        QUADFIT                                 *
C       *                                                                       *
C       *       PURPOSE:  Create a quadratic form from given three points.      *
C       *                                                                       *
C       *       METHOD:   Direct solution of linear equations.                  *
C       *                                                                       *
C       *       CALLED BY:      ADD                                             *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL QUADFIT(xval(1),gval(1),um(1),deny,a3)                  *
C       *          CALL QUADFIT(xval(nout1-2),gval(nout1-2),um(1),deny,a3)      *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       X3  - array of the x-coordinates                *
C       *                       Z3  - array of the y-coordinates                *
C       *                       X   - a given x-coordinate                      *
C       *                                                                       *
C       *          OUTPUT:      Z   - the crresponding y-coordinate for X       *
C       *                       A3  - array of the coefficients of the          *
C       *                             quadratic form.                           *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
c     dimension a3(1),z3(1),x3(1)
      dimension z3(1),x3(1)
      real*8 a3(1),x0,x1,x2,z0,z1,z2,a0,a1,a2
      z0=z3(1)
      z1=z3(2)
      z2=z3(3)
      x0=x3(1)
      x1=x3(2)
      x2=x3(3)
c     deno=(x1-x0)*(x0*x1+x2*(x2-(x1+x0)))
      dx=x1-x0
C find the quadratic form's coefficients:
c     a2=(z2*(x1-x0)-z1*(x2-x0)+z0*(x2-x1))/deno
      a2=0.5*(z2+z0-2*z1)/(dx*dx)
c     a1=((z1-z0)-a2*(x1-x0)*(x1+x0))/(x1-x0)
      a1=(z1-z0)/dx-a2*(x1+x0)
      a0=z2-x2*(a1+a2*x2)
C the quadratic form:
      z=a0+x*(a1+a2*x)
      a3(1)=a0
      a3(2)=a1
      a3(3)=a2
      return
      end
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
C       *                       CODE    -  error code                           *
C       *                       CONTEXT -  error context                        *
C       *                                                                       *
C       *          OUTPUT:      EXIT from execution with message                *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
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
C ***************
C
        subroutine numinteg(n,dx,y,g)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        NUMINTEG                                *
C       *                                                                       *
C       *       PURPOSE:  Perform a numerical integration.                      *
C       *                                                                       *
C       *       METHOD:   Calculate the area through linear interpolation.      *
C       *                                                                       *
C       *       CALLED BY:              Main Program                            *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL NUMINTEG(5,zx,um,sum1)                                  *
C       *          CALL NUMINTEG(5,zx,um,sum2)                                  *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       N    - # of elements of the given array y       *
C       *                       DX   - the equal increment for the x coordinate *
C       *                       Y    - the y-value array                        *
C       *                                                                       *
C       *          OUTPUT:      G    - the integral.                            *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      dimension y(1)
      n2=n/2
      itest=n-n2*2
      g=0.5*(y(1)+y(n))
      if(n.le.3) go to 20
      do 10 i=1,n2-1
      g=g+(y(i+1)+y(n-i))
   10 continue
   20 continue
      if(itest.ne.0) g=g+y(n2+1)
      g=g*dx
      return
      end
C       *************************************************************************
      subroutine spline(x,y,n,yp1,ypn,y2)
C       *************************************************************************
      parameter (nmax=100)
      dimension x(n),y(n),y2(n),u(nmax)
      if (yp1.gt.0.99e30) then
          y2(1)=0.0
          u(1)=0.0
      else
          y2(1)=-0.5
          u(1)=(3./(x(2)-x(1)))*((y(2)-y(1))/(x(2)-x(1))-yp1)
      endif
      do 11 i=2,n-1
            sig=(x(i)-x(i-1))/(x(i+1)-x(i-1))
            p=sig*y2(i-1)+2.
            y2(i)=(sig-1.)/p
            u(i)=(6.*((y(i+1)-y(i))/(x(i+1)-x(i))-(y(i)-y(i-1))
     1           /(x(i)-x(i-1)))/(x(i+1)-x(i-1))-sig*u(i-1))/p
   11 continue
      if(ypn.gt.0.99e30) then
         qn=0.0
         un=0.0
      else
         qn=0.5
         un=(3./(x(n)-x(n-1)))*(ypn-(y(n)-y(n-1))/(x(n)-x(n-1)))
      endif
      y2(n)=(un-qn*u(n-1))/(qn*y2(n-1)+1.)
      do 12 k=n-1,1,-1
            y2(k)=y2(k)*y2(k+1)+u(k)
   12 continue
      return
      end
C       *************************************************************************
      subroutine splint(xa,ya,y2a,n,x,y)
C       *************************************************************************
      dimension xa(n),ya(n),y2a(n)
      klo=1
      khi=n
    1 continue
      if(khi-klo.gt.1) then
        k=(khi+klo)/2
        if(xa(k).gt.x) then
          khi=k
        else
          klo=k
        endif
      go to 1
      endif
      h=xa(khi)-xa(klo)
      if(h.eq.0.) pause ' Bad xa input'
      a=(xa(khi)-x)/h
      b=(x-xa(klo))/h
      y=a*ya(klo)+b*ya(khi)+
     1  ((a**3-a)*y2a(klo)+(b**3-b)*y2a(khi))*(h*h)/6.
      return
      end
