c  sensit.f:
C      *************************************************************************
C      *                                                                       *
C      *       PROGRAM NAME:     SENSIT                                        *
C      *                                                                       *
C      *       PURPOSE:  Do sensitivity analysis and contribution percentage   *
C      *                 of each input random variable. Also, sort out higher  *
C      *                 contributors for TAVA, and, provide LINEARIZABILITY   *
C      *                 info. Linz results are calculated, too.               *
C      *                                                                       *
C      *       METHOD:   Calculate the spread due to each individual input     *
C      *                 RV with others fixed at their nominal, for the %      *
C      *                 contribution.  Also gives the sensitivity to each RV. *  
C      *                 and cross term effects. LINEARIZABILITY is determined *
C      *                 by comparing partials at min, mean & max.             *
C      *                                                                       *
C      *       CALLS:    SEQU, NDTR, ZZP, BISECT, ROOT, REGION, RANGEN, DZCALC,*
C      *                 POLINT, ZPA, SMINXP1, SXPMAX1, SXLXR1, RINTG1B,       *
C      *                 RINTG1C, RINTG1, MOMENT, QUADFIT, ADD, QSF, sendef    *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B6   B9   B10    *
C      *                               B11                                     *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *       ( For <= 25 RV's. Not tested yet for large number of RV's with  *
C      *         cross term effects )                                          *
C      *                                                                       *
C      *************************************************************************
C
C  Declare interface datafiles & variables:
        character*50 datatmp,datafile,dataout,empfile,denfile,rsltfile
        character*50 varfile,filename(50)
        character*4  nch(5)
        character*10 var(50),id1(50)
        character*39 aaa
        character*19 bbb
        character*4  ccc(30)
cc sabina to fix cross term names--removed
cc        and put back to numbers for names
cc        character cspread*23
cc        character avar*10
cc
        integer      index(50)
        real um(5),cfx(201),epss(3),xval(201),gval(201)
        integer kdata(3)
        real xxr(2)
        common /b1/xm,sgx
        real   xm(50),sgx(50) 
        common /b2/ inta,ep,iy
        integer inta(50),iy(50)
        real   ep(50)
        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b5/fv
        real   fv(201,50)
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        common /b9/ gx
        real   gx(201,50)
        common /b10/ xl,xr
        real   xl(50),xr(50)
        common /b11/ id
        integer id
        common /c1/ nflag,mflag
        integer nflag,mflag
        common /xlimc/ xmax, xmin, x, dzmix
        real   xmax(50), xmin(50), x(50), dzmix
        real cntrb(50),sen(50),spdj(50),xspdj(50)
c       original sensitivity
        real osen(50)
        integer idn(50)
        real zlmax(50),zlmin(50)
c       dimension cntrb2(50,50),spd2(50,50)
        real spd2(50,50),dz(50,50)
        real eps,eps4,s2,y,ye,s,prt
        real ym1,ym2,dzd,dzh,dzl,dzn,dzu,h,hk,hj,s2rt,zsigma,zmean
        real adzn,angh,angl,asgx,delta,deltb
        real dzmin,dzmax,adzmax,spdmax
        real z1,z2,z3,z2s
        real zl,zr,zhistm,zsprd,zsave,zx
        real pl,pmax,pmin,zmin,zmax,sfmax,fmin,fmax,fmm
        integer isprd,itp,kang,mratio,mode,maxspd,in
        integer nrv,njc
        real deny,deltay,spread,db,ub,xa,xn
        real a,aa
        integer i,j,k,ic,ktry,nout1,ln,nout,ityp,ihdl,iflag
c        integer j1,k1 was used for variable names instead of numbers
        integer kopt
c       variables to test format
        character tester*12
        integer   testit
C  RV's density function:
        external zzp,myhandler,dzcalc,ieee_handler
        real zzp,dzcalc
        integer myhandler,ieee_handler
C  3,4,5 sigma cum probabilities:
        data epss/.00135,.000233,.0000317/
C  2.5,1.5,2 sigma cum probabilities:
c       data epss/.00621,.06681,.02275/
C  RV type:
        data nch/'Norm','Unif','Expo','Data','Func'/
        data ccc/'x01 ','x02 ','x03 ','x04 ','x05 ','x06 ','x07 ',
     1   'x08 ','x09 ','x10 ','x11 ','x12 ','x13 ','x14 ','x15 ',
     2   'x16 ','x17 ','x18 ','x19 ','x20 ','x21 ','x22 ','x23 ',
     3   'x24 ','x25 ','x26 ','x27 ','x28 ','x29 ','x30 '/
c 4 sigma
c       gp(a,b,c)=a*(.56422*exp(-(a*(c-b))**2))
        ihdl=ieee_handler('set','common',myhandler)
C       initialize prt
        prt = 0.0
c       initialize s
        s = 0.0
C Initialize flag for numerical difficulty (when more than 2 roots found):
        nflag=0
C For numerical difficulty print-out flag in # sign:
        mflag=0
C Flag to signal almost zero total spread:
        iflag=0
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
cc sabina        l=29
        l = 29
  311   format(a50)
        read(8,*) inta(1)
         close(8)
        if ( nrv.gt.50 ) call exit()
        open(8,file=varfile,status='old')
        rewind(8)
        do 44 i=1,nrv
        read(8,*) var(i)
   44   continue
        close(8)
        open(8,file=empfile,status='old')
        rewind(8)
        read(8,*) (filename(j),j=1,nrv)
        close(8)
c       write(6,*) (filename(j),j=1,nrv)
        open(7,file=datafile,status='old')
        rewind(7)
        open(9,file='tmp.out')
        rewind(9)
c       write(6,*) ' nrv =',nrv
        open(11,file=dataout)
        rewind(11)
C  Write out RV info in new format:
        write(11,*) ' '
        write(11,*) '     RV              Mean(or Xmin)   Sigma(or Xmax)  
     1 Type'
      write(11,*) ' ----------------------------------------------------
     1-----'
      in=7
      read(in,*) kopt
      do 322 j=1,nrv
      read(in,*) iy(j),xm(j),sgx(j),id1(j)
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
   27 format('  x0',i1,' = ',a10,e16.7,e17.7,a7)
  127 format('  x0',i1,' = ',a10,e16.7,e17.7,a7,'(',a10,')')
   31 format('  x',i2,' = ',a10,e16.7,e17.7,a7)
  131 format('  x',i2,' = ',a10,e16.7,e17.7,a7,'(',a10,')')
      write(11,*) ' '
      close(11)
c     sabina   61 continue
c     sabina   62 continue
        eps=epss(kopt)
        aa=kopt+5
c sabina        a=8.0
        a=8.0
c     sabina   63 continue
c       l=29
c       write(6,*) ' l =',l
      close(7)
      open(7,file='tmp.scr')
      rewind(7)
C  Assign #'s of various sizes of sub-intervals:
        nout=l-1
        ln = l - 1
        np=4
        nn=(l-1)*np
        nn1=nn+1
C  Internal adjustment for given RV:
c   sabina reset j
        j = 1
        do 3 j = 1,nrv
C    For Normal Distribution:
            if (iy(j) .eq. 1) then
                xa = .70711/sgx(j)
                ep(j) = .00147 * sgx(j)
C    (no)  internally, use 4 sigma normal distribution:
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
C Create the cum array:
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
         asgx = xmax(j) - xmin(j)
C      read in density info:
        do 7 k=1,nout1
        read(8,*) xval(k),gval(k)
    7 continue
            close(8)
            else
                close(8)
                open(8,file='R000.exit')
                rewind(8)
                write(8,*) ' unknown distribution ! '
                close(8)
c                write(6,*) ' unknown distribution ! '
                stop
            endif
            xl(j) = xmin(j)
            xr(j) = xmax(j)
C  Assign various sizes of sub-intervals:
            dx(j) = asgx / ln
            ddx(j) = asgx / nn
            del(j) = ddx(j) / 2.0
            prt = prt + xm(j)
            s = s + sgx(j)
            y = xmin(j)
C  Create finer density array:
            do 72 k = 1, nn1
                if (iy(j) .eq. 1) then
                     gx(k,j) = xa*(.56422*exp(-(xa*(y-xm(j)))**2))
                elseif (iy(j) .eq. 2) then
                    gx(k,j) = 1.0/(xmax(j)-xmin(j))
                elseif (iy(j) .eq. 3) then
                    ye=y-xmin(j)
                    gx(k,j) = exp(-ye/sgx(j))/sgx(j)
                elseif (iy(j) .le. 5) then
C    linear interpolation:
        if (y .gt. xval(nout1)) y=xval(nout1)
                    call polint(xval,gval,nout1,y,deny,deltay)
                    gx(k,j)=deny
                else
                    open(8,file='R000.exit')
                    rewind(8)
                    write(8,*) ' unknown distribution ! '
                    close(8)
c                    write(6,*) ' unknown distribution ! '
                    stop
                endif
                y = y + ddx(j)
72           continue
            if(iy(j).ge.4) then
C    get the whole array of cum function cfx:
            call qsf(ddx(j),gx(1,j),cfx,nn1)
            do 46 k=1,nn1
C    adjust density to give total cum density to be 1:
            gx(k,j)=1./cfx(nn1)*gx(k,j)
      cfx(k)=cfx(k)/cfx(nn1)
   46 continue
C  Call subroutine moment:
        call moment(xmin(j),ddx(j),nn1,gx(1,j),um,2)
C  to get the mean & sigma:
        xm(j)=um(1)
        sgx(j)=um(2)
            endif
C Save the individual cum density array (except unif distrib) 
c into a 2-dim array:
       do 705 k=1,nn1
            fv(k,j)=cfx(k)
  705 continue
3        continue
        do 15 j=1,nrv
        x(j)=xm(j)
   15   continue
C  Calculate z value at the means':
        call xlim1(z2)
        z2s=z2
        eps4=1.-eps
        s2=0.
        do 2 j=1,nrv
C  Calculate cum density for case '<':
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
C Find the corresponding x(j) from xxr(1) using cum distr:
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
       zlmax(j)=zhistm+.5*spdj(j)
       zlmin(j)=zhistm-.5*spdj(j)
       goto 433
       endif
C  Assign back to mean:
        x(j)=xm(j)
        spdj(j)=zmax-zmin
        zlmax(j)=zmax
        zlmin(j)=zmin
  433 continue
C  Sum of squares of spreads:
        s2=s2+spdj(j)**2
    2   continue
        if (s2 .le. 1.e-12) iflag=1
C     determine the rv with the largest contribution:
        maxspd=0
        spdmax=-1.
        do 123 j=1,nrv
         if (spdmax .lt. spdj(j)) then
           spdmax=spdj(j)
           maxspd=j
         endif
 123    continue
C  Sort out by % contribution:
        do 124, k=1,nrv
        xspdj(k)=spdj(k)
 124    continue
C  Call sorting subroutine:
        call sequ(xspdj,index,nrv)
C  Write out results into appropriate files:
        open(11,file='R000.mux')
        write(11,193) (xm(j),j=1,nrv)
 193        format(20f22.4)
        close(11)
        open(11,file='R000.num')
        write(11,*) (index(j),j=1,nrv)
        close(11)
        open(11,file='R000.max')
        write(11,*) (ccc(index(j)),j=1,nrv)
        close(11)
C  Write out results:
      write(7,*) ' '
      write(7,161)
      write(7,29)
cc  161 format(    '   RV    %Contrb* Sensitivity**   Mean       Delta-
cc     1         Xmin   Distrib  Q#')
      write(7,171)
cc  171 format(    ' --------------------------------------------------
cc     1----------------------------')

  161 format('   RV    %Contrb* Sensitivity**   Mean       Delta-       
     1  Xmin   Distrib  Q#')
  171 format(    ' -----------------------------------------------------
     1-------------------------')
   29 format(45x,'Delta+',9x,'Xmax',6x,'Type')
      write(9,*) ' '
      write(9,161)
      write(9,29)
      write(9,171)
        do 65 j=1,nrv
        x(j)=xm(j)
   65   continue
        do 60 j = 1,nrv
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
C  Partial derivative at xmax(j):
        call xlim1(zr)
        x(j) = x(j) - h
        call xlim1(zl)
        dzh = (zr-zl)/h
          x(j) = xm(j)
C  Partial derivative at mean:
          dzn = dzcalc(h,j)
C  Assign back the mean (different from sensitiv.f):
          x(j) = xm(j)
c
C  Determine the mode for Q# (Linearizability):
          mode = 1
C  by considering absolute value of the partials:
        adzmax=abs(dzl)
        if (abs(dzh) .gt. adzmax) adzmax=abs(dzh)
        if (abs(dzn) .gt. adzmax) adzmax=abs(dzn)
C  If partials are less than 10 degrees:
        if (adzmax .lt. .1763) then
           mode = 2
C   If partials are very very small:
          if (adzmax .lt. 1.e-7) then
                mode = 3
                goto 118
          endif
C  Determine max & min of 3 partials:
          if (dzh .gt. dzl) then
                dzmax = dzh
                dzmin = dzl
          else
                dzmax = dzl
                dzmin = dzh
          endif
c
          if (dzn .gt. dzmax) then
                dzmax = dzn
          elseif (dzn .lt. dzmin) then
                dzmin = dzn
          endif
C  For mode 2, calculate normalized ratio:
          mratio = (dzmax - dzmin)/adzmax*100 + 1
          goto 118
        endif
C compare the difference of the angles against xmean:
          if (dzn*dzh .eq. -1. .or. dzn*dzl .eq. -1.) then
           kang=90
           goto 119
          else
           angl=abs(atan((dzn-dzl)/(1.+dzn*dzl))*180./3.14159265)
           angh=abs(atan((dzn-dzh)/(1.+dzn*dzh))*180./3.14159265)
           kang=angl
           if (angh .gt. angl) kang=angh
          endif
 119    continue
        kang=kang+1
 118    continue
C  The sensitivity:
          sen(j) = dzn
          adzn=abs(dzn)
C  Dummy:
          if(adzn.lt.0.75*abs(dzl).or.adzn.lt.0.75*abs(dzh)) idn(j)=1
C  The contribution percentage:
          if (iflag .eq. 0) then
          cntrb(j) = 100.*spdj(j)**2/s2
           endif
          itp=iy(j)
C  Calculate delta- and delta+ :
          if (iy(j).eq.2.or.iy(j).eq.3) then
          delta=0.5*(xmax(j)-xmin(j))
          deltb=delta
          if (iy(j).eq.3) then
          delta=sgx(j)
          deltb=5.61*delta
          endif
 1911 format(1x,a10,f5.1,1x,   f10.3,f12.4,f14.6,f15.6,2x,a4,2x,i2)
19111 format(1x,a10,f5.1,1x,   f10.3,e12.3,e14.3,e15.3,2x,a4,2x,i2)
 2911 format(1x,a10,' NaN ',1x,f10.3,f12.4,f14.6,f15.6,2x,a4,2x,i2)
12911 format(1x,a10,' NaN ',1x,f10.3,e12.3,e14.3,e15.3,2x,a4,2x,i2)
 1912 format(1x,a10,f5.1,1x,   f10.3,f12.4,f14.6,f15.6,2x,a4,1x,i3,'@')
11912 format(1x,a10,f5.1,1x,   f10.3,e12.3,e14.3,e15.3,2x,a4,1x,i3,'@')
 2912 format(1x,a10,' NaN ',1x,f10.3,f12.4,f14.6,f15.6,2x,a4,1x,i3,'@')
12912 format(1x,a10,' NaN ',1x,f10.3,e12.3,e14.3,e15.3,2x,a4,1x,i3,'@')
 1913 format(1x,a10,f5.1,1x,   f10.3,f12.4,f14.6,f15.6,2x,a4,3x,'@@')
11913 format(1x,a10,f5.1,1x,   f10.3,e12.3,e14.3,e15.3,2x,a4,3x,'@@')
 2913 format(1x,a10,' NaN ',1x,f10.3,f12.4,f14.6,f15.6,2x,a4,3x,'@@')
12913 format(1x,a10,' NaN ',1x,f10.3,e12.3,e14.3,e15.3,2x,a4,3x,'@@')
  192 format(39x,f14.6,f15.6)
 1192 format(39x,e14.3,e15.3)
          elseif (iy(j).eq.1) then
          xmin(j)=xm(j)-0.5*aa*sgx(j)
          xmax(j)=xm(j)+0.5*aa*sgx(j)
          delta=0.5*(xmax(j)-xmin(j))
          deltb=delta
          else
          delta=xm(j)-xmin(j)
          deltb=xmax(j)-xm(j)
          endif
C  Redo sensitivity, saving the original calculation in osen
      osen(j)   = sen(j)
      sen(j) = sendef( sen(j), delta, deltb )
c  test format of mean
      write(tester, 1910) xm(j)
      testit = 0
      if (tester(1:1) .eq. '*') then
          testit = 1   
      endif
 1910 format (f12.4)
      if (mode .eq. 1) then
        if (iflag .eq. 0) then
           if (testit .eq. 0) then
      write(7,1911) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),kang
      write(9,1911) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),kang
           else
      write(7,19111) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),kang
      write(9,19111) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),kang
          endif
        else
          if (testit .eq. 0) then
      write(7,2911) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),kang
      write(9,2911) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),kang
          else
      write(7,12911) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),kang
      write(9,12911) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),kang
         endif
        endif
      elseif (mode .eq. 2) then
        if (iflag .eq. 0) then
          if (testit .eq. 0) then
      write(7,1912) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),mratio
      write(9,1912) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),mratio
        else
      write(7,11912) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),mratio
      write(9,11912) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),mratio
         endif
        else
          if (testit .eq. 0) then
      write(7,2912) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),mratio
      write(9,2912) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),mratio
        else
      write(7,12912) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),mratio
      write(9,12912) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp),mratio
         endif
        endif
      else
        if (iflag .eq. 0) then
         if (testit .eq. 0) then

      write(7,1913) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp)
      write(9,1913) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp)
        else
      write(7,11913) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp)
      write(9,11913) var(j),cntrb(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp)
        endif
        else
        if (testit .eq. 0) then
      write(7,2913) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp)
      write(9,2913) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp)
       else
      write(7,12913) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp)
      write(9,12913) var(j),sen(j),xm(j),delta,
     1             xmin(j),nch(itp)
       endif
        endif
      endif
          if (testit .eq. 0) then
      write(7,192) deltb,xmax(j)
      write(9,192) deltb,xmax(j)
          else
      write(7,1192) deltb,xmax(j)
      write(9,1192) deltb,xmax(j)
          endif
60        continue
      open(11,file='R000.cntrb')
      write(11,*) (cntrb(j),j=1,nrv)
      close(11)
      write(7,171)
      write(9,171)
   22 format(' * "%Contrb" here is a MORE accurate reflection of the con
     1tribution from each input RV to the ')
   23 format('   Variability of z than from existing tools (Training mat
     1erial covers this). ')
   25 format(' ** Sensitivity IS the sensitivity coef. at mean(Xn) x (Sp
     1read of Xn)/6.')
 1027 format(' # Q is a PARTIAL measure of linearizability wrt the indic
     1ated RV:')
 1127 format('   Need ALSO to examine weight of CROSSED TERMS to assess 
     1linearizability.')
 1028 format('   Let Ri = Max absolute value of slope angles at min, mea
     1n, & max of xi. Then:')
 1029 format('     If only a number appears, it means Ri is equal to or 
     1greater than 10 degrees')
 1030 format('     and the slope angles at min & max differ from that at
     1 the mean by less than')
 1031 format('     Q degrees.')
 1032 format('     If @ follows a number, it means Ri is less than 10 de
     1grees,')
 1033 format('     and the 3 slope angles, normalized wrt Ri, differ by 
     1less than Q percent.')
 1034 format('     @@ means all three slopes are less than 1.0E-7.')
   92 format(a38,4x,a10,2x,a19)
   93 format('    contributes to the variability spread of z,then')
   83 format('    Also, a ROUGH estimate of the TOTAL spread is',2x,
     1       g15.6)
   84 format(a22,g15.6)
   94 format(a16,g15.6,a16,g15.6)
c sabina      aaa='    If all RVs are kept at nominal and'
c sabina      bbb='is the only RV that'
      do 1999 j=1, nrv
C (ignore) Restore normal distrib'n with 8 sigma for further calculation:
        if (iy(j) .eq. 1) then
          xmin(j)=xm(j)-0.5*a*sgx(j)
          xmax(j)=xm(j)+0.5*a*sgx(j)
        endif
      x(j)=xm(j)
 1999 continue
C assign zmean for Linz: (ignore)
        call xlim1(zmean)
C calculate sigma(z),zmax,zmin using the original sensitivity calculated value:
        zsigma=0.
        do 1016 j=1,nrv
        zsigma=zsigma+osen(j)*osen(j)*sgx(j)*sgx(j)
 1016   continue
        zsigma=sqrt(zsigma)
        zmax = zmean+3.*zsigma
        zmin = zmean-3.*zsigma
C set square root of s2 to be compared:
        s2rt=sqrt(s2)
C Flag to print spreads:
        isprd=0
C Calculate mixed spreads:
C Set l be 11 for saving computing time:
cc sabina        l=11
        if (nrv .gt. 1) then
        write(7,*) ' '
        write(9,*) ' '
        do 234 j=2,nrv
          hj=0.5*sgx(j)
        do 225 k=1,j-1
          hk=0.5*sgx(k)
          x(j)=xm(j)+hj
C  dz/dxk at xm(j)+hj:
          dzu=dzcalc(hk,k)
          x(j)=xm(j)-hj
C  dz/dxk at xm(j)-hj:
          dzd=dzcalc(hk,k)
C  Mixed partial wrt (k,j):
          dz(k,j)=(dzu-dzd)/2./hj
         if (dz(k,j) .ne. 0.) then
          dzmix=dz(k,j)
          xmin(k)=xmin(k)-xm(k)
          xmax(k)=xmax(k)-xm(k)
          xmin(j)=xmin(j)-xm(j)
          xmax(j)=xmax(j)-xm(j)
          ym1=xm(k)
          ym2=xm(j)
          xm(k)=0.
          xm(j)=0.
          call getspd(k,j,spd2(k,j))
C For numerical difficulty case:
       if (nflag .eq. 1) then
C Use Monte Carlo to calculate spread:
        open(10,file='simul.dat')
        rewind(10)
       ktry=20000
       call itime(kdata)
      ic=kdata(3)+60*(kdata(2)+60*kdata(1))
C Create random selections:
      do 155 lll=1,ktry
C First create a random number:
      call mrand(xxr,2,ic)
C Find corresponding x(k) from xxr(1) using its cum distr:
        if(iy(k).eq.2) then
C then, for unif distrib, select an x value:
        x(k)=xmin(k)+xxr(1)*(xmax(k)-xmin(k))
        else
C for other type of distrib:
        call one(k,xmin,ddx,xxr(1),nn1,x)
        endif
C Find corresponding x(j) from xxr(2) using its cum distr:
        if(iy(j).eq.2) then
C then, for unif distrib, select an x value:
        x(j)=xmin(j)+xxr(2)*(xmax(j)-xmin(j))
        else
C for other type of distrib:
        call one(j,xmin,ddx,xxr(2),nn1,x)
        endif
C Calculate the corresponding z value:
        zsave=dzmix*x(k)*x(j)
C Write the simulated z values to a data file:
        write(10,*) zsave
  155 continue
        close(10)
C To transform simulated data into appropriate histogram:
       call rdhist()
C Calculate spread from the histogram:
       call histspd(zhistm,zsprd)
C Reset flag:
         nflag=0
C Set up the mix spread:
         spd2(k,j)=zsprd
       endif
         if (spd2(k,j) .ge. .08*s2rt) isprd=1
          xm(k)=ym1
          xm(j)=ym2
          xmin(k)=xmin(k)+xm(k)
          xmax(k)=xmax(k)+xm(k)
          xmin(j)=xmin(j)+xm(j)
          xmax(j)=xmax(j)+xm(j)
         else
          spd2(k,j)=0.
         endif
        x(k)=xm(k)
  225    continue
        x(j)=xm(j)
  234    continue
C IF Significant Crossed Term exists, then write out spreads:
        If (isprd .eq. 1) then
C Write out SINGLE factor spread:
      write(7,*) '                   Spreads due to SINGLE Factors'
      write(7,*) '           ------------------------------------------'
      write(9,*) '                   Spreads due to SINGLE Factors'
      write(9,*) '           ------------------------------------------'
        do 233 k=1,nrv
         x(k)=xm(k)
c sabina        write(7,332) k,spdj(k)
         write(7,332) var(k),spdj(k)
c sabina        write(9,332) k,spdj(k)
         write(9,332) var(k),spdj(k)
  233    continue
c sabina  332   format  ('                     ',i2,'      ',e17.3)
  332 format  ('                  ',a10,'      ',e17.3)
      write(7,*) ' '
      write(9,*) ' '
C Write out cross terms' spread:
      write(7,*) '              Spreads due to CROSSED TERMS of Factors'
      write(7,*) '                 (showing only significant terms)'
      write(7,*) '           ------------------------------------------'
      write(7,*) '                 Factors             Spread'
      write(7,*) '           ------------------------------------------'
      write(9,*) '              Spreads due to CROSSED TERMS of Factors'
      write(9,*) '                 (showing only significant terms)'
      write(9,*) '           ------------------------------------------'
      write(9,*) '                 Factors             Spread'
      write(9,*) '           ------------------------------------------'
        do 244 k=1, nrv-1
        do 255 j=k+1, nrv
         if (spd2(k,j) .ge. .08*s2rt) then
c          for variable names instead of numbers
           write(7,266) k,j,spd2(k,j)
c          one factor to avar
c           write(avar,651) var(k)                
c  651      format(a10)
c           do 652 j1 = 1, 23
c          all blanks for cspread
c              cspread(j1:j1) = ' '
c  652      continue
c
c 6511      format(a23)
c           k1 = 2
c           cspread(1:1) = '('
c          copy first factor to cspread
c           do 653 j1 = 1, 10
c              if (avar(j1:j1) .ne. ' ') then
c                cspread(k1:k1) = avar(j1:j1)
c                k1 = k1 + 1
c              endif
c  653      continue
c           cspread(k1:k1) = ','
c           k1=k1+1
c           write(avar,651) var(j)                
c          copy second factor to cspread
c           do 654 j1 = 1, 10
c              if (avar(j1:j1) .ne. ' ') then
c                cspread(k1:k1) = avar(j1:j1)
c                k1 = k1 + 1
c              endif
c  654      continue
c          cspread(k1:k1) = ')'
c          write(7,266) cspread,spd2(k,j)
c         for variable numbers instead of names
          write(9,266) k,j,spd2(k,j)
c         for variable names instead of numbers
c          write(9,266) cspread,spd2(k,j)
           endif
  255    continue
  244    continue
266   format ('                  (',i2,',',i2,' )',6x,e14.3)
c266   format ('             ',a23,2x,e12.3)

        else
      write(7,*) ' '
      write(7,*) '           -------------------------------------------
     1--'
      write(7,*) ' '
      write(7,*) '             Spreads due to CROSSED TERMS of Factors:'
      write(7,*) ' '
      write(7,*) '                    None that are significant'
      write(7,*) ' '
      write(7,*) '           -------------------------------------------
     1--'
      write(9,*) '           -------------------------------------------
     1--'
      write(9,*) ' '
      write(9,*) '             Spreads due to CROSSED TERMS of Factors:'
      write(9,*) ' '
      write(9,*) '                    None that are significant'
      write(9,*) ' '
      write(9,*) '           -------------------------------------------
     1--'
        endif
        endif
      write(7,*) ' '
      write(7,171)
      write(9,*) ' '
      write(9,171)
      write(9,*) ' '
      write(9,22)
      write(9,23)
C sabina      write(9,24)
      write(9,*) ' '
      write(9,25)
      write(9,*) ' '
      write(7,*) ' '
      write(9,1027)
      write(7,1027)
      write(9,*) ' '
      write(7,*) ' '
      write(9,1028)
      write(7,1028)
      write(9,*) ' '
      write(7,*) ' '
      write(9,1029)
      write(7,1029)
      write(9,1030)
      write(7,1030)
      write(9,1031)
      write(7,1031)
      write(9,*) ' '
      write(7,*) ' '
      write(9,1032)
      write(7,1032)
      write(9,1033)
      write(7,1033)
      write(9,*) ' '
      write(7,*) ' '
      write(9,1034)
      write(7,1034)
      write(9,*) ' '
      write(7,*) ' '
      write(9,1127)
c sabina      write(9,1128)
      write(7,1127)
c sabina      write(7,1128)
c     write(9,*) ' '
c     write(9,*) ' '
c      write(9,*) '******************************************************
c     1************************'
c      write(7,*) ' '
c      write(7,*) '******************************************************
c     1************************'
c      write(7,*) ' '
c      write(9,*) ' '
c sabina      write(9,92) aaa,var(maxspd),bbb
c     write(9,93)
c     write(9,94) '          zmin =',zlmin(maxspd),
c    1            '          zmax =',zlmax(maxspd)
c     write(9,84) '          Var.spread =',zlmax(maxspd)-zlmin(maxspd)
c     write(9,*) ' '
c     write(9,83) sqrt(s2)
c      write(9,*) ' '
c      write(9,95)
c      write(9,96)
c      write(9,97)
      write(9,*) ' '
      write(9,*) '******************************************************
     1************************'
c sabina      write(7,92) aaa,var(maxspd),bbb
c      write(7,93)
c      write(7,94) '          zmin =',zlmin(maxspd),
c     1            '          zmax =',zlmax(maxspd)
c      write(7,84) '          Var.spread =',zlmax(maxspd)-zlmin(maxspd)
c      write(7,*) ' '
c      write(7,83) sqrt(s2)
c      write(7,*) ' '
c      write(7,95)
c      write(7,96)
c      write(7,97)
      write(7,*) ' '
      write(7,*) '******************************************************
     1************************'
      write(9,*) ' '
      write(9,*) 'If we assume that the problem is approximately lineari
     1zable, and if inputs are all Normal, then the resulting distributi
     2ion is approximately Normal with'
      write(9,*) ' '
      write(9,1113) zmean,zsigma,zmin,zmax,zmax-zmin
 1113 format(' mean = ',g13.6,';   sigma = ',g13.6,';   zmin = ',
     1g13.6,';   zmax = ',g13.6,';   Spread = ',g13.6 )
      write(9,*) ' '
      write(9,*) '******************************************************
     1************************'
      if (mflag .eq. 1) then
       write(9,*) ' #'
      endif
      write(9,*) ' '
      write(7,*) ' '
      write(7,*) 'If we assume that the problem is approximately lineari
     1zable, and if inputs are all Normal, then the resulting distributi
     2ion is approximately Normal with'
      write(7,*) ' '
      write(7,1113) zmean,zsigma,zmin,zmax,zmax-zmin
      write(7,*) ' '
      write(7,*) '******************************************************
     1************************'
      if (mflag .eq. 1) then
       write(7,*) ' #'
      endif
        close(9)
        close(7)
        stop
        end
c **************
C
        subroutine sequ(xn,nn,nrv)
C     *************************************************************************
C     *                                                                       *
C     *       SUBROUTINE NAME:        SEQU                                    *
C     *                                                                       *
C     *       PURPOSE:  Sequence an array together with the indices in order  *
C     *                  of large to small.                                   *
C     *                                                                       *
C     *       METHOD:   Compare the pre-ordered segment with its following    *
C     *                  element and re-arrange the order if necessary.       *
C     *                                                                       *
C     *       CALLED BY:      MAIN PROGRAM                                    *
C     *                                                                       *
C     *       CALLS SUBROUTINES:              (NONE)                          *
C     *                                                                       *
C     *       CALLING SEQUENCE:                                               *
C     *                                                                       *
C     *          CALL SEQU (xspdj,index,nrv)                                  *
C     *                                                                       *
C     *       ARGUMENTS:                                                      *
C     *                                                                       *
C     *          INPUT:       XN   - the original array                       *
C     *                       NRV  - # of elements                            *
C     *                                                                       *
C     *          OUTPUT:      XN   - the oredered array                       *
C     *                       NN   - the corresponding index array            *
C     *                                                                       *
C     *                                                                       *
C     *       LABELED COMMON BLOCKS:          (NONE)                          *
C     *                                                                       *
C     *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C     *                                                                       *
C     *                                                                       *
C     *                                                                       *
C     *************************************************************************
C************interface****************
      real    xn(1)
      integer nn(1)
      integer nrv
C************************************* 
      integer i,j,k,jk,jk1
      real    xi,xj
C  initialize the index array
      do 1 i=1,nrv
      nn(i)=i
    1 continue
      do 100 i=2,nrv
C  compare pre-ordered segment with its following element:
      xi=xn(i)
      do 200 j=1,i-1
      xj=xn(j)
C  go to iteration if order remains
      if(xj.ge.xi) go to 200
C  otherwise, rearrange order with the element:
      jk=i
      do 300 k=j,i-1
      jk=jk-1
      jk1=jk+1
C    move one step to the right and adjust the index:
      xn(jk1)=xn(jk)
      nn(jk1)=nn(jk)
  300 continue
C    set the element and corresponding index to proper places:
      xn(j)=xi
      nn(j)=i
      go to 100
  200 continue
  100 continue
      return
      end
c **************
C
        SUBROUTINE NDTR(X,P,D)
C      *************************************************************************
C      *                                                                       *
C      *        SUBROUTINE NAME:        NDTR                                   *
C      *                                                                       *
C      *        PURPOSE:  Subroutine NDTR returns the cumulative probability P *
C      *                 and the probabilty density D at the point X for the   *
C      *                 standardized normal distribution                      *
C      *                                                                       *
C      *        METHOD:   Use the known formulae for the calculation           *
C      *                                                                       *
C      *        CALLED BY:          ZZP                                        *
C      *                                                                       *
C      *        CALLS SUBROUTINES:              (NONE)                         *
C      *                                                                       *
C      *        CALLING SEQUENCE:                                              *
C      *                                                                       *
C      *           CALL NDTR (ub,pb,db)                                        *
C      *           CALL NDTR (ua,pa,da)                                        *
C      *                                                                       *
C      *        ARGUMENTS:                                                     *
C      *                                                                       *
C      *           INPUT:        X   - the designated point                    *
C      *                                                                       *
C      *           OUTPUT:      P   - the cumulative probability at X          *
C      *                        D   - the probability density at X             *
C      *                                                                       *
C      *        LABELED COMMON BLOCKS:          (NONE)                         *
C      *                                                                       *
C      *        UNLABELED COMMON BLOCKS:        (NONE)                         *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C***************interface*****************
       real X,P,D
C*****************************************
       real AX,T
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
c**********************************************
C
        real function zzp(v,n)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     ZZP                                          *
C      *                                                                       *
C      *       PURPOSE:  Calculate the cumulative probabilty Pr{z<v} w.r.t. the*
C      *                 random variable x(n) only, other variables are fixed, *
C      *                 while id=1, i.e., treating the case '<'. For the case *
C      *                 '>' (id=-1), it calculates Pr{z>v}                    *
C      *                                                                       *
C      *       METHOD:   Integrate the density function of x(n) over related   *
C      *                 interval(s).                                          *
C      *                                                                       *
C      *       CALLED BY:              Main Program                            *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      XLIM1   REGION   NDTR                   *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        ZPA                                     *
C      *                                                                       *
C      *       CALLING SEQUENCE:       ZZP (z2,j)                              *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       V   - the designated point                      *
C      *                       N   - the random variable                       *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B10              *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C***************interface***********
        real    v
        integer n
C*************************************
        common /xlimc/ xmax, xmin, x, dzmix
        real   xmax(50), xmin(50), x(50), dzmix
        common /b1/xm,sgx
        real   xm(50),sgx(50)
        common /b2/i,ep,ix
        integer i(50),ix(50)
        real   ep(50)
        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b10/ xl,xr
        real   xl(50),xr(50)
        common /c1/nflag,mflag
        integer nflag,mflag
        real phi(201),xt(201)

        real pa,pb,da,db,dx,ua,ub
        real xts
        integer ii

        external zpa
        real zpa

C  sabina change to finer dx      orig: dx=(xmax(n)-xmin(n))/(l-1)
         dx=(xmax(n)-xmin(n))/(l-1)
c        dx=(xmax(n)-xmin(n))/((l-1)*2)
C determine the z-values, represented by the array phi, on the endpoints of the 
C subintervals with width dx, represented through the array xt.
C   sabina change to finer integration   orig:   do 10 ii=1,l
       do 10 ii=1,l
c         l=2*l-1
c        do 10 ii=1,l
        xts=xmin(n)+(ii-1)*dx
C    varying only x(n) along the endpoints
        x(n)=xts
        xt(ii)=xts
C    call the user fuction to calculate phi(ii)
        call xlim1(phi(ii))
   10   continue
C assign mean back to x(n)
        x(n)=xm(n)
C determine the number of the allowable interval(s) and the endpoints
        call region(l,xt,phi,v,i(1),xl(1),xr(1))
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
c     write(6,*) 'n, i(1) : ', n, i(1)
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
C          exponential distribution:
              elseif (ix(n) .eq. 3) then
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
c                write(6,'(a )')' unknown distr for X1 '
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
C          exponential distribution:
              elseif (ix(n) .eq. 3) then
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
c                write(6,'(a )')' unknown distr for X1 '
                stop
              endif
            endif
        endif
        return
        end
C *************************
C
        subroutine bisect(denfn,n,eps4,zmin,zm,zl,fl,zmm)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        BISECT                                  *
C      *                                                                       *
C      *       PURPOSE:  Find appropriate minimum or maximum for z with respect*
C      *                 to the random variable x(n) and a reference point zmm,*
C      *                 starting from a roughly chosen range between zmin and *
C      *                 zm.                                                   *
C      *                  It also provides the cumulative probability by using *
C      *                 the given function denfn.                             *
C      *                                                                       *
C      *       METHOD:   Through iteration and comparison                      *
C      *                                                                       *
C      *       CALLED BY:              MAIN PROGRAM                            *
C      *                                                                       *
C      *       CALLS SUBROUTINES:              (NONE)                          *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL BISECT (ZZP,J,EPS,Z1,Z2,ZMIN,PMIN,Z2S)                  *
C      *          CALL BISECT (ZZP,J,EPS,Z2,Z3,ZMAX,PMAX,Z2S)                  *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       DENFN  - the density function                   *
C      *                         N      - the random variable                  *
C      *                        EPS4   - the target cumulative probability     *
C      *                        ZMIN   - the starting left-endpoint            *
C      *                        ZMM    - the reference point to be compared    *
C      *                                                                       *
C      *          OUTPUT:      ZL     - the point determined                   *
C      *                       FL     - the cumulative probability             *   
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:        B11                               *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C***************interface*********************
      integer n
      real eps4,zmin,zm,zl,fl,zmm
C*********************************************
      common /b11/ id
      integer id
      common /c1/ nflag,mflag
      integer nflag,mflag

      real eps,test,del1,z1,z2,del
      integer ic,iter

      external denfn
      real denfn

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
      test=del/del1
      if(test.gt.0.) then
C    for the case '>':
       if(id.lt.0) then
C      adjust the interval accordingly:
        if(del.lt.0.) then
c  modification due to the case when z1 negative:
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
      if (abs(zl-z2) .lt. 0.00001*zl) go to 10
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
C
        subroutine root(x2,x1,phi2,phi1,phi0,xt)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        ROOT                                    *
C      *                                                                       *
C      *       PURPOSE:  Find the root x for the linear equation y=a+bx formed *
C      *                  from two given points in a plane.                    *
C      *                                                                       *
C      *       METHOD:   Solving the linear equation                           *
C      *                                                                       *
C      *       CALLED BY:      REGION                                          *
C      *                                                                       *
C      *       CALLS SUBROUTINES:              (NONE)                          *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL ROOT (x2,x1,phi2,phi1,phi0,xt)                          *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       X2    - x coordinate of a given point           *
C      *                        X1    - x coordinate of another given point    *
C      *                        PHI2  - y coordinate of the first point        *
C      *                        PHI1  - y coordinate of the second point       *
C      *                        PHI0  - an arbitrary given y coordinate        *
C      *                                                                       *
C      *          OUTPUT:      XT    - the x coordinate corresponding to PHI0  *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:          (NONE)                          *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
c*******interface****************
      real x2,x1,phi2,phi1,phi0,xt
c********************************
      real a,b,dx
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
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        REGION                                  *
C      *                                                                       *
C      *       PURPOSE:  Find at most two intervals within [xmin,xmax] for     *
C      *                  distribution integration:                            *
C      *                    if i=1, one interval is determined: [xll,xrr]      *
C      *                    if i=2, two intervals are found:                   *
C      *                        [xmin,xll] and [xrr,xmax]                      *
C      *                 It will cause exit from the program while other types *
C      *                 are found.                                            *
C      *                                                                       *
C      *       METHOD:   Use the data points (x,phi)'s to determine the region *
C      *                 below phi0.                                           *
C      *                                                                       *
C      *       CALLED BY:              ZZP                                     *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      ROOT                                    *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL REGION (L,XT,PHI,V,I(1),XL(1),XR(1))                    * 
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       KK     - # of data points                       *
C      *                       X,PHI  - data points (in pairs)                 *
C      *                        PHI0   - constraint constant                   *
C      *                                                                       *
C      *          OUTPUT:      I      - # of intervals determined              *
C      *                        XLL    - first endpoint determined             *
C      *                        XRR    - second endpoint determined            *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:        B11                               *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C********************interface******************
        integer kk
        real x(1)
        real phi(1)
        real phi0
        integer i
        real xll,xrr
C************************************************  

        common /c1/ nflag,mflag
        integer nflag,mflag

        real sgn
c    kk = # of data points
c    x,phi = data points ( total # of pair = kk )
c    phi0 = constraint constant
c    i = # of region found with phi value <=(>=) phi0 if id=1(-1)
c       (i <= 2 allowable)
c    xl,xr = starting x and ending x of region with phi <= phi0
c            ( total # of pair = i )
c    i = 0, no region been found with phi value = phi0
      common /b11/ id
      integer id
      real xl(50),xr(50)
      real x1,x2,xt
      integer k,iq,ilr
      real phi0s,phi1,phi2
      
C # of allowable intervals found
      i=0
C # of roots(interval endpoinds) found
      ilr = 0
      phi0s=id*phi0
      phi1=id*phi(1)
c iq=2, phi values > phi0s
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
         nflag=1
         mflag=1
      endif
      return
      end
C ***************
C
        subroutine rangen(j,zmin,zmax)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:               RANGEN                           *
C      *                                                                       *
C      *       PURPOSE:  Find zmin and zmax with respect to the random variable*
C      *                  x(j) varying among xmin(j)+kdx(j), k=0,1,...,6, where*
C      *                  dx(j)=(xmaz(j)-xmin(j))/6.                           *
C      *                                                                       *
C      *       METHOD:   Straightforward comparison through calling xlim1 on   *
C      *                  the 7 endpoinds.                                     *
C      *                                                                       *
C      *       CALLED BY:              Main Program                            *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL RANGEN (j,z1,z3)                                        *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       J     - the related random variable             *
C      *                                                                       *
C      *          OUTPUT:      ZMIN  - the minimum of z                        *
C      *                       ZMAX  - the maximum of z                        *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:         XLIMC   B1   B2                  *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C****************interface***********************
        integer j
        real    zmin,zmax
c************************************************
        common /xlimc/ xxmax, xxmin, x, dzmix
        real   xxmax(50), xxmin(50), x(50), dzmix
        common /b1/xm,sgx
        real   xm(50),sgx(50)
        common /b2/inta,ep,id
        integer inta(50),id(50)
        real   ep(50),zx,dx,xmin,xmax
        integer k
          xmin=xxmin(j)
          xmax=xxmax(j)
            dx = (xmax-xmin)/6.
            zmin = 1.e08
            zmax = -1.e08
C start at xmin(j)
            x(j) = xmin
            do 48 k = 1,7
              call xlim1(zx)
              if (zx .lt. zmin) zmin=zx
              if (zx .gt. zmax) zmax=zx
C increment with dx
              x(j) = x(j) + dx
48            continue
C assign mean back to x(j)
            x(j) = xm(j)
        return
        end
c  function subroutine to compute partial at x
C *************************
        real function dzcalc(h,j)
C       *************************************************************************
C       *                                                                       *
C       *       FUNCTION NAME:     DZCALC                                       *
C       *                                                                       *
C       *       PURPOSE:  Calculate the partial derivative of z with respect to *
C       *                 the random variable x(j) at the mean vector Xmean, as *
C       *		  the sensitivity coefficient.                                  *
C       *                                                                       *
C       *       METHOD:   For a chosen distance h from xm(j), calculate z at    *
C       * 		  xm(j)+h and xm(j)-h. Then dz is defined to be the             *
C       *                 difference divided by 2h, h is normally set as 0.1 of *
C       *		  sigma(j).                                                     *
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
C       *			J    - the related random variable                          *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  XLIMC                                   *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
        common/xlimc/xmax(50),xmin(50),x(50),dzmix
c       eps = 1.e-06
c       dz0 = 1.e08
c       write(6,*) ' h = ',h
        y = x(j)
        x(j) = y + h
C find z-value at the x(j)+h with other variables fixed at their mean
        call xlim1(zr)
        x(j) = y - h
C find z-value at the x(j)-h with other variables fixed at their mean
        call xlim1(zl)
C numerical differentiation
        dzcalc = (zr-zl)/h/2.
        x(j)=y
        return
        end
c  subroutine polint to do  n-1 polinomial interpolation
C
        SUBROUTINE POLINT(XA,YA,N,X,Y,DY)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        POLINT                                  *
C      *                                                                       *
C      *       PURPOSE:  Use linear interpolation and given data arrays xa,ya  *
C      *                  to determine the value y corresponding to a given x. *
C      *                  Array xa is assumed to be ordered and if x falls     *
C      *                  outside the range of xa, 0 will be assigned to y.    *
C      *                                                                       *
C      *       METHOD:   Linear interpolation                                  *
C      *                                                                       *
C      *       CALLED BY:      MAIN PROGRAM                                    *
C      *                                                                       *
C      *       CALLS SUBROUTINES:              (NONE)                          *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL POLINT (xval,gval,nout1,y,deny,deltay)                  *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       XA   - the ordered array                        *
C      *                        YA   - the corresponding y-value array         *
C      *                        N    - the # of elements in arrays xa, ya      *
C      *                        X    - the given point                         *
C      *                                                                       *
C      *          OUTPUT:      Y    - the interpolated corresponding y-value   *
C      *                                                                       *
C      *           DUMMY:        DY                                            *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:          (NONE)                          *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C***********interface*******************
        real XA(1),YA(1)
        integer N
        real X,Y,DY
C***************************************
        integer i,ns
        if (x .lt. xa(1) .or. x .gt. xa(n)) then
C assign 0 to y if x lies outside the range of xa
          y = 0.0
        else
          i = 1
5          if (x .le. xa(i)) then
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
c  subroutine for njc = 1, distr. code = 4
C *************************
        real function zpa(i,n)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     ZPA                                          *
C      *                                                                       *
C      *       PURPOSE:  Calculate the cumulative probabilty of the random     *
C      *                 variable x(n) over allowable interval(s) (one or two),*
C      *                  while the random variable is empirical.              *
C      *                                                                       *
C      *       METHOD:   Use the induced density function values to integrate  *
C      *                 numerically over the interval(s) by linear inter-     *
C      *                  polation.                                            *
C      *                                                                       *
C      *       CALLED BY:              ZZP                                     *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        SMINXP1   SXPMAX1   SXLXR1              *
C      *                                                                       *
C      *       CALLING SEQUENCE:       ZPA (I,N)                               *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       I   - the # of integration/failure intervals.   *
C      *                       N   - the random variable                       *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B2   B10                        *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C*******************interface******************
        integer i,n
C**********************************************
        common /xlimc/ xmax, xmin, x, dzmix
        real   xmax(50), xmin(50), x(50), dzmix
        common /b2/ii,ep,ix
        integer ii(50),ix(50)
        real   ep(50)
        common /b10/ xxl,xxr
        real   xxl(50),xxr(50)
        real xl,xr,z1,z2
        external sminxp1,sxpmax1,sxlxr1
        real  sminxp1,sxpmax1,sxlxr1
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
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     SMINXP1                                      *
C      *                                                                       *
C      *       PURPOSE:  Calculate the total probability of the random variable*
C      *                   x(n) from xmin(n) to the given point xp.            *
C      *                                                                       *
C      *       METHOD:   Properly determine the interval for numerical         *
C      *                   integration of the density function, and, then      *
C      *                   call RINTG1 for integration.                        * 
C      *                                                                       *
C      *       CALLED BY:              ZPA                                     *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        RINTG1                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       SMINXP1(xr,n)                           *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       XP  - the designated point                      *
C      *                       N   - the random variable index                 *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B6   B9               *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
        real xp
        integer n
c*********************************************
        common /xlimc/ xmax, xmin, x, dzmix
        real   xmax(50), xmin(50), x(50), dzmix
        common /b2/i,ep,ix
        integer i(50),ix(50)
        real   ep(50)
        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        common /b9/ gx
        real   gx(201,50)
        real   dt
        integer nnp
        external rintg1
        real     rintg1
c        dimension gh(201)
C adjust xp to make integration over well-defined region
        if (xp .ge. xmax(n)) xp = xmax(n) - ep(n)
        dt = xp - xmin(n)
        nnp = dt / ddx(n) + 1
C numerical integration
         sminxp1 =  rintg1(n,nnp,dt,gx(1,n))
c      write(6,*) ' gx1 = ', (gx(k,1),k=1,l)
c      write(6,*) ' gx2 = ', (gx(k,2),k=1,l)
c      write(6,*) ' n,nnp,dt,sminxp1 = ',n,nnp,dt,sminxp1
        return
        end
c  ***********
        real function sxpmax1(xp,n)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     SXPMAX1                                      *
C      *                                                                       *
C      *       PURPOSE:  Calculate the total probability of the random variable*
C      *                 x(n) from the given point xp to xmax(n).              *
C      *                                                                       *
C      *       METHOD:   Properly determine the interval for numerical inte-   *
C      *                 gration of the density function, and, then call       *
C      *                 RINTG1B for integration.                              *
C      *                                                                       *
C      *       CALLED BY:              ZPA                                     *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        RINTG1B                                 *
C      *                                                                       *
C      *       CALLING SEQUENCE:       SXPMAX1(xl,n)                           *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       XP  - the designated point                      *
C      *                       N   - the random variable                       *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B6   B9               *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
        real xp
        integer n
c*********************************************
        common /xlimc/ xmax, xmin, x, dzmix
        real   xmax(50), xmin(50), x(50), dzmix
        common /b2/i,ep,ix
        integer i(50),ix(50)
        real   ep(50)
        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        common /b9/ gx
        real   gx(201,50)
        integer nnp
        real dtp,dt
        external rintg1b
        real     rintg1b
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
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     SXLXR1                                       *
C      *                                                                       *
C      *       PURPOSE:  Calculate the total probability of the random variable*
C      *                 x(n) from xl to xr.                                   *
C      *                                                                       *
C      *       METHOD:   Properly determine the interval for numerical inte-   *
C      *                 gration of the density function, and, then call       *
C      *                 RINTG1C for integration.                              *
C      *                                                                       *
C      *       CALLED BY:              ZPA                                     *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        RINTG1C                                 *
C      *                                                                       *
C      *       CALLING SEQUENCE:       SXLXR1(n)                               *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       N        -  the random variable index           *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B6   B8   B9   B10              *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
        integer n
c*********************************************

        common /xlimc/ xmax, xmin, x, dzmix
        real   xmax(50), xmin(50), x(50), dzmix
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        common /b8/ nnpl,nnplp,nnpr,nnprp,exl,exr
        integer nnpl,nnplp,nnpr,nnprp
        real    exl,exr
        common /b9/ gx
        real   gx(201,50)
        common /b10/ xl,xr
        real   xl(50),xr(50)
        real   s1,sl,sr,dtl,dtr
        external rintg1c
        real     rintg1c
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
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     RINTG1B                                      *
C      *                                                                       *
C      *       PURPOSE:  Integrate the function gh from xp to xmax(m)            *
C      *                 with width dt=(xmax(m)-xp).                           *
C      *                                                                       *
C      *       METHOD:   Numerical integration by linear interpolation.        *
C      *                                                                       *
C      *       CALLED BY:              SXPMAX1                                 *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        (NONE)                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       RINTG1B(n,nnp,dt,gx)                    *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   - the random variable index                 *
C      *                       N   - the least number of small subintervals    *
C      *                             from xmin(m), which would reach xp.       *
C      *                        DT  - the distance from xp to xmax(m)          *
C      *                        GH  - the density function                     *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  B3   B6                                 *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C************interface****************
        integer m,n
        real    dt
        real gh(1)
C*************************************
        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        integer*2 rql
        real s,xg,ex
        integer n1
        rql=nn-n
C extra length on the left-end
        ex=dt-rql*ddx(m)
            n1=n+1
C linear interpolation at the left endpoint of the region
            xg=gh(n1)-(gh(n1)-gh(n))*ex/ddx(m)
        if (rql.eq.0) then
C if the region lies within the last subinterval:
            rintg1b=ex*(gh(n1)+xg)/2.
        else
C otherwise:
            s=0.0
            do 2 ll=n1,nn
                s=s+ddx(m)*(gh(ll+1)+gh(ll))/2.
2            continue
            rintg1b=s+ex*(gh(n1)+xg)/2.
        endif
        return
        end
C *****************
        real function rintg1c(m,gh)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     RINTG1C                                      *
C      *                                                                       *
C      *       PURPOSE:  Integrate the function gh from xl to xr.              *
C      *                                                                       *
C      *       METHOD:   Numerical integration by linear interpolation         *
C      *       CALLED BY:              SXLXR1                                  * 
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        (NONE)                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       RINTG1C(n,gx)                           *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   - the random variable index                 *
C      *                       GH  - the density function                      *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  B6   B8                                 *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C*******************interface***************
        integer m
        real    gh(1)
c*********************************************
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        common /b8/ nnpl,nnplp,nnpr,nnprp,exl,exr
        integer nnpl,nnplp,nnpr,nnprp
        real    exl,exr
        integer j
        real    s,sl,xgr
        integer nnprn
        if (nnpl.eq.1) then
C sl = the area of the extra left-end region
c if the left-end lies within the first subinterval:
         sl=((gh(2)-gh(1))*(ddx(m)-exl)/ddx(m)+gh(1)+gh(2))*exl/2.
        else
            nnprn=nnpr-1
            sl=((gh(nnplp)-(gh(nnplp)-gh(nnpl))*exl/
     1      ddx(m))+gh(nnplp))*exl/2.
        endif
C linear interpolation of the right end-point fo the region
        xgr=gh(nnpr)+(gh(nnprp)-gh(nnpr))*exr/ddx(m)
        s=0.0
C area of the middle regular region
        do 2 j=nnplp,nnprn
            s=s+ddx(m)*(gh(j+1)+gh(j))/2.
2        continue
C the total numerical integration
        rintg1c=sl+s+exr*(gh(nnpr)+xgr)/2.
        return
        end
C *******************
        real function rintg1(m,n,dt,gh)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     RINTG1                                       *
C      *                                                                       *
C      *       PURPOSE:  Integrate the function gh from xmin(m) to xp            *
C      *                 with width dt=(xp-xmin(m)).                           *
C      *                                                                       *
C      *       METHOD:   Numerical integration by linear interpolation.        *
C      *                                                                       *
C      *       CALLED BY:              SMINXP1                                 *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        (NONE)                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       RINTG1(m,n,dt,gh)                       *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   - the random variable index                 *
C      *                       N   - [dt/ddx(m)]+1                             *
C      *                       DT  - the distance from xmin(m) to xp           *
C      *                       GH  - the density function                      *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  B6                                      *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C************interface******************
        integer m,n
        real dt
        real gh(1)
C***************************************
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        integer nq,l
        real    ex,s,xg
        nq=n-1
        ex=dt-nq*ddx(m)
        if (n.eq.1) then
C if the region lies within the first subinterval:
            rintg1=(2.*gh(1)+(gh(2)-gh(1))*ex/ddx(m))*ex/2
        else
C linear interpolation for the right end-point of the region
            xg=gh(n)+(gh(n+1)-gh(n))*ex/ddx(m)
            s=0.0
            do 2 l = 1, nq
C the area of the left regular region
                s=s+ddx(m)*(gh(l+1)+gh(l))/2.
2            continue
C the total numerical integration
            rintg1=s+ex*(gh(n)+xg)/2.
        endif
        return
        end
C *******************
        subroutine moment(zmin,dz,n,f,um,id)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        MOMENT                                  *
C      *                                                                       *
C      *       PURPOSE:  Calculates the mean of x(j)                           *
C      *                                                                       *
C      *       METHOD:   Integrate z*f from zmin to zmin+(n-1)dz with equal    *
C      *                  increment of dz. When id .ne. 1, it will also output *
C      *                  standard deviation, third and fourth moments.        *
C      *                                                                       *
C      *       CALLED BY:              MAIN PROGRAM                            *
C      *                                                                       *
C      *       CALLS SUBROUTINES:         QSF                                  * 
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL MOMENT(xmin(j),dx4,nn1,gx,um,1)                         *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       ZMIN  - starting point                          *
C      *                        DZ    - increment                              *
C      *                        N     - number of integration points           *
C      *                        F     - the density array                      *
C      *                        ID    - flag if calculate the mean only        *
C      *                                                                       *
C      *          OUTPUT:      UM    - array of mean, standard deviation,      *
C      *                                third and fourth moments               *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:          (NONE)                          *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
c************interface**********
      real zmin,dz
      integer n
      real f(1),um(1)
      integer id
c*****************************
      real zz(201),tmp2(201),tmp3(201),tmp4(201)
      real z,zu
      real c2,c3,c4
      integer i,n1
      n1=n-1
      z=zmin
      do 1 i=1,n
C create the integrand
      tmp2(i)=z*f(i)
      z=z+dz
    1 continue
C numerical integration
      call qsf(dz,tmp2,zz,n)
C the mean:
      um(1)=zz(n)
C exit if flag for mean only
      if(id.eq.1) go to 3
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
      z=z+dz
    2 continue
C numerical integration
      call qsf(dz,tmp2,zz,n)
C standard deviation:
      um(2)=sqrt(zz(n))
C numerical integration
      call qsf(dz,tmp3,zz,n)
C the third moment:
      um(3)=zz(n)
C numerical integration
      call qsf(dz,tmp4,zz,n)
C the fourth moment:
      um(4)=zz(n)
    3 continue
      return
      end
C ****************
        subroutine quadfit(x3,z3,x,z,a3)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        QUADFIT                                 *
C      *                                                                       *
C      *       PURPOSE:  Create a quadratic form from given three points.      *
C      *                                                                       *
C      *       METHOD:   Direct solution of linear equations.                  *
C      *                                                                       *
C      *       CALLED BY:      ADD                                             *
C      *                                                                       *
C      *       CALLS SUBROUTINES:              (NONE)                          *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL QUADFIT(xval(1),gval(1),um(1),deny,a3)                  *
C      *          CALL QUADFIT(xval(nout1-2),gval(nout1-2),um(1),deny,a3)      *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       X3  - array of the x-coordinates                *
C      *                       Z3  - array of the y-coordinates                *
C      *                       X   - a given x-coordinate                      *
C      *                                                                       *
C      *          OUTPUT:      Z   - the crresponding y-coordinate for X       *
C      *                        A3  - array of the coefficients of the         *
C      *                              quadratic.                               *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:          (NONE)                          *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C***********interface****************
      real x3(1),z3(1)
      real x,z
      real a3(1)
C************************************
      real a0,a1,a2
      real x0,x1,x2
      real z0,z1,z2
      real dx
      z0=z3(1)
      z1=z3(2)
      z2=z3(3)
      x0=x3(1)
      x1=x3(2)
      x2=x3(3)
c     deno=(x1-x0)*(x0*x1+x2*(x2-(x1+x0)))
      dx=x1-x0
C define the quadratic form's coefficients:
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
C ***************
        subroutine add(nout1,nn1,xmin,xmax,xval,gval,ddx,gx)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        ADD                                     *
C      *                                                                       *
C      *       PURPOSE:  Modify the first and last 2-4 elements of the density *
C      *                  array gx, by using the quadratic forms created from  *
C      *                  the first and last three elements of the original    *
C      *                  density array gval, respectively                     *
C      *                                                                       *
C      *       METHOD:   Use the quadratic form created from three points to   *
C      *                  the modification.                                    *
C      *                                                                       *
C      *       CALLED BY:              MAIN PROGRAM                            *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      QUADFIT                                 *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL ADD(nout1,nn1,xmin(j),xmax(j),xval,gval,dx4,gx)         *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       NOUT1  - # of elements in array gval            *
C      *                        NN1    - # of elements in array gx             *
C      *                        XMIN   - the minimum value of the RV           *
C      *                        XMAX   - the maximum value of the RV           * 
C      *                        XVAL   - the corresponding x-values of gval    *
C      *                        GVAL   - the original density array            *
C      *                        DDX    - the refined increment                 *
C      *                        GX     - the refined density array             *
C      *                                                                       *
C      *          OUTPUT:      GX     - the refined density array              *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:          (NONE)                          *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C******interface***************
       integer nout1,nn1
       real    xmin,xmax
       real    xval(1),gval(1)
       real    ddx
       real    gx(1)
C******************************
      real a3(3),um(3),deny
      um(1)=xmin+ddx
      um(2)=um(1)+ddx
      um(3)=um(2)+ddx
C create quadratic form from (xval(i),gval(i)), i=1,2,3
      call quadfit(xval(1),gval(1),um(1),deny,a3)
C modify gx(i+1)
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
C *****************
        SUBROUTINE QSF(H,Y,Z,NDIM)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        QSF                                     *
C      *                                                                       *
C      *       PURPOSE:  Compute the vector of integral values z(i) of the     *
C      *                  function values y(j)'s, from x(1) to x(i), at equi-  *
C      *                  distant points x(i) with the increment h.            *
C      *                                                                       *
C      *       METHOD:   Apply the Simpson's rule and the Newton's 3/8 rule.   *
C      *                                                                       *
C      *       CALLED BY:              MAIN PROGRAM    MOMENT                  *
C      *                                                                       *
C      *       CALLS SUBROUTINES:              (NONE)                          *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL QSF(dx4,gx,cfx,nn1)                                     *
C      *          CALL QSF(dz,tmp2,zz,n)                                       *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       H     - the common increment                    *
C      *                       Y     - array of the function values            *
C      *                       NDIM  - # of elements in Y                      *
C      *                                                                       *
C      *          OUTPUT:      Z     - array of the integrals                  *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:          (NONE)                          *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C*****interface********************************
      real H
c sabina changed for gnu
        DIMENSION Y(201),Z(201)
cwas      DIMENSION Y(1),Z(1)
      integer NDIM
c********************************************
      integer I
      real AUX,AUX1,AUX2
      real SUM1,SUM2
      real HT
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
C ***************************************************************************
        real function denfn(v,zval)
        real v
        real zval(1)
        common /yarg/ w,idd,itt
        real  w
        integer idd,itt
        common /c1/ nflag,mflag
        integer nflag,mflag
        external zp,sminx
        real zp,sminx
        w=v
        itt=0
        denfn = sminx(2,zp,zval)
c       write(6,*) ' In denfn, denfn = ',denfn
        return
        end
C ***************
        subroutine hj(m,z,h)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        HJ                                      *
C      *                                                                       *
C      *       PURPOSE:  Refine the integrated integral array z at the m-th RV *
C      *                 level to a new array h, from xmin(m) to xmax(m).      *
C      *                                                                       *
C      *       METHOD:   Use linear interpolation.                             *
C      *                                                                       *
C      *       CALLED BY:      SMINX                                           *
C      *                                                                       *
C      *       CALLS SUBROUTINES:              (NONE)                          *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL HJ(m,z(1,m-1),h)                                        *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   -  the random variable index                *
C      *                       Z   -  the integrated integral array up to      *
C      *                              the Mth RV level                         *
C      *                                                                       *
C      *          OUTPUT:      H   -  the refined array                        *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:          B3   B4                         *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b4/ lp,lpp
        integer lp(50),lpp(50)
        real h(201),z(51),dh(51)
        integer j,m,j1,jp,jpp,k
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
3            continue
C pass on to next subinterval
            h(jpp+1)=z(j)
2        continue
        return
        end
c  **********
        real function rintg(m,n,gh)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     RINTG                                        *
C      *                                                                       *
C      *       PURPOSE:  Integrate the function gh from xmin(m) to             *
C      *                 xmax(m) with n integration points.                    *
C      *                                                                       *
C      *       METHOD:   Numerical integration by linear interpolation.        *
C      *                                                                       *
C      *       CALLED BY:              SMINX                                   *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      (NONE)                                  *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        (NONE)                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       RINTG(m,nnpp(m),gxh(1,m))               *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   - the random variable index                 *
C      *                       N   - # of integration points                   *
C      *                       GH  - the density function                      *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  B6                                      *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        real gh(201)
        integer nq,m,n,l
        real s
        nq=n-1
            s=0.0
            do 2 l = 1, nq
C sum up areas
                s=s+ddx(m)*(gh(l+1)+gh(l))/2.
2           continue
            rintg=s
        return
        end
c  ********
        real function sminx(m,zpp,zval)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     SMINX                                        *
C      *                                                                       *
C      *       PURPOSE:  Calculate the total probability up to the random      *
C      *                 variable x(m) from xmin(m) to xmax(m).                *
C      *                                                                       *
C      *       METHOD:  Determine and refine the integrated function. Then call*
C      *                 RINTG for integration.                                *
C      *                                                                       *
C      *       CALLED BY:              FDENF   ZP[2-9]                         *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      HJ                                      *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        RINTG                                   *
C      *                                                                       *
C      *       CALLING SEQUENCE:       SMINX(10,zp9) ... SMINX(2,zp)           *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   - the random variable index                 *
C      *                       ZPP - the integrand function                    *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B2   B3   B4   B6   B9          *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
        integer m
        real zval(1)
        common /xlimc/ xmax, xmin, x, dzmix
        real   xmax(50), xmin(50), x(50), dzmix
        common /b2/i,ep,ix
        integer i(50),ix(50)
        real   ep(50)

        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b4/ lp,lpp
        integer lp(50),lpp(50)
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        common /b9/ gx
        real   gx(201,50)
        real   gxh(201,10),z(51,49),h(201)
        integer nnpp(10)
        integer k,jm
        external rintg,zpp
        real     rintg,zpp
c        write(6,*) ' In sminx, zval is: ', zval(1),zval(2)
        lpp(m) = l
        nnpp(m) = nn1
        x(m) = xmin(m)
C create the integrated array z
        do 2 jm = 1, lpp(m)
            z(jm,m-1) = zpp(zval)
            x(m) = x(m) + dx(m)
2        continue
C refine z into h
        call hj(m,z(1,m-1),h)
C combine into m-th RV integrand
        do 3 k = 1, nnpp(m)
3            gxh(k,m) = h(k) * gx(k,m)
C numerical integration
        sminx =  rintg(m,nnpp(m),gxh(1,m))
c        write(6,*) ' In sminx, sminx : ', sminx
        return
        end
C
      subroutine getspd(m,n,spd2)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:     GETSPD                                     *
C      *                                                                       *
C      *       PURPOSE:  To find the spread of z=dzmix*x01*x02 for two RVs,    *
C      *                 x01, x02 and a constant dzmix, which is implicitly    *
C      *                 given in the common block, XLIMC.                     *
C      *                                                                       *
C      *       METHOD:   Modified the TAVA program for #RVs > 1.               *
C      *                                                                       *
C      *       CALLED BY:        MAIN PROGRAM                                  *
C      *                                                                       *
C      *       CALLS:    SMINXP, HJP, RINTG1, QSF, NDTR, ZP, POLINT,BISECT2,   *
C      *                 RANGE, DDX, XLOOP, ROOT, REGION, MOMENT, QUADFIT,     *
C      *                 ADD, MYHANDLER                                        *
C      *                                                                       *
C      *       CALLING SEQUENCE:       GETSPD(K,J,SPD2(K,J))                   *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B4   B6   B9     *
C      *                               B10     B11  YARG                       *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M    - the index for the first considered RV    *
C      *                       N    - the index for the second considered RV   *
C      *                                                                       * 
C      *          OUTPUT:      SPD2 - the resulting spread                     *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
C
C  Declare interface datafiles & variables:
        integer m,n
        real zval(841)
C temporary arrays for m & n:
        real ym(4),ysgx(4),yddx(4),ydel(4),ydx(4),ygx(201,4)
        real yl(4),yr(4),ymax(4),ymin(4)
        integer  iyy(4)
        common /b1/ xm, sgx 
        real xm(50), sgx(50) 
        common /b2/ inta,ep,iy
        integer inta(50),iy(50)
        real   ep(50)
        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b6/ ddx,del,dx
        real   ddx(50),del(50),dx(50)
        common /b9/ gx
        real   gx(201,50)
        common /b10/ xl,xr
        real   xl(50),xr(50)
        common /b11/ id
        integer id
        common /c1/nflag,mflag
        integer nflag,mflag
        common /xlimc/ xmax, xmin, x, dzmix
        real   xmax(50), xmin(50), x(50), dzmix
        common /yarg/ ww,iddd,itt
        real ww
        integer iddd,itt
        real zmax,pmax,eps,aeps,eps4,z1,z2,z3
        real zx,fmm,z2s,fmax,sfmax,zmin,pmin,spd2
        real fmin
        integer j,nout,nrv,ihdl
C  function handling Numerical Problems:
        external myhandler,denfn,ieee_handler
        integer myhandler, ieee_handler
        real    denfn
        
        ihdl=ieee_handler('set','common',myhandler)
C  Initial set-up:
        nrv=2
        iyy(1)=iy(1)
        iyy(2)=iy(2)
        iyy(3)=iy(m)
        iyy(4)=iy(n)
        iy(1)=iy(m)
        iy(2)=iy(n)
        ym(1)=xm(1)
        ysgx(1)=sgx(1)
        yddx(1)=ddx(1)
        ydel(1)=del(1)
        ydx(1)=dx(1)
        ym(2)=xm(2)
        ysgx(2)=sgx(2)
        yddx(2)=ddx(2)
        ydel(2)=del(2)
        ydx(2)=dx(2)
        ym(3)=xm(m)
        ysgx(3)=sgx(m)
        yddx(3)=ddx(m)
        ydel(3)=del(m)
        ydx(3)=dx(m)
        ym(4)=xm(n)
        ysgx(4)=sgx(n)
        yddx(4)=ddx(n)
        ydel(4)=del(n)
        ydx(4)=dx(n)
        do 11 j=1,nn1
         ygx(j,1)=gx(j,1)
         ygx(j,2)=gx(j,2)
         ygx(j,3)=gx(j,m)
         ygx(j,4)=gx(j,n)
         gx(j,1)=gx(j,m)
         gx(j,2)=gx(j,n)
 11     continue
        yl(1)=xl(1)
        yr(1)=xr(1)
        yl(2)=xl(2)
        yr(2)=xr(2)
        ymax(1)=xmax(1)
        ymin(1)=xmin(1)
        ymax(2)=xmax(2)
        ymin(2)=xmin(2)
        yl(3)=xl(m)
        yr(3)=xr(m)
        yl(4)=xl(n)
        yr(4)=xr(n)
        ymax(3)=xmax(m)
        ymin(3)=xmin(m)
        ymax(4)=xmax(n)
        ymin(4)=xmin(n)
        xm(1)=xm(m)
        sgx(1)=sgx(m)
        ddx(1)=ddx(m)
        del(1)=del(m)
        dx(1)=dx(m)
        xm(2)=xm(n)
        sgx(2)=sgx(n)
        ddx(2)=ddx(n)
        del(2)=del(n)
        dx(2)=dx(n)
        xl(1)=xl(m)
        xr(1)=xr(m)
        xl(2)=xl(n)
        xr(2)=xr(n)
        xmax(1)=xmax(m)
        xmin(1)=xmin(m)
        xmax(2)=xmax(n)
        xmin(2)=xmin(n)
C  for equivalence of 6 sigmas:
        eps=.00135
        aeps=1.-(eps+eps)
        nout=l-1
C  Calculate cum density for case '<':
        id=1
        eps4=1.-eps
C  Find initial rough zmin(z1), zmean(z2) & zmax(z3):
        call range(nrv,z1,z2,z3)
        zx=0.5*(z3-z1)
        z2=0.5*(z1+z3)
C  Indicate the first time calling denfn to create the z-value array zval:
        iddd=0
  224 continue
c       write(6,*) ' first time call denfn'
        fmm=denfn(z2,zval)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
C  Indicate that the array zval has been created:
        iddd=1
c       write(6,*) ' gx(:,1) is ', (gx(k,1),k=1,nn1)
c       write(6,*) ' gx(:,2) is ', (gx(k,2),k=1,nn1)
c       write(6,*) ' zval(1-6): ',(zval(k),k=1,6)
c       write(6,*) ' zx z2 fmm=',zx, z2,fmm
        if(fmm .gt.0.01) go to 223
C  Find z2 so that its cum prob .gt. 0.01:
cc    sabina    z2=z2+0.1*zx
cc         z2=z2+0.1*zx
cc    sabina    go to 224
cc         go to 224
  223 continue
        z1=z1-zx
        z3=z3+zx
        z2s=z2
        z2=z2+0.01*zx
        fmin=denfn(z1,zval)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
c       id=1
        fmax=denfn(z3,zval)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
c       id=1
  222   continue
        if(fmin.gt.eps) then
C  Find z1 so that its cum prob .lt. eps:
        z1=z1-zx
        fmin=denfn(z1,zval)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
c       write(6,*) ' z1,fmin=',z1,fmin
        go to 222
        endif
c       id=-1
  333   continue
        if(fmax.lt.eps4) then
C  Find z3 so that its cum prob .ge. eps4:
        z3=z3+zx
        sfmax=fmax
        fmax=denfn(z3,zval)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
c       write(6,*) ' z3,fmax=',z3,fmax
C    or the increase of cum prob is very small:
        if(abs(sfmax/fmax-1.).lt.0.0001) go to 444
        go to 333
        endif
  444   continue
c       id=1
c       write(6,*) nrv,z1,z2,z3,z2s
c       write(6,*) fmin,fmax
c       write(6,*) ' z1,fmin=',z1,fmin
c       write(6,*) ' z3,fmax=',z3,fmax
C  Call bisect to find zmin:
        call bisect2(eps,z1,z2,zmin,pmin,z2s,zval)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
C  For case '>':
        id=-1
C  Call bisect to find zmax:
        call bisect2(eps,z2,z3,zmax,pmax,z2s,zval)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
        id=1
        pmax=denfn(zmax,zval)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
c       pmax=1.-pmax
c       write(6,*) zmin,zmax,pmin,pmax
        spd2=zmax-zmin
C  Restore initial set-up:
        iy(1)=iyy(1)
        iy(2)=iyy(2)
        iy(m)=iyy(3)
        iy(n)=iyy(4)
        xm(1)=ym(1)
        sgx(1)=ysgx(1)
        ddx(1)=yddx(1)
        del(1)=ydel(1)
        dx(1)=ydx(1)
        xm(2)=ym(2)
        sgx(2)=ysgx(2)
        ddx(2)=yddx(2)
        del(2)=ydel(2)
        dx(2)=ydx(2)
        xm(m)=ym(3)
        sgx(m)=ysgx(3)
        ddx(m)=yddx(3)
        del(m)=ydel(3)
        dx(m)=ydx(3)
        xm(n)=ym(4)
        sgx(n)=ysgx(4)
        ddx(n)=yddx(4)
        del(n)=ydel(4)
        dx(n)=ydx(4)
        do 12 j=1,nn1
         gx(j,1)=ygx(j,1)
         gx(j,2)=ygx(j,2)
         gx(j,m)=ygx(j,3)
         gx(j,n)=ygx(j,4)
 12     continue
        xl(1)=yl(1)
        xr(1)=yr(1)
        xl(2)=yl(2)
        xr(2)=yr(2)
        xmax(1)=ymax(1)
        xmin(1)=ymin(1)
        xmax(2)=ymax(2)
        xmin(2)=ymin(2)
        xl(m)=yl(3)
        xr(m)=yr(3)
        xl(n)=yl(4)
        xr(n)=yr(4)
        xmax(m)=ymax(3)
        xmin(m)=ymin(3)
        xmax(n)=ymax(4)
        xmin(n)=ymin(4)
        x(1)=xm(1)
        x(2)=xm(2)
        return
        end
C ***************
      subroutine range(nrv,zmin,zm,zmax)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        RANGE                                   *
C      *                                                                       *
C      *       PURPOSE:  Find zmin and zmax with random variables x(j),        *
C      *                 j=1,...,nrv, varying among xmin(j)+kdx(j), k=0,1,2,   *
C      *                 where dx(j)=(xmaz(j)-xmin(j))/2.                      *
C      *                 It also output the nominal mean zm for z              *
C      *                                                                       *
C      *       METHOD:   Straightforward comparison by calling xlim1 on all    *
C      *                 the combinations of RVs' values                       *
C      *                                                                       *
C      *       CALLED BY:              Main Program                            *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL RANGE(nrv,z1,z2,z3)                                     *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       NRV   - # of random variables                   *
C      *                                                                       *
C      *          OUTPUT:      ZMIN  - the minimum of z                        *
C      *                       ZMAX  - the maximum of z                        *
C      *                       ZM    - the nominal mean of z                   *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1                              *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
      common /xlimc/xmax,xmin,x,dzmix
      real xmax(50),xmin(50),x(50),dzmix
      common /b1/xm,sgx
      real xm(50),sgx(50)
      real phi(60000),phii
      real zm,zmin,zmax
      integer i,k,nrv

      do 1 i=1,nrv
C assign each rv with its mean
      x(i)=xm(i)
    1 continue
C create the nominal mean of z
        zm=dzmix*x(1)*x(2)
c     call xlim1(zm)
C Back to original:
      k=0
C create the array of z values over the min, mid and max values of each rv
      call xloop(nrv,k,phi)
      zmin=10.e10
      zmax=-zmin
C simple comparison to produce zmin and zmax
      do 10 i=1,k
      phii=phi(i)
      if(zmin.gt.phii) zmin=phii
      if(zmax.lt.phii) zmax=phii
   10 continue
      return
      end
c **************
        real function sminxp(xp,m,zpp)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     SMINXP                                       *
C      *                                                                       *
C      *       PURPOSE:  Calculate the total probability up to the random      *
C      *                 variable x(m) from xmin(m) to a given point xp.       *
C      *                                                                       *
C      *       METHOD:   Properly determine the interval for numerical inte-   *
C      *                 gration and refine the density function. Then call    *
C      *                 RINTG1 for integration.                               *
C      *                                                                       *
C      *       CALLED BY:              ZP[2-9]                                 *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      HJP                                     *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        RINTG1                                  *
C      *                                                                       *
C      *       CALLING SEQUENCE:       SMINXP(xl(2),2,zp)...                   *
C      *                               SMINXP(xl(9),9,zp(8))                   *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       XP  - the designated point                      *
C      *                       M   - the random variable index                 *
C      *                       ZPP - the density function                      *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B4   B6   B9     *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
        real xp
        integer m
c*****************************
        common /xlimc/xmax,xmin,x,dzmix
        real   xmax(50),xmin(50),x(50),dzmix
        common /b1/xm,sgx
        real   xm(50),sgx(50)
        common /b2/i,ep,iy
        integer i(50),iy(50)
        real   ep(50)
        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b4/lp,lpp
        integer lp(50),lpp(50)
        common /b6/ddx,del,dx
        real   ddx(50),del(50),dx(50)
        common /b9/gx
        real   gx(201,50) 
        real   gxh(201,50),z(51,49),h(201),dt(10)
        integer nnp(10),nnpp(10)
        integer jm,k
        external rintg1,zpp
        real     rintg1,zpp
C adjust xp to make integration over well-defined region
        if (xp .ge. xmax(m)) xp = xmax(m) - ep(m)
        dt(m) = xp - xmin(m)
        lp(m) = dt(m) / dx(m) + 1
        lpp(m) = lp(m) + 1
        nnp(m) = dt(m) / ddx(m) + 1
        nnpp(m) = nnp(m) + 1
        x(m) = xmin(m)
C create the density array z
        do 2 jm = 1, lpp(m)
            z(jm,m-1) = zpp()
            x(m) = x(m) + dx(m)
2       continue
C refine z into h
        call hjp(m,z(1,m-1),h)
C combine into m-th RV density function
        do 3 k = 1, nnpp(m)
3           gxh(k,m) = h(k) * gx(k,m)
C numerical integration
        sminxp =  rintg1(m,nnp(m),dt(m),gxh(1,m))
        return
        end
c  **********
        subroutine hjp(m,z,h)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        HJP                                     *
C      *                                                                       *
C      *       PURPOSE:  Refine the iterated integral array z at the m-th RV   *
C      *                 level to a new array h, from xmin(m) to a designated  *
C      *                 point xp.                                             *
C      *                                                                       *
C      *       METHOD:   Use linear interpolation.                             *
C      *                                                                       *
C      *       CALLED BY:      SMINXP                                          *
C      *                                                                       *
C      *       CALLS SUBROUTINES:              (NONE)                          *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL HJP(m,z(1,m-1),h)                                       *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       M   -  the random variable index                *
C      *                       Z   -  the iterated integral array up to m      *
C      *                                                                       *
C      *          OUTPUT:      H   -  the refined array                        *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:          B3   B4                         *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *    
C      *                                                                       *
C      *************************************************************************     *
C********interface*********************************************
        integer m
        real z(51)
        real h(201)
c***********************************
        common /b3/ np,l,nn,nn1
        integer np,l,nn,nn1
        common /b4/ lp,lpp
        integer lp(50),lpp(50)
        real dh(51)
        integer j,j1,jp,jpp,k
C initialize array h
        h(1)=z(1)
        do 2 j=2,lpp(m)
            j1=j-1
            jp=(j1-1)*np+2
            jpp=j1*np
C the increment unit for each subinterval
            dh(j1)=(z(j)-z(j1))/np
C add np-1 refined elements
            do 3 k = jp,jpp
                h(k)=h(k-1)+dh(j1)
3           continue
C pass on to next subinterval
            h(jpp+1)=z(j)
2       continue
        return
        end
c ****************
        real function zp(zval)
C      *************************************************************************
C      *                                                                       *
C      *       FUNCTION NAME:     ZP                                           *
C      *                                                                       *
C      *       PURPOSE:  Calculate the cumulative probabilty Pr{z<z0} w.r.t.   *
C      *                 the random variable x(1) only, other variables are    *
C      *                 fixed.                                                *
C      *                                                                       *
C      *       METHOD:   Integrate the density function of x(1) over related   *
C      *                 interval(s).                                          *
C      *                                                                       *
C      *       CALLED BY:              SMINX                                   *
C      *                                                                       *
C      *       CALLS SUBROUTINES:      XLIM1   REGION   NDTR                   *
C      *                                                                       *
C      *       CALLS FUNCTIONS:        ZPA                                     *
C      *                                                                       *
C      *       CALLING SEQUENCE:       SMINX(2,zp)                             *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:               (NONE)                                  *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:  XLIMC   B1   B2   B3   B10   YARG       *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
        real zval(1)
c****************************************
        common /xlimc/xmax,xmin,x,dzmix
        real xmax(50),xmin(50),x(50),dzmix
        common /b1/xm,sgx
        real xm(50),sgx(50)
        common /b2/i,ep,ix
        integer i(50),ix(50)
        real   ep(50)
        common /b3/np,l,nn,nn1
        integer np,l,nn,nn1
        common /b10/xl,xr
        real xl(50),xr(50)
        common /c1/nflag,mflag
        integer nflag,mflag
c       common/yarg/v,phi(201),xt(201)
        common/yarg/v,idd,itt
        real v
        integer idd,itt
c       common/new/ym(4),my,ny
        real phi(201),xt(201)
        real dx,ua,ub,pa,pb,da,db
        integer ii
        real xts
        external zpa
        real zpa
        dx=(xmax(1)-xmin(1))/(l-1)
        if(idd.eq.0) then
C determine the z-values, represented by the array phi, on the endpoints of the
C subintervals with width dx, represented through the array xt.
c       write(6,*) ' In zp, l is ',l
        do 10 ii=1,l
        xts=xmin(1)+(ii-1)*dx
C    varying only x(1) along the endpoints
        xt(ii)=xts
        x(1)=xts
        phi(ii)=dzmix*x(1)*x(2)
c       write(6,*) xts,phi(ii)
        zval(ii+itt)=phi(ii)
C  Back to normal:
   10   continue
c       write(6,*) (phi(ii),ii=1,l)
c       write(6,*) xt(1),phi(1),xt(l),phi(l)
        else
        do 11 ii=1,l
        xts=xmin(1)+(ii-1)*dx
        xt(ii)=xts
        phi(ii)=zval(ii+itt)
   11 continue
c       write(6,*) ' read zval, itt=',itt
c       write(6,*) (phi(ii),ii=1,l)
        endif
c       write(6,*) 'itt=',itt
c       write(6,*) (phi(ii),ii=1,l)
        itt=itt+l
C determine the number of the allowable interval(s) and the endpoints
        call region(l,xt,phi,v,i(1),xl(1),xr(1))
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
c       write(6,*) i(1),xl(1),xr(1),v
        if (xr(1) .ge. xmax(1)) xr(1) = xmax(1)
        if (xl(1) .le. xmin(1)) xl(1) = xmin(1)
C the number of interval(s) is 1:
        if (i(1) .eq. 1) then
         if(xr(1).le.xmin(1).or.xl(1).ge.xmax(1).or.xl(1).eq.xr(1))then
                zp = 0.0
          elseif ((xl(1).le.xmin(1)).and.(xr(1).ge.xmax(1))) then
                zp = 1.0
          else
C         normal distribution:
              if (ix(1) .eq. 1) then
                ub = (xr(1) - xm(1)) / sgx(1)
                ua = (xl(1) - xm(1)) / sgx(1)
C            calculate the normal distribution probability:
                call ndtr(ub,pb,db)
                call ndtr(ua,pa,da)
                zp = pb - pa
C         uniform distribution:
              elseif (ix(1) .eq. 2) then
                zp = (xr(1)-xl(1))/(xmax(1)-xmin(1))
C         exponential distribution:
              elseif (ix(1) .eq. 3) then
                xl(1)=xl(1)-xmin(1)
                xr(1)=xr(1)-xmin(1)
                zp =(exp(-xl(1)/sgx(1)) - exp(-xr(1)/sgx(1)))/
     1                .998653
C         empirical distribution:
              elseif ( ix(1) .eq. 4) then
                zp=zpa(i(1),1)
              elseif ( ix(1) .eq. 5 ) then
                zp=zpa(i(1),1)
              elseif ( ix(1) .eq. 6 ) then
                zp=zpa(i(1),1)
              else
                open(8,file='R000.exit')
                rewind(8)
                write(8,'(a )')' unknown distr for X1 '
                close(8)
c                write(6,'(a )')' unknown distr for X1 '
                stop
              endif
          endif
C the number of interval(s) is 2:
        else
            if ((xr(1) .le. xmin(1)) .or. (xl(1) .ge. xmax(1))) then
                zp = 1.0
            elseif ((xl(1).le.xmin(1)).and.(xr(1).ge.xmax(1))) then
                zp = 0.0
            else
C         normal distribution:
              if (ix(1) .eq. 1) then
                    if (xr(1) .ge. xmax(1)) then
                        pb = 0.0
                    else
                        ub = (xr(1) - xm(1)) / sgx(1)
C            calculate the normal distribution probability:
                        call ndtr(ub,pb,db)
                    endif
                    if (xl(1) .le. xmin(1)) then
                        pa = 0.0
                    else
                        ua = (xl(1) - xm(1)) / sgx(1)
C            calculate the normal distribution probability:
                        call ndtr(ua,pa,da)
                    endif
                    zp = 1.0 - pb + pa
C         uniform distribution:
              elseif (ix(1) .eq. 2) then
                zp = 1.-(xr(1)-xl(1))/(xmax(1)-xmin(1))
C         exponential distribution:
              elseif (ix(1) .eq. 3) then
                xl(1)=xl(1)-xmin(1)
                xr(1)=xr(1)-xmin(1)
                zp = 1.-(exp(-xl(1)/sgx(1)) + exp(-xr(1)/sgx(1)))/
     1                .998653
C         empirical distribution:
              elseif ( ix(1).eq.4) then
                zp=1.-zpa(i(1),1)
              elseif (ix(1).eq.5) then
                zp=1.-zpa(i(1),1)
              elseif (ix(1).eq.6) then
                zp=1.-zpa(i(1),1)
              else
                open(8,file='R000.exit')
                rewind(8)
                write(8,'(a )')' unknown distr for X1 '
                close(8)
c                write(6,'(a )')' unknown distr for X1 '
                stop
              endif
          endif
        endif
        return
        end
C ***************
      subroutine ddx(j,xmin,xmax,xl,dx,nn)
C      *************************************************************************
C      *                                                                       *
C      *       SUBROUTINE NAME:        DDX                                     *
C      *                                                                       *
C      *       PURPOSE:  Divide the interval [xmin(j),xmax(j)] in nn-1 equal   *
C      *                 sub-intervals.                                        *
C      *                                                                       *
C      *       METHOD:   Simple division                                       *
C      *                                                                       *
C      *       CALLED BY:      XLOOP                                           *
C      *                                                                       *
C      *       CALLS SUBROUTINES:              (NONE)                          *
C      *                                                                       *
C      *       CALLING SEQUENCE:                                               *
C      *                                                                       *
C      *          CALL DDX(j,xmin,xmax,xl,dx,nn)                               *
C      *                                                                       *
C      *       ARGUMENTS:                                                      *
C      *                                                                       *
C      *          INPUT:       J    -  the random variable index               *
C      *                       XMIN -  minimum value of x(j)                   *
C      *                       XMAX -  maximum value of x(j)                   *
C      *                       NN   -  # of endpoints after sub-division       *
C      *                                                                       *
C      *          OUTPUT:      XL   -  the initial endpoint after sub-division *
C      *                       DX   -  the width of the sub-interval           *
C      *                                                                       *
C      *       LABELED COMMON BLOCKS:          (NONE)                          *
C      *                                                                       *
C      *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C      *                                                                       *
C      *                                                                       *
C      *                                                                       *
C      *************************************************************************
      integer j 
      real xmin(1),xmax(1),xl,dx
      integer nn
c***************************************
      real xr
      xl=xmin(j)
      xr=xmax(j)
      dx=(xr-xl)/(nn-1)
      return
      end
C *************************
      subroutine bisect2(eps4,zmin,zm,zl,fl,zmm,zval)
C     *************************************************************************
C     *                                                                       *
C     *       SUBROUTINE NAME:        BISECT2                                 *
C     *                                                                       *
C     *       PURPOSE:  Find appropriate minimum (or maximum if id = -1) for  *
C     *                 z, starting from a roughly chosen range between zmin  *
C     *                 and zm, with a reference point zmm and a target cumu- *
C     *                 lative probability eps4. It also output the corres-   *
C     *                 ponding cumulative probability (same as BISECT,       *
C     *                 created due to format difference).                    *
C     *                                                                       *
C     *       METHOD:   Through iteration and comparison                      *
C     *                                                                       *
C     *       CALLED BY:              GETSPD                                  *
C     *                                                                       *
C     *       CALLS SUBROUTINES:              (NONE)                          *
C     *                                                                       *
C     *       CALLS FUNCTION:         DENFN                                   *
C     *                                                                       *
C     *       CALLING SEQUENCE:                                               *
C     *                                                                       *
C     *          CALL BISECT2(eps,z1,z2,zmin,pmin,z2s)                        *
C     *          CALL BISECT2(eps,z2,z3,zmax,pmax,z2s)                        *
C     *                                                                       *
C     *       ARGUMENTS:                                                      *
C     *                                                                       *
C     *          INPUT:       EPS4   - the target cumulative probability      *
C     *                       ZMIN   - the starting left-endpoint             *
C     *                       ZM     - the starting right-endpoint            *
C     *                       ZMM    - the reference point to be compared     *
C     *                                                                       *
C     *          OUTPUT:      ZL     - the point determined                   *
C     *                       FL     - the cumulative probability             *
C     *                                                                       *
C     *       LABELED COMMON BLOCKS:  B11                                     *
C     *                                                                       *
C     *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C     *                                                                       *
C     *                                                                       *
C     *                                                                       *
C     *************************************************************************
      real eps4,zmin,zm,zl,fl,zmm
      real zval(1)
c*******************************************
      common /b11/ id
      integer id
      common /c1/nflag,mflag
      integer nflag,mflag
      real eps,z1,z2,test,del,del1
      integer iter, ic
      external denfn
      real denfn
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
      fl=denfn(zl,zval)
C For numerical difficulty case:
       if (nflag .eq. 1) then
         return
       endif
C subtract the target probability
      del=fl-eps4
      if(ic.eq.1) del1=del
      if(ic.eq.2) then
C test it with the previous difference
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
c          write(6,*) ' z1=0.5*z1, new start'
           else
           z1=zl
C      loop back for bisection
c          write(6,*) ' z1=zl, new start'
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
c     write(6,*) ' del =',del
c     write(6,*) ' z1,z2,fl,del=',z1,z2,fl,del
C exit if very close to the target
      if(abs(del)/eps4.lt.0.005) go to 10
C or very close to endpoint relative to the reference point
      if (abs(zl-z2) .lt. 0.00001*zl) go to 10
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
C***************
      subroutine xloop(nrv,k,phi)
C     *************************************************************************
C     *                                                                       *
C     *       SUBROUTINE NAME:        XLOOP                                   *
C     *                                                                       *
C     *       PURPOSE:  Create 3**nrv elements for array phi, ranging from    *
C     *                 k+1 to k+3**nrv, through bisecting [xmin(j),xmax(j)], *
C     *                 j=1,...,nrv and the z-function.                       *
C     *                                                                       *
C     *       METHOD:   Straightforward calling the user-provided z-function  *
C     *                 over the combination of points of x(j).               *
C     *                                                                       *
C     *       CALLED BY:              RANGE                                   *
C     *                                                                       *
C     *       CALLING SEQUENCE:       CALL XLOOP(nrv,k,phi)                   *
C     *                                                                       *
C     *       ARGUMENTS:                                                      *
C     *                                                                       *
C     *          INPUT:       NRV   - # of random variables                   *
C     *                       K     - index for initialization                *
C     *                                                                       *
C     *          OUTPUT:      PHI   - the array of z-values                   *
C     *                       K     - the final size of the array phi         *
C     *                                                                       *
C     *       LABELED COMMON BLOCKS:  XLIMC                                   *
C     *                                                                       *
C     *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C     *                                                                       *
C     *                                                                       *
C     *                                                                       *
C     *************************************************************************
      integer nrv,k
      real phi(1)
c***************************
      common/xlimc/xmax,xmin,x,dzmix
      real xmax(50),xmin(50),x(50),dzmix
      integer nn
      integer i,i1,i2,i3,i4,i5,i6,i7,i8,i9
      integer j,j1,j2,j3,j4,j5,j6,j7,j8,j9
      real    xl,xl1,xl2,xl3,xl4,xl5,xl6,xl7,xl8,xl9 
      real    dx,dx1,dx2,dx3,dx4,dx5,dx6,dx7,dx8,dx9
      j=nrv
      nn=3
C bisect the interval [xmin(j),xmax(j)]
      call ddx(j,xmin,xmax,xl,dx,nn)
      do 100 i=1,nn
      x(j)=xl+(i-1)*dx
      j1=nrv-1
C reaching x(1):
      if(j1.eq.0) then
      k=k+1
C create a z-value by calling the user-provided z-function:
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
      go to 100
      endif
C bisect the interval [xmin(j1),xmax(j1)]
      call ddx(j1,xmin,xmax,xl1,dx1,nn)
      do 200 i1=1,nn
      x(j1)=xl1+(i1-1)*dx1
      j2=nrv-2
C reaching x(1):
      if(j2.eq.0) then
      k=k+1
C create a z-value by calling the user-provided z-function:
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
      go to 200
      endif
C bisect the interval [xmin(j2),xmax(j2)]
      call ddx(j2,xmin,xmax,xl2,dx2,nn)
      do 300 i2=1,nn
      x(j2)=xl2+(i2-1)*dx2
      j3=nrv-3
C reaching x(1):
      if(j3.eq.0) then
      k=k+1
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
      go to 300
      endif
C bisect the interval [xmin(j3),xmax(j3)]
      call ddx(j3,xmin,xmax,xl3,dx3,nn)
      do 400 i3=1,nn
      x(j3)=xl3+(i3-1)*dx3
      j4=nrv-4
C reaching x(1):
      if(j4.eq.0) then
      k=k+1
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
      go to 400
      endif
C bisect the interval [xmin(j4),xmax(j4)]
      call ddx(j4,xmin,xmax,xl4,dx4,nn)
      do 500 i4=1,nn
      x(j4)=xl4+(i4-1)*dx4
      j5=nrv-5
C reaching x(1):
      if(j5.eq.0) then
      k=k+1
C create a z-value by calling the user-provided z-function:
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
      go to 500
      endif
C bisect the interval [xmin(j5),xmax(j5)]
      call ddx(j5,xmin,xmax,xl5,dx5,nn)
      do 600 i5=1,nn
      x(j5)=xl5+(i5-1)*dx5
      j6=nrv-6
C reaching x(1):
      if(j6.eq.0) then
      k=k+1
C create a z-value by calling the user-provided z-function:
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
      go to 600
      endif
C bisect the interval [xmin(j6),xmax(j6)]
      call ddx(j6,xmin,xmax,xl6,dx6,nn)
      do 700 i6=1,nn
      x(j6)=xl6+(i6-1)*dx6
      j7=nrv-7
C reaching x(1):
      if(j7.eq.0) then
      k=k+1
C create a z-value by calling the user-provided z-function:
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
      go to 700
      endif
C bisect the interval [xmin(j7),xmax(j7)]
      call ddx(j7,xmin,xmax,xl7,dx7,nn)
      do 800 i7=1,nn
      x(j7)=xl7+(i7-1)*dx7
      j8=nrv-8
C reaching x(1):
      if(j8.eq.0) then
      k=k+1
C create a z-value by calling the user-provided z-function:
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
      go to 800
      endif
C bisect the interval [xmin(j8),xmax(j8)]
      call ddx(j8,xmin,xmax,xl8,dx8,nn)
      do 900 i8=1,nn
      x(j8)=xl8+(i8-1)*dx8
      j9=nrv-9
C reaching x(1):
      if(j9.eq.0) then
      k=k+1
C create a z-value by calling the user-provided z-function:
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
      go to 900
      endif
C bisect the interval [xmin(j9),xmax(j9)]
      call ddx(j9,xmin,xmax,xl9,dx9,nn)
      do 990 i9=1,nn
      x(j9)=xl9+(i9-1)*dx9
      k=k+1
C create a z-value by calling the user-provided z-function:
        phi(k)=dzmix*x(1)*x(2)
c     write(6,*) ' k, phi(k) =',k,phi(k)
  990 continue
  900 continue
  800 continue
  700 continue
  600 continue
  500 continue
  400 continue
  300 continue
  200 continue
  100 continue
      return
      end
c **************
      integer function myhandler(sig,code,context)
C     *************************************************************************
C     *                                                                       *
C     *       FUNCTION NAME:        MYHANDLER                                 *
C     *                                                                       *
C     *       PURPOSE:  Handle numerical difficulties.                        *
C     *                                                                       *
C     *       METHOD:   Use the IEEE exception trap handler mechanism.        *
C     *                                                                       *
C     *       CALLED BY:      MAIN PROGRAM                                    *
C     *                                                                       *
C     *       CALLS SUBROUTINES:              (NONE)                          *
C     *                                                                       *
C     *       CALLS FUNCTIONS:                (NONE)                          *
C     *                                                                       *
C     *       CALLING SEQUENCE:   IEEE_HANDLER('set','common',myhandler)      *
C     *                                                                       *
C     *       ARGUMENTS:                                                      *
C     *                                                                       *
C     *          INPUT:       SIG     -  error signal                         *
C     *                       CODE    -  error code                           *
C     *                       CONTEXT -  error context                        *
C     *                                                                       *
C     *          OUTPUT:      EXIT from execution with message                *
C     *                                                                       *
C     *       LABELED COMMON BLOCKS:          (NONE)                          *
C     *                                                                       *
C     *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C     *                                                                       *
C     *                                                                       *
C     *                                                                       *
C     *************************************************************************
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
C     *************************************************************************
C Given a number xr between 0 & 1, using the cum distrib to determine the
C corresponding x value:
      subroutine one(j,xmin,ddx,xr,nn1,x)
c**********************************
      integer j,nn1
      real xmin(1),ddx(1),x(1)
      real xr
c*******************************************
      common /b5/fv
      real fv(201,50)
      real ts,fs,dt,te,fe
      integer n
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
C     *************************************************************************
C Generate random numbers:
      subroutine mrand(x,nrv,ic)
c*******************************************
      real x(1)
      integer nrv
      integer ic
c*******************************************
      integer ivar
      external rand
      real     rand
      do 200 ivar=1,nrv
      x(ivar)=rand(ic)
c     ic=ic+1
c     ic=ic/ivar
      ic=0
  200 continue
      return
      end
C     *************************************************************************
C To transform simulated data into appropriate histogram:
      subroutine rdhist()
      real nct(799),tbd(800),thist(799)
      real tmax,tmin,tsv,time,delt,ts
      real hdelt
      integer i,ic,kkk,kt,npt,nst,nhf,nend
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
C     *************************************************************************
C Calculate z mean & z spread from the histogram:
       subroutine histspd(zhistm,zsprd)
c*********************************
      real zhistm,zsprd
c***********************************
      real z(500),f(500)
C given histogram file:
      integer i,n
      real sum,sum2,sumf
      real ff,tmp,tmp2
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
