      program plotdw
c fortran program to generate data file for 2 D plot of results
c ifort plot_new.f -o plot_new.exe
c23456789012345678902234567890323456789042345678905234567890623456789072

      dimension ixx(4),jyy(4),iixx(4),jjyy(4),x(6),y(6),js(2)
     1,iv2(2),nv(10),lv(10),jcase(10),icase(2,25),xall(10,3)
     2,z1(3,3),z2(3,3),z3(3,3),xxs(3,3),yys(3,3),coef(3)
     3,xmean(25,25),xsig(25,25)
      character*4 xname(10)
c      call getarg(1,iptmm)
c      open(unit=8,file='mean_sigma.dat')
c read file "target.dat"
c iptmd = constraint flag
c       = 1, z > target
c       = 2, z < target
c       = 3, target1 < z < target2
c       = 4, target1 < zmean < target2
c target = target value of constraint
c offset = offset of target value if applicable
      open(unit=3,file='target.dat')
      rewind(3)
      read(3,*) iptmd,target,offset
      close(3)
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
      go to (17,19,19),nopt2
   17 continue
c analytical
c iptmm = Solution Method option code
c       = 1, use TAVA run
c       = 2, use directory integration
      open(unit=4,file='option_a.dat',status='old')
      rewind(4)
      read(4,*) n1,n2,n3,n4,iptmm
      go to 23
   19 continue
c lab. data
c iptmm = Solution Method option code
c       = 1, use TAVA run
c       = 2, use directory integration of sigma
      open(unit=4,file='option_l.dat',status='old')
      rewind(4)
      read(4,*) n1,n2,n3,isigv,n4,iptmm
   23 continue
      close(4)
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
      if(iprt.eq.1) 
     1write(6,*) xall(i,1),xall(i,2),xall(i,3),xname(i)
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
      if(iprt.eq.1) 
     1 write(6,*) ' ( ',xname(inv),' = level ',lv(i),' )'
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
      if(iprt.eq.1) 
     1 write(6,*) ' i1 =',i1,'  i2 =',i2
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
      if(iprt.eq.1) 
     1 write(6,*) ' ics =',ics,'  isc =',isc
      j21=iv2(isc)
      open(unit=9,file='case.dat')
      rewind(9)
      open(unit=4,file='case2.ans')
      rewind(4)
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
      write(4,*) jcase(i1),jcase(i2)
      if(iprt.eq.1) 
     1 write(6,*) icase(1,ic),icase(2,ic),ic
      go to 20
   30 continue
c end loop through all the combination of 5 level cases ( total = 5**nrv )
c close file "case2.ans"
      close(4)
c close file "case.dat"
      close(9)
c read 5 level results from file "lv5.ans" interpolated from 3 level solution 
      open(unit=4,file='lv5.ans',status='old')
      rewind(4)
      y0=1.e+10
      yend=-y0
c create 5 level results file "x25.ans" from "lv5.ans"
c "x25.ans" contains the results of those two DRV to be ploted
      open(unit=7,file='x25.ans')
      rewind(7)
c loop through 5 level for all DRV
      do 55 j=1,5**nrv
c read file "lv5.ans" according to analytical or lab data
c  sabina was 31,32,31
      go to (31,32,333),nopt2
   32 continue
      if(isigv.ne.0 .and. iptmm.eq.1) then
c jcase = array of level # for each DRV
      read(4,*) (jcase(i),i=1,nrv),zmean,xs,vs,sigma,zm3,zp3
c     write (6,*) ' expect 6 nos , from 32'
      else
      read(4,*) (jcase(i),i=1,nrv),zmean,xs,vs,sigma
c     write (6,*) ' expect 4 nos, from 32 '
      zp3=zmean+3.*sigma
      zm3=zmean-3.*sigma
      endif
      go to 35
   31 continue
      if(iptmm.eq.1) then
c     sabina  had commented out
      read(4,*) (jcase(i),i=1,nrv),zmean,sigma,zm3,zp3
c      write (6,*) ' expect 4 nos, from 31 '
      else
      read(4,*) (jcase(i),i=1,nrv),zmean,sigma
c      write (6,*) ' expect 2 nos  from 31 '
      zp3=zmean+3.*sigma
      zm3=zmean-3.*sigma
      endif
c     sabina adds for CC expect 3 nos case
      go to 35
  333 if(iptmm.eq.1) then
c     sabina  had commented out
      read(4,*) (jcase(i),i=1,nrv),zmean,sigma,zm3
c      write (6,*) ' expect 3 nos, from 333 '
      zp3=zmean+3.*sigma
      else
      read(4,*) (jcase(i),i=1,nrv),zmean,sigma
c     write (6,*) ' expect 2 nos  from 333 '
      zp3=zmean+3.*sigma
      zm3=zmean-3.*sigma
      endif
   35 continue
c      if(iprt1.eq.1) write(6,*) zmean,sigma
c save minium in y0
c save maxium in yend
      y0=amin1(y0,zp3,zm3)
      yend=amax1(yend,zm3,zp3)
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
c save mean and sigma
      xmean(j1,j2)=zmean
      xsig(j1,j2)=sigma

c write file "x25.ans"
      write(7,1000) j1,j2,zmean,sigma,zm3,zp3
1000  format( 5x, i5, 5x, i5, f10.5, f10.5, f10.5, f10.5 )
c save j1, j2
      js(1)=j1
      js(2)=j2
c only save level of 1,3 & 5
      if((j1-j1/2*2).eq.0) go to 55
      if((j2-j2/2*2).eq.0) go to 55
c jlv = level index of x axis
c ilv = level index of y axis
c convert 1, 3 or 5 [js(isc) or js(isc)] to 1, 2, or 3 (jlv or ilv)
      jlv=js(ics)-js(ics)/2
      ilv=js(isc)-js(isc)/2
c store according to analytic, lab data of mean & sigma or mean only
      if(iptmd-2) 71,72,73
   71 continue
      z1(jlv,ilv)=zm3
      z2(jlv,ilv)=zmean
      z3(jlv,ilv)=zp3
      write(1,*) xall(j12,jlv),zm3,xall(j21,ilv),jcase(i1),jcase(i2),jlv
     1,ilv
      write(2,*) xall(j12,jlv),zmean,xall(j21,ilv)
      write(3,*) xall(j12,jlv),zp3,xall(j21,ilv)
      go to 75
   72 continue
      z1(jlv,ilv)=zp3
      z2(jlv,ilv)=zmean
      z3(jlv,ilv)=zm3
      write(1,*) xall(j12,jlv),zp3,xall(j21,ilv),jcase(i1),jcase(i2),jlv
     1,ilv
      write(2,*) xall(j12,jlv),zmean,xall(j21,ilv)
      write(3,*) xall(j12,jlv),zm3,xall(j21,ilv)
      go to 75
   73 continue
      z1(jlv,ilv)=zmean
      z2(jlv,ilv)=zm3
      z3(jlv,ilv)=zp3
      write(1,*) xall(j12,jlv),zmean,xall(j21,ilv),jcase(i1),jcase(i2),
     1jlv,ilv
      write(2,*) xall(j12,jlv),zm3,xall(j21,ilv)
      write(3,*) xall(j12,jlv),zp3,xall(j21,ilv)
   75 continue
c save the coordinates
      xxs(jlv,ilv)=xall(j12,jlv)
      yys(jlv,ilv)=xall(j21,ilv)
   55 continue
c end loop through 5 level for all DRV
c close file "x25.ans"
      close(7)
c close file "lv5.ans"
      close(4)
      if(iprt.eq.1) then
      write(6,*) '@    xaxis  label "',xname(j12),'"'
      write(6,*) '@    xaxis  label "',xname(i1),' ( level )"'
      write(6,*) '@    yaxis  label "',xname(i2),' ( level )"'
      endif
      open(unit=4,file='z5.dat')
      rewind(4)
c write file "z5.dat" : start and end point of z curve
c                       used to put a symbol at start and end of z curve
      do 101 i = 1,3
      ks = 9 + i
      write(4,1405)'@target G0.S',ks
 1405 format(a12,i2)
      write(4,1402)'@type xy'
      write(4,*) xxs(1,i),z1(1,i)
      write(4,*) xxs(3,i),z1(3,i)
      if(iprt.eq.1) 
     1 write(6,*) xxs(1,i),xxs(3,i),z1(1,i),z1(3,i)
 1400 format(a1)
      write(4,1400) '&'
  101 continue
      do 102 i = 1,3
      ks = 12 + i
      write(4,1405)'@target G0.S',ks
      write(4,1402)'@type xy'
      write(4,*) xxs(1,i),z2(1,i)
      write(4,*) xxs(3,i),z2(3,i)
      if(iprt.eq.1) 
     1 write(6,*) xxs(1,i),xxs(3,i),z2(1,i),z2(3,i)
      write(4,1400) '&'
  102 continue
      do 111 i = 1,3
      ks = 15 + i
      write(4,1405)'@target G0.S',ks
      write(4,1402)'@type xy'
      write(4,*) xxs(1,i),z3(1,i)
      write(4,*) xxs(3,i),z3(3,i)
      if(iprt.eq.1) 
     1 write(6,*) xxs(1,i),xxs(3,i),z3(1,i),z3(3,i)
      write(4,1400) '&'
  111 continue
      close(4)
c close file "z5.dat"
      open(unit=1,file='z1.dat')
      rewind(1)
      open(unit=2,file='z2.dat')
      open(unit=3,file='z3.dat')
      rewind(2)
      rewind(3)
      do 115 i=1,3
      if(iprt.eq.1) 
     1write(6,*) '@','legend string ',i,' "',xname(j21),'=',xall(j21,i),
     2xall(j21,i),'"'
c compute the coeficient of 3 points polynomial fit or first group 
      call polyfit(xxs(1,i),z1(1,i),coef)
c expand 3 points to 21 points curve and save results in file "z1.dat"
      call expand(xxs(1,i),coef,21,1,i)
c compute the coeficient of 3 points polynomial fit or second group
      call polyfit(xxs(1,i),z2(1,i),coef)
c expand 3 points to 21 points curve and save results in file "z2.dat"
      call expand(xxs(1,i),coef,21,2,i)
c compute the coeficient of 3 points polynomial fit or third group
      call polyfit(xxs(1,i),z3(1,i),coef)
c expand 3 points to 21 points curve and save results in file "z3.dat"
      call expand(xxs(1,i),coef,21,3,i)
  115 continue
      close(1)
c close file "z1.dat"
      close(2)
c close file "z2.dat"
      close(3)
c close file "z3.dat"
      if(iprt1.eq.1) write(6,*) xall(j12,1),xall(j12,2),xall(j12,3)
      delx=xall(j12,2)-xall(j12,1)
      x0=xall(j12,1)-delx
      xend=xall(j12,3)+(delx+delx)
      if(iprt1.eq.1) write(6,*) ' x0,xend = ',x0,xend
      xt=(xend-x0)/5
      xst=0.5*xt
      open(unit=4,file='z4.dat')
      rewind(4)
c write file "z4.dat" : the target limit line by the target type
      if ( iptmd-2 ) 91,92,93
   93 continue
c iptmd > 2, draw two lines to define the target limits
      target1=target-offset
      target2=target+offset
      y0=amin1(y0,target1,target2)
      yend=amax1(yend,target1,target2)
      write(4,1401)'@target G0.S9'
1401  format(a13)
      write(4,1402)'@type xy'
1402  format(a8)
      write(4,*) x0,target1
      write(4,*) xall(j12,3),target1
      write(4,1400) '&'
      write(4,1403)'@target G0.S10'
1403  format(a14)
      write(4,1402)'@type xy'
      write(4,*) x0,target2
      write(4,*) xall(j12,3),target2
      write(4,1400) '&'
c123456789012345678902234567890323456789042345678905234567890623456789072
      if(iprt.eq.1) then
      if ( iptmd.eq.3 ) then
      write(6,*) '@subtitle "Internal & External Noises Considered   ( 
     1constraint : ',target1,' < z < ',target2,')"'
      write(6,*) '@', 'subtitle " ( constraint : ',target1,' < z < ',
     1target2,')"'
      else
      write(6,*) '@subtitle "Internal & External Noises Considered   ( 
     1 constraint : ',target1,' < zmean < ',target2,')"'
      write(6,*) '@subtitle " ( constraint : ',target1,' < zmean < ',
     1target2,')"'
      endif
      endif
      go to 94
   92 continue
c iptm = 2, draw one line to define target limit
      target1=target
      y0=amin1(y0,target1)
      yend=amax1(yend,target1)
      write(4,1401)'@target G0.S9'
      write(4,1402)'@type xy'
      write(4,*) x0,target1
      write(4,*) xall(j12,3),target1
      write(4,1400) '&'
      if(iprt.eq.1) then 
      write(6,*) '@subtitle "Internal & External Noises Considered   ( 
     1 constraint : z < ',target1,')"'
      write(6,*) '@subtitle " ( constraint : z < ',target1,')"'
      endif
      go to 94
   91 continue
c iptmd = 1, draw one line to define target limit
      target2=target
      y0=amin1(y0,target2)
      yend=amax1(yend,target2)
      write(4,1401)'@target G0.S9'
      write(4,1402)'@type xy'
      write(4,*) x0,target2
      write(4,*) xall(j12,3),target2
      write(4,1400) '&'
      if(iprt.eq.1) then
      write(6,*) '@subtitle "Internal & External Noises Considered ( 
     1constraint : z > ',target2,')"'
      write(6,*) '@subtitle " ( constraint : z > ',target2,')"'
      endif
   94 continue
      close(4)
c close file "z4.dat"
      dely=0.25*(yend-y0)
      idy=dely
      if(iprt1.eq.1) 
     1 write(6,*) ' y0 = ',y0,'  yend = ',yend,' idy = ',idy
      ifc=0
   99 continue
      if(idy.eq.0) then
      ifc=ifc+1
      idy=(10**ifc)*dely
      go to 99
      endif
      isy0=y0
      isyend=yend
      sy0=y0
      syend=yend
      if(iprt1.eq.1) 
     1 write(6,*) ' y0 = ',y0,'  yend = ',yend,' ifc = ',ifc
      iy0=(y0-dely)*10**ifc 
      iyend=(yend+dely)*10**ifc
      if(iprt1.eq.1) 
     1 write(6,*) ' iy0 = ',iy0,' iyend =',iyend

      if ( iabs(iy0).ge.5 .or. iabs(iyend).ge.5 ) then
      iy0=iy0/5*5
      iyend=iyend/5*5
      iyt=(iyend-iy0)/5
      if(iy0.ge.isy0) iy0=iy0-iyt
      if(iyend.le.isyend) iyend=iyend+iyt
      endif

      y0=float(iy0)/10**ifc
      yend=float(iyend)/10**ifc
      if(iprt1.eq.1) then
      write(6,*) ' iy0 = ',iy0,'  iyend = ',iyend
      write(6,*) ' y0 = ',y0,'  yend = ',yend
      endif
      idg1=0
      idg2=0
  135 continue
      iy0=iy0/10
      if(iy0.eq.0) go to 134
       idg1=idg1+1
       go to 135
  134 continue
      iyend=iyend/10
      if(iyend.eq.0) go to 136
      idg2=idg2+1
      go to 134
  136 continue
      if (idg1.ne.0.and.abs(y0).gt.100.0) then
      iy0=y0/10**idg1
      iy0=iy0*10**idg1
      y0=iy0
      endif
      if(idg2.ne.0.and.abs(yend).gt.100.0) then
      iyend=yend/10**idg2
      iyend=iyend*10**idg2
      yend=iyend
      endif
      if(iprt1.eq.1) then
      write(6,*) ' idg1 = ',idg1,' idg2  = ',idg2
      write(6,*) ' iy0  = ',iy0,'  iyend = ',iyend
      write(6,*) ' sy0  = ',sy0,'  syend = ',syend
      write(6,*) ' y0   = ',y0,'   yend  = ',yend
      endif
      yt=(yend-y0)/5
  132 continue
      if(yend.gt.syend) go to 131
      yend=yend+yt
      go to 132
  131 continue
      if(y0.lt.sy0) go to 133
      y0=y0-yt
      go to 131
  133 continue
      if(iprt1.eq.1) then
      write(6,*) ' y0 = ',y0,'  yend = ',yend
      endif
      yt=(yend-y0)/5
      yst=0.5*yt
      open(3,file='wd.txt')
      rewind(3)
c write file "wd.txt" : define "world" for xmgrace plot of z
 1012 format (a16,f16.6)
      write(3,1012) '@    world xmin ',x0
      write(3,1012) '@    world xmax ',xend
      write(3,1012) '@    world ymin ',y0
      write(3,1012) '@    world ymax ',yend
      close(3)
c close file "wd.txt"
c      open(3,file='xtick.txt')
c      write(3,*) '    xaxis  tick major ',xt
c      write(3,*) '    xaxis  tick minor ',xst
c      close(3)
      open(3,file='ytick.txt')
c write file "ytick.txt" : define "tick" of y axis for xmgrace plot of z
 1013 format (a23,f16.6)
      write(3,1013) '@    yaxis  tick major ',yt
      write(3,1013) '@    yaxis  tick minor ',yst
      close(3)
c close file "ytic.txt"
      open(1,file='stxy1.txt')
      open(2,file='stxy2.txt')
      open(3,file='stxy3.txt')

      rewind(1)
      rewind(2)
      rewind(3)

      vymin=0.15
      vymax=0.85
      vy=vymin+(vymax-vymin)/(yend-y0)*(z1(3,2)-y0)
c write file "stxy1.txt" : define y location of "string" for "z1.dat" 
 1011 format(a18,f16.6)
      write(1,1011) '@    string 0.623,',vy
      vy=vymin+(vymax-vymin)/(yend-y0)*(z2(3,2)-y0)
c write file "stxy2.txt" : define y location of "string" for "z2.dat"
      write(2,1011) '@    string 0.623,',vy
c write file "stxy3.txt" : define y location of "string" for "z3.dat"
      vy=vymin+(vymax-vymin)/(yend-y0)*(z3(3,2)-y0)
      write(3,1011) '@    string 0.623,',vy
      close(1)
c close file "stxy1.txt"
      close(2)
c close file "stxy2.txt"
      close(3)
c close file "stxy3.txt"
      open(1,file='stc1.txt')
      open(2,file='stc2.txt')
      open(3,file='stc3.txt')
c  linestyle file
      open(5,file='linestyle.txt')
      rewind(1)
      rewind(2)
      rewind(3)
      rewind(5)
c create contents of "string" by type code
      go to (22,33,33),nopt2
   22 continue
c analytical
      if(iptmm.eq.1) then
c for tava run : write "string" files for xmgrace plot
      call wrt3(iptmd)
      else
c for direct computation of sigma : write "string" files for xmgrace plot
      call wrt1(iptmd)
      endif
      go to 44
   33 continue
c lab data
      if(isigv.ne.0 .and. iptmm.eq.1) then
c for mean only and tava run : write "string" files for xmgrace plot
      call wrt3(iptmd)
      else
c the rest : write "string" files for xmgrace plot
      call wrt2(iptmd)
      endif
   44 continue
      close(1)
c close file "stc1.txt"
      close(2)
c close file "stc2.txt"
      close(3)
c close file "stc3.txt"
      close(5)
c close file "linestyle.txt"
      ic=ic-1
      open(unit=4,file='ncs2.ans')
      rewind(4)
c write file "ncs2.ans" : # of cases satisfy constraint
      write(4,*) ic
      close(4)
c close file "ncs2.ans"
      if(iprt.eq.1) 
     1write(6,*) ' ic =',ic
c skip to statement 123, if no case or all cases satisfy constraint
      if( ic.eq.0 .or. ic.eq.25 ) go to 123
c for other cases do the following
      ixt=0
c loop through 16 square of 5x5 level 2 D graphic 
c i index of x coordinate
c j index of y coordinate
      do 100 i=1,4
      do 200 j=1,4
      idd=0
      ij=0
      ijs=0
      zm=0.0
      zs=0.0
cc loop through the four corner of each square
      do 110 ix=1,2
      do 210 jy=1,2
c ij : local corner id #
c ij = 1 : corner 1
c ij = 2 : corner 2
c ij = 3 : corner 3
c ij = 4 : corner 4
c ixx, iyy = local coodinate of corner
c iixx, jjyy = global coordinate 0f corner ( level # )
      ij=ij+1
      iix=ix+i-1
      jjy=jy+j-1
      ixx(ij)=ix
      jyy(ij)=jy
      iixx(ij)=iix
      jjyy(ij)=jjy
c total of zmean in a square
c total of sigma of a square
      zm=zm+xmean(iix,jjy)
      zs=zs+xsig(iix,jjy)
      if(iprt.eq.1) 
     1write(6,*) iixx(ij),jjyy(ij),ic
c check how many corner ( level # ) satisfy constraint requirement
c ic = # of cases satisfy constraint requirement
c icase(1,k) = level # in x direction
c icase(2,k) = level # in y direction
      do 220 k=1,ic
      if(iixx(ij).ne.icase(1,k).or.jjyy(ij).ne.icase(2,k)) go to 220
c both agree do the following
c idd = # corners agree
      idd=idd+1
c ijs = total on corner id #
      ijs=ijs+ij
      id=ij
  220 continue
  210 continue
  110 continue
cc end loop through the four corner of each square
       if(iprt.eq.1) then
      do 120 ij=1,4
      write(6,*) '(',ixx(ij),jyy(ij),')','  (',iixx(ij),jjyy(ij),')'
  120 continue
       endif
c add 1 to idd
       idd=idd+1
c branch by "idd"
       go to (500,501,502,503,504),idd
  500 continue
c none
       id=ijs
      if(iprt.eq.1) 
     1 write(6,*) 'idd =',idd,' id =',id
       go to 200
  501 continue
c one
      id=ijs
      if(iprt.eq.1) 
     1  write(6,*) 'idd =',idd,' id =',id
      call one(id,iixx,jjyy,x,y)
       go to 510
  502 continue
c two
      if(iprt.eq.1) 
     1  write(6,*) 'ijs =',ijs,'  id =',id
      if( ijs.eq.5 ) then
c if the two corner points are oppsite to each other ( ijs = 5 )
c zm = average of zmean, zmean of center point
c zs = average of sigma, sigma of center point
        zm=0.25*zm
        zs=0.25*zs
        zp3=zm+3.*zs
        zm3=zm-3.*zs
c id2 = center point constraint requirement flag
c     = 1, center point does not satisfy constraint requirement
c     = 2, center point does satisfy constraint requirement
        id2=1
c branch by the constraint flag to switch constraint requirement flag
c iptmd = 1, z > target
c       = 2, z < target
c       = 3, target1 < z < target2
c       = 4, target1 < zmean < target2
        go to (151,152,153,154),iptmd
  151 continue
      if (zm3 .gt. target ) id2 = 2
      go to 155
  152 if(zp3.lt.target) id2 = 2
      go to 155
  153 continue
      if(zm3 .gt. target1 .and. zp3 .lt. target2 ) id2=2
      go to 155
  154 continue
      if (zm .gt. target1 .and. zm .lt. target2 ) id2 = 2
  155 continue
      if(id2.eq.2) then
c if id2 = 2, do the following
c             center point does satisfy constraint requirement
        if( id.eq.1.or.id.eq.4) then
cc if corner id # is 1 or 4, do the following
c set id = 2 and then 3, construct as two three corner points boundarys
        id=2
        call three(id,iixx,jjyy,x,y)
        call wrt(x,y,ics)
        id=3
        call three(id,iixx,jjyy,x,y)
        else
cc if corner id # is 2 or 3, do the following
c set id = 1 and then 4, construct as two three corner points boundarys
        id=1
        call three(id,iixx,jjyy,x,y)
        call wrt(x,y,ics)
        id=4
        call three(id,iixx,jjyy,x,y)
        endif
       else
c if id2 = 1, do the following
        if( id.eq.1.or.id.eq.4) then
cc if corner id # is 1 or 4, do the following
c set id = 1 and then 4, construct as two one corner point boundarys
        id=1
        call one(id,iixx,jjyy,x,y)
        call wrt(x,y,ics)
        id=4
        call one(id,iixx,jjyy,x,y)
        else
cc if corner id # is 2 or 3, do the following
c set id = 2 and then 3, construct as two one corner point boundarys
        id=2
        call one(id,iixx,jjyy,x,y)
        call wrt(x,y,ics)
        id=3
        call one(id,iixx,jjyy,x,y)
        endif
      endif
      else
c if the two corner points are not oppsite to each other ( ijs not = 5 )
      id1=ijs-2
c id = 1 : with corner 1 & 2, ijs = 3
c id = 2 : with corner 1 & 3, ijs = 4
c id = 3 : with corner 2 & 4, ijs = 6
c id = 4 : with corner 3 & 4, ijs = 7
      id=id1-id1/3
      if(iprt.eq.1) 
     1  write(6,*) 'idd =',idd,' id =',id
c construct boundary line with two corner points on one side
      call two(id,iixx,jjyy,x,y)
      endif
      go to 510
  503 continue
c three corners satisfy the constraint requirement
c id = 1 : with three corners except corner 1, ijs = 9
c id = 2 : with three corners except corner 2, ijs = 8
c id = 3 : with three corners except corner 3, ijs = 7
c id = 4 : with three corners except corner 4, ijs = 6
      id=10-ijs
      if(iprt.eq.1) 
     1  write(6,*) 'idd =',idd,' id =',id
c construct three corner points boundary
      call three(id,iixx,jjyy,x,y)
      go to 510
  504 continue
c all
      id=ijs
      if(iprt.eq.1) 
     1  write(6,*) 'idd =',idd,' id =',id
      go to 200
  510 continue
c      write(6,*) 'id   x        y'
c save boundary line and arrow for 2 D plot
c ics = option code
c     = 1, regular x y plot
c     = 2, reverse y x plot
      call wrt(x,y,ics)
cccccccccc remove bound.ans
c ixt = count on boundary lines
c      ixt=ixt+1
c      ix1=ixt+ixt-1
c      ix2=ix1+1
c save all boundary lines
c      xtc(ix1)=x(1)
c      xtc(ix2)=x(2)
c      ytc(ix1)=y(1)
c      ytc(ix2)=y(2)
  200 continue
  100 continue
c end loop through 16 square of 5x5 level 2 D graphic
c      call conden(xtc,ytc,ix2)
  123 continue
      stop
      end
      subroutine one(id,ix,iy,x,y)
c construct boundary line with one corner point
c corner 1 : coordinates ( 0, 0 )
c corner 2 : coordinates ( 0, 1 )
c corner 3 : coordinates ( 1, 0 )
c corner 4 : coordinates ( 1, 1 )
      dimension ix(1),iy(1),x(1),y(1)
c id = 1 : with corner 1
c id = 2 : with corner 2
c id = 3 : with corner 3
c id = 4 : with corner 4
c construct boundary line
c branch to 1,2,3 or 4 by "id"
      go to (1,2,3,4),id
c [x(1),y(1)] to [x(2),y(2)] : boundary line
    1 continue
      x(1)=ix(1)
      y(1)=iy(1)+0.5
      x(2)=ix(1)+0.5
      y(2)=iy(1)
      xx=ix(1)
      yy=iy(1)
      go to 5
    2 continue
      x(1)=ix(1)
      y(1)=iy(1)+0.5
      x(2)=ix(1)+0.5
      y(2)=iy(2)
      xx=ix(1)
      yy=iy(2)
      go to 5
    3 continue
      x(1)=ix(1)+0.5
      y(1)=iy(1)
      x(2)=ix(3)
      y(2)=iy(1)+0.5
      xx=ix(3)
      yy=iy(1)
      go to 5
    4 continue
      x(1)=ix(1)+0.5
      y(1)=iy(2)
      x(2)=ix(3)
      y(2)=iy(1)+0.5
      xx=ix(3)
      yy=iy(2)
    5 continue
c [x(3),y(3)] to [x(4),y(4)] to [x(5),y(5)] to [x(6),y(6)] : arrow
c arrow pointed toward the corner indexed by the "id" # 
      x(3)=0.5*(x(1)+x(2))
      y(3)=0.5*(y(1)+y(2))
      x(4)=0.5*(xx+x(3))
      y(4)=0.5*(yy+y(3))
      xx=0.5*(x(1)+x(3))
      yy=0.5*(y(1)+y(3))
      x(5)=0.5*(x(4)+xx)
      y(5)=0.5*(y(4)+yy)
      xx=0.5*(x(2)+x(3))
      yy=0.5*(y(2)+y(3))
      x(6)=0.5*(x(4)+xx)
      y(6)=0.5*(y(4)+yy)
      return
      end
      subroutine three(id,ix,iy,x,y)
c construct boundary line with three corner points
c corner 1 : coordinates ( 0, 0 )
c corner 2 : coordinates ( 0, 1 )
c corner 3 : coordinates ( 1, 0 )
c corner 4 : coordinates ( 1, 1 )
      dimension ix(1),iy(1),x(1),y(1)
c id = 1 : with three corners except corner 1
c id = 2 : with three corners except corner 2
c id = 3 : with three corners except corner 3
c id = 4 : with three corners except corner 4
c construct boundary line
c branch to 1,2,3 or 4 by "id"
      go to (1,2,3,4),id
c [x(1),y(1)] to [x(2),y(2)] : boundary line
    1 continue
      x(1)=ix(1)
      y(1)=iy(1)+0.5
      x(2)=ix(1)+0.5
      y(2)=iy(1)
      go to 5
    2 continue
      x(1)=ix(1)
      y(1)=iy(1)+0.5
      x(2)=ix(1)+0.5
      y(2)=iy(2)
      go to 5
    3 continue
      x(1)=ix(1)+0.5
      y(1)=iy(1)
      x(2)=ix(3)
      y(2)=iy(1)+0.5
      go to 5
    4 continue
      x(1)=ix(1)+0.5
      y(1)=iy(2)
      x(2)=ix(3)
      y(2)=iy(1)+0.5
    5 continue
c [x(3),y(3)] to [x(4),y(4)] to [x(5),y(5)] to [x(6),y(6)] : arrow
c arrow pointed toward the corner opposite to the corner indexed by
c the "id" #
      x(3)=0.5*(x(1)+x(2))
      y(3)=0.5*(y(1)+y(2))
      xx=ix(1)+0.5
      yy=iy(1)+0.5
      x(4)=0.5*(xx+x(3))
      y(4)=0.5*(yy+y(3))
      xx=0.5*(x(1)+x(3))
      yy=0.5*(y(1)+y(3))
      x(5)=0.5*(x(4)+xx)
      y(5)=0.5*(y(4)+yy)
      xx=0.5*(x(2)+x(3))
      yy=0.5*(y(2)+y(3))
      x(6)=0.5*(x(4)+xx)
      y(6)=0.5*(y(4)+yy)
      return
      end
      subroutine two(id,ix,iy,x,y)
c construct boundary line with two corner points on one side
c corner 1 : coordinates ( 0, 0 )
c corner 2 : coordinates ( 0, 1 )
c corner 3 : coordinates ( 1, 0 )
c corner 4 : coordinates ( 1, 1 )
      dimension ix(1),iy(1),x(1),y(1)
c id = 1 : with corner 1 & 2
c id = 2 : with corner 1 & 3
c id = 3 : with corner 2 & 4
c id = 4 : with corner 3 & 4 
c construct boundary line
c branch to 1,2,3 or 4 by "id"
      go to (1,2,3,4),id
c [x(1),y(1)] to [x(2),y(2)] : boundary line
    1 continue
      x(1)=ix(1)+0.5
      y(1)=iy(1)
      x(2)=x(1)
      y(2)=iy(2)
      xx=ix(1)
      yy=iy(1)+0.5
      go to 5
    2 continue
      x(1)=ix(1)
      y(1)=iy(1)+0.5
      x(2)=ix(3)
      y(2)=y(1)
      xx=ix(1)+0.5
      yy=iy(1)
      go to 5
    3 continue
      x(1)=ix(1)
      y(1)=iy(1)+0.5
      x(2)=ix(3)
      y(2)=y(1)
      xx=ix(1)+0.5
      yy=iy(2)
      go to 5
    4 continue
      x(1)=ix(1)+0.5
      y(1)=iy(1)
      x(2)=x(1)
      y(2)=iy(2)
      xx=ix(3)
      yy=iy(1)+0.5
    5 continue
c [x(3),y(3)] to [x(4),y(4)] to [x(5),y(5)] to [x(6),y(6)] : arrow
c arrow pointed toward the line with the two corner indexed by the "id" #
      x(3)=0.5*(x(1)+x(2))
      y(3)=0.5*(y(1)+y(2))
      x(4)=0.5*(xx+x(3))
      y(4)=0.5*(yy+y(3))
      xx=0.5*(x(1)+x(3))
      yy=0.5*(y(1)+y(3))
      x(5)=0.5*(x(4)+xx)
      y(5)=0.5*(y(4)+yy)
      xx=0.5*(x(2)+x(3))
      yy=0.5*(y(2)+y(3))
      x(6)=0.5*(x(4)+xx)
      y(6)=0.5*(y(4)+yy)
      return
      end
      subroutine wrt(x,y,ics)
c ics = option code
c     = 1, regular x y
c     = 2, reverse y x
c save boundary line and arrow for plotting
c stored in file "plot.dat" when executing plot_new.exe
      dimension x(1),y(1)
      write(6,1001)'@target G0.S0'
1001  format(a13)
      write(6,1002)'@type xy'
1002  format(a8)
      go to (1,2),ics
    1 continue    
      do 130 ij=1,6
      write(6,*) x(ij),y(ij)
  130 continue
      go to 3
    2 continue
      do 140 ij=1,6
      write(6,*) y(ij),x(ij)
  140 continue
    3 continue
      go to (11,12),ics
   11 continue
      write(6,*) x(4),y(4)
      go to 13
   12 continue
      write(6,*) y(4),x(4)
   13 continue
      write(6,1003)'&'
1003  format(a1)
      return
      end
      subroutine polyfit(x,y,c)
c compute coefficient c(1) c(2) & c(3) of quadratic fit
c with c(1)*x**2+c(2)*x+c(3) = y of the three points stored in x & y
      dimension x(1),y(1),c(1)
c      write(6,*) ' x =',x(1),x(2),x(3)
c      write(6,*) ' y =',y(1),y(2),y(3)
      y21=y(2)-y(1)
      x21=x(2)-x(1)
      yx21=y21/x21
      c(1)=((y(3)-y(1))/(x(3)-x(1))-yx21)/(x(3)-x(2))
      c(2)=yx21-c(1)*(x(2)+x(1))
      c(3)=y(1)-x(1)*(c(1)*x(1)+c(2))
      return
      end
      subroutine expand(x,coef,n,iu,k)
c expand 3 point to n point by quadratic fit
c for ploting z vs the chosen DRV as x axis
      dimension x(1),coef(1)
      j = ( iu - 1 ) * 3 + ( k - 1 )
      write(iu,1001)'@target G0.S',j
1001  format(a12,i1)
      write(iu,1002)'@type xy'
1002  format(a8)
      del=(x(3)-x(1))/(n-1)
      xx=x(1)
      do 100 i=1,n
      yy=coef(3)+xx*(coef(2)+xx*coef(1))
      write(iu,*) xx,yy
      xx=xx+del
  100 continue
 1000 format(a1)
      write(iu,1000) '&'
      return
      end
      subroutine wrt1(iptmd)
c iptmd = constraint flg
c       = 1, z > target
c       = 2, z < target
c       = 3, target1 < z < target2
c       = 4, target1 < zmean < target2
c create string for 2-D z plot parameter file
      if(iptmd-2) 22,33,44
   22 continue
 1010 format(a8)
 1011 format(a16)
      write(1,1010) '-3 Sigma'
      write(2,1010) '   Mean '
      write(3,1010) '+3 Sigma'
      write(5,1011)  '@ s0 linestyle 5'
      write(5,1011)  '@ s1 linestyle 5'
      write(5,1011)  '@ S2 linestyle 5'
      write(5,1011)  '@ s3 linestyle 1'
      write(5,1011)  '@ s4 linestyle 1'
      write(5,1011)  '@ S5 linestyle 1'
      write(5,1011)  '@ s6 linestyle 3'
      write(5,1011)  '@ s7 linestyle 3'
      write(5,1011)  '@ S8 linestyle 3'    
      go to 77
   33 continue
      write(1,1010) '+3 Sigma'
      write(2,1010) '   Mean '
      write(3,1010) '-3 Sigma'
      write(5,1011)  '@ s0 linestyle 3'
      write(5,1011)  '@ s1 linestyle 3'
      write(5,1011)  '@ S2 linestyle 3'
      write(5,1011)  '@ s3 linestyle 1'
      write(5,1011)  '@ s4 linestyle 1'
      write(5,1011)  '@ S5 linestyle 1'
      write(5,1011)  '@ s6 linestyle 5'
      write(5,1011)  '@ s7 linestyle 5'
      write(5,1011)  '@ S8 linestyle 5'    
      go to 77
   44 continue
      write(1,1010) '   Mean '
      write(2,1010) '-3 Sigma'
      write(3,1010) '+3 Sigma'
      write(5,1011)  '@ s0 linestyle 1'
      write(5,1011)  '@ s1 linestyle 1'
      write(5,1011)  '@ S2 linestyle 1'
      write(5,1011)  '@ s3 linestyle 5'
      write(5,1011)  '@ s4 linestyle 5'
      write(5,1011)  '@ S5 linestyle 5'
      write(5,1011)  '@ s6 linestyle 3'
      write(5,1011)  '@ s7 linestyle 3'
      write(5,1011)  '@ S8 linestyle 3'    
   77 continue
      return
      end
      subroutine wrt2(iptmd)
c iptmd = constraint flg
c       = 1, z > target
c       = 2, z < target
c       = 3, target1 < z < target2
c       = 4, target1 < zmean < target2
c create string for 2-D z plot parameter file
      if(iptmd-2) 22,33,44
   22 continue
 1010 format(a9)
 1011 format(a16)
      write(1,1010) '-3 Sigmaz'
      write(2,1010) '   Mean  '
      write(3,1010) '+3 Sigmaz'
      write(5,1011)  '@ s0 linestyle 5'
      write(5,1011)  '@ s1 linestyle 5'
      write(5,1011)  '@ S2 linestyle 5'
      write(5,1011)  '@ s3 linestyle 1'
      write(5,1011)  '@ s4 linestyle 1'
      write(5,1011)  '@ S5 linestyle 1'
      write(5,1011)  '@ s6 linestyle 3'
      write(5,1011)  '@ s7 linestyle 3'
      write(5,1011)  '@ S8 linestyle 3'    
      go to 77
   33 continue
      write(1,1010) '+3 Sigmaz'
      write(2,1010) '   Mean  '
      write(3,1010) '-3 Sigmaz'
      write(5,1011)  '@ s0 linestyle 3'
      write(5,1011)  '@ s1 linestyle 3'
      write(5,1011)  '@ S2 linestyle 3'
      write(5,1011)  '@ s3 linestyle 1'
      write(5,1011)  '@ s4 linestyle 1'
      write(5,1011)  '@ S5 linestyle 1'
      write(5,1011)  '@ s6 linestyle 5'
      write(5,1011)  '@ s7 linestyle 5'
      write(5,1011)  '@ S8 linestyle 5'    
      go to 77
   44 continue
      write(1,1010) '   Mean  '
      write(2,1010) '-3 Sigmaz'
      write(3,1010) '+3 Sigmaz'
      write(5,1011)  '@ s0 linestyle 1'
      write(5,1011)  '@ s1 linestyle 1'
      write(5,1011)  '@ S2 linestyle 1'
      write(5,1011)  '@ s3 linestyle 5'
      write(5,1011)  '@ s4 linestyle 5'
      write(5,1011)  '@ S5 linestyle 5'
      write(5,1011)  '@ s6 linestyle 3'
      write(5,1011)  '@ s7 linestyle 3'
      write(5,1011)  '@ S8 linestyle 3'    
   77 continue
      return
      end
      subroutine wrt3(iptmd)
c iptmd = constraint flg
c       = 1, z > target
c       = 2, z < target
c       = 3, target1 < z < target2
c       = 4, target1 < zmean < target2
c create string for 2-D z plot parameter file
      if(iptmd-2) 22,33,44
   22 continue
 1010 format(a4)
 1011 format(a16)
      write(1,1010) 'zmin'
      write(2,1010) 'mean'
      write(3,1010) 'zmax'
      write(5,1011)  '@ s0 linestyle 5'
      write(5,1011)  '@ s1 linestyle 5'
      write(5,1011)  '@ S2 linestyle 5'
      write(5,1011)  '@ s3 linestyle 1'
      write(5,1011)  '@ s4 linestyle 1'
      write(5,1011)  '@ S5 linestyle 1'
      write(5,1011)  '@ s6 linestyle 3'
      write(5,1011)  '@ s7 linestyle 3'
      write(5,1011)  '@ S8 linestyle 3'    
      go to 77
   33 continue
      write(1,1010) 'zmax'
      write(2,1010) 'mean'
      write(3,1010) 'zmin'
      write(5,1011)  '@ s0 linestyle 3'
      write(5,1011)  '@ s1 linestyle 3'
      write(5,1011)  '@ S2 linestyle 3'
      write(5,1011)  '@ s3 linestyle 1'
      write(5,1011)  '@ s4 linestyle 1'
      write(5,1011)  '@ S5 linestyle 1'
      write(5,1011)  '@ s6 linestyle 5'
      write(5,1011)  '@ s7 linestyle 5'
      write(5,1011)  '@ S8 linestyle 5'    
      go to 77
   44 continue
      write(1,1010) 'mean'
      write(2,1010) 'zmin'
      write(3,1010) 'zmax'
      write(5,1011)  '@ s0 linestyle 1'
      write(5,1011)  '@ s1 linestyle 1'
      write(5,1011)  '@ S2 linestyle 1'
      write(5,1011)  '@ s3 linestyle 5'
      write(5,1011)  '@ s4 linestyle 5'
      write(5,1011)  '@ S5 linestyle 5'
      write(5,1011)  '@ s6 linestyle 3'
      write(5,1011)  '@ s7 linestyle 3'
      write(5,1011)  '@ S8 linestyle 3'    
   77 continue
      return
      end
