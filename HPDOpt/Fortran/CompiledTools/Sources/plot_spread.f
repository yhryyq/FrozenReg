      program plotdw
c fortran program to generate data file for 2 D plot of results
c ifort plot_spread.f -o plot_spread.exe
c23456789012345678902234567890323456789042345678905234567890623456789072

      dimension x(6),y(6),js(2)
     1,iv2(2),nv(10),lv(10),jcase(10),icase(2,25),xall(10,3)
     
        LOGICAL :: exist1, exist2

       character*4 xname(10)
       integer isigv
       real spread, spreadRatio
       isigv = 0

c iptmm = Solution Method option code
c       = 1, use TAVA run
c       = 2, use direct computation of sigma
      INQUIRE (FILE="option_a.dat",EXIST=exist1)
      INQUIRE (FILE="option_l.dat", EXIST=exist2)
      
      if (exist1) then
          open(unit=4,file='option_a.dat',status='old')
          rewind(4)
          read(4,*) n1,n2,n3,n4,iptmm
          nopt2 = 1
      endif
  
c lab. data
c iptmm = Solution Method option code
c       = 1, use TAVA run
c       = 2, use direct computation of sigma
      if (exist2) then
          open(unit=4,file='option_l.dat',status='old')
          rewind(4)
          read(4,*) n1,n2,n3,isigv,n4,iptmm
          nopt2 = 2
      end if
      close(4)
c     exit without doing anything if the compuation method, iptmm has
c     a "2", meaning direct computation
      if (iptmm .eq. 2) go to 123
c read file "type.dat"
c nopt2 = type code
c       = 1, have analytical representation for z
c       = 2, have Lab data for zmean & zsigma
c       = 3, have Lab data for zmean only
      open(unit=3,file='type.dat')
      rewind(3)
      read(3,*) nopt2
      close(3)
c branch by type code
c      go to (17,19,19),nopt2
c  17 continue
c  analytical
c  file "v2.dat" contains
c        first line : nrv = # of DRV
c        second line : DRV id # with fixed level for plotting 2D results
c        continue above for total of nrv-2 lines 
      open(unit=3,file='v2.dat')
c iprt, iprt1 = print flag
c             = 0, no print
c             = 1, print 
      iprt=0
      iprt1=0
      ic=0
c initialize i1 & i2
      i1=1
      i2=2
c initialize iv2
      iv2(1)=i1
      iv2(2)=i2
      rewind(3)
c nrv = # of DRV
c read v2.dat"
      read(3,*) nrv
c read file "xlv3.dat" : bounds of the optimization region of design variables
c                        with alphabetic identifier
c xall(i,1) = lower bound
c xall(i,2) = mid
c xall(i,3) = higher bound
c xname(i) = alphabetic identifier
      open(unit=4,file='xlv3.dat')
      rewind(4)
c loop through all DRV
c read "xlv3.dat"
      do 27 i=1,nrv
      read(4,*) xall(i,1),xall(i,2),xall(i,3),xname(i)
c      if(iprt.eq.1) 
c     1write(6,*) xall(i,1),xall(i,2),xall(i,3),xname(i)
   27 continue
      close(4)
c close file "xlv3.dat"
c if nrv = 2 skip to 25
      if ( nrv.eq.2 ) go to 25
c do the following for nrv > 2
c file "lv2.dat" stores current fixed levels
c nv(i) = DRV id # with fixed level
c lv(i) = corresponding level #
      open(unit=4,file='lv2.dat')
      rewind(4)
c loop through DRV with fixed level
      do 10 i=1,nrv-2
c read "v2.dat"
      read(3,*) nv(i)
c read "lv2.dat"
      read(4,*) lv(i)
      inv=nv(i)
c      if(iprt.eq.1) 
c     1 write(6,*) ' ( ',xname(inv),' = level ',lv(i),' )'
   10 continue
      close(4)
c close file "lv2.dat
c i1 = first id # of DRV for 2D plotting
c i2 = second id # of DRV for 2D plotting
c iv2 = array stores i1 & i2
      jj=1
c loop through all DRV
      do 12 j=1,nrv
      ij=0
cc loop through DRV with fixed level
      do 11 i=1,nrv-2
      if(j.eq.nv(i)) go to 11
      ij=ij+1
   11 continue
cc end loop through DRV with fixed level
      if(ij.ne.nrv-2) go to 12 
c store DRV id # chosen for 2D plot
      iv2(jj)=j
      jj=jj+1
   12 continue
c end loop through all DRV
c i1 = first DRV id # chosen for plot
c i2 = second DRV id # chosen for plot
      i1=iv2(1)
      i2=iv2(2)
c      if(iprt.eq.1) 
c     1 write(6,*) ' i1 =',i1,'  i2 =',i2
   25 continue
      close(3)
c close file "v2.dat"
c ics = index of 1 or 2 pointed to iv2 for picking i1 or i2 as x axis
c       for 2 D plotting
      open(unit=4,file='vs.dat')
c read file "vs.dat"
c ics = flag for chosen x axis
c     = 1, chosen i1
c     = 2, chosen i2
      read(4,*) ics
      close(4)
c close file "vs.dat"
c j12 = id # of DRV as x axis
c j21 = id # of DRV as y axis
      j12=iv2(ics)
      isc=1
      if(ics.eq.1) isc=2
c isc = flag for y axis
c      if(iprt.eq.1) 
c     1 write(6,*) ' ics =',ics,'  isc =',isc
      j21=iv2(isc)
      open(unit=9,file='case.dat')
      rewind(9)
c      open(unit=4,file='case2.ans')
c      rewind(4)
c loop through all the combination of 5 level cases ( total = 5**nrv )
   20 continue
c ic = case count related to those two RV chosen to be plotted
      ic=ic+1
   21 continue
c jcase = current combination of level of DRV taking as fixed level
c read file "case.dat"
      read(9,*,end=30) (jcase(i),i=1,nrv)
      if (nrv.eq.2) go to 40
cc loop through all DRV of fixed level
      do 50 i=1,nrv-2
      j=nv(i)
      if(jcase(j).ne.lv(i)) go to 21
   50 continue
cc end loop through all DRV of fixed level
   40 continue
c icase = level combination of those two RV chosen to be plotted
      icase(1,ic)=jcase(i1)
      icase(2,ic)=jcase(i2)
c write file "case2.ans"
c      write(4,*) jcase(i1),jcase(i2)
c      if(iprt.eq.1) 
c     1 write(6,*) icase(1,ic),icase(2,ic),ic
      go to 20
   30 continue
c end loop through all the combination of 5 level cases ( total = 5**nrv )
c close file "case2.ans"
c      close(4)
c close file "case.dat"
      close(9)
c read 5 level results from file "lv5.ans" interpolated from 3 level solution 
      open(unit=4,file='lv5.ans',status='old')
      rewind(4)
      y0=1.e+10
      yend=-y0
c create 5 level results file "x25s.ans" from "lv5.ans", x25.ans has the sigma
c while x25s.ans has the spread
c "x25s.ans" contains the results of those two DRV to be ploted
      open(unit=7,file='x25s.ans')
      rewind(7)
c loop through 5 level for all DRV
      do 55 j=1,5**nrv
c read file "lv5.ans" according to analytical or lab data
c  sabina was 31,32,31
      go to (31,32,32),nopt2
   32 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
c jcase = array of level # for each DRV
      read(4,*) (jcase(i),i=1,nrv),zmean,xs,vs,sigma,zmin,zmax,sigmaRatio,spreadRatio
      write(6,*) ' zmean =',zmean,  ' zmin  = ',zmin, ' zmax  = ', zmax
      else
      read(4,*) (jcase(i),i=1,nrv),zmean,xs,vs,sigma
      zp3=zmean+3.*sigma
      zm3=zmean-3.*sigma
      endif
      go to 35
   31 continue
c     Analytical
      if(iptmm.eq.1) then
      read(4,*) (jcase(i),i=1,nrv),zmean,sigma,zmin,zmax,sigmaRatio,spreadRatio
      write(6,*) ' zmean =',zmean,  ' zmin  = ',zmin, ' zmax  = ', zmax
      else
      read(4,*) (jcase(i),i=1,nrv),zmean,sigma
      zp3=zmean+3.*sigma
      zm3=zmean-3.*sigma
      endif
   35 continue
c      if(iprt1.eq.1) write(6,*) zmean,sigma
c save minium in y0
c save maxium in yend
c      y0=amin1(y0,zp3,zm3)
c      yend=amax1(yend,zm3,zp3)
      if(nrv.eq.2) go to 56
cc loop through all the DRV with fixed level
      do 57 i=1,nrv-2
c jj = fixed DRV id #
      jj=nv(i)
c skip if it is not the current level #
      if(jcase(jj).ne.lv(i)) go to 55
   57 continue
cc end loop through all the DRV with fixed level
   56 continue
c every one matches do the following
c j1, j2 = level # chosen to have 2D plot
      j1=jcase(i1)
      j2=jcase(i2)
c save mean and spread
c      xmean(j1,j2)=zmean
c      xspread(j1,j2)=spread
c
c write file "x25s.ans"
      spread = zmax - zmin
      write(7,1000) j1,j2,zmean,spread, zmin, zmax
1000  format( 5x, i5, 5x, i5, f10.5, f10.5, f10.5, f10.5 )
c save j1, j2
      js(1)=j1
      js(2)=j2
c only save level of 1,3 & 5
c if mean & sigma or mean only
   55 continue
c end loop through 5 level for all DRV
c close file "x25s.ans"
      close(7)
c close file "lv5.ans"
      close(4)
123   continue
      stop
      end

    
     
    
     
