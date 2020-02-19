C To transform simulated data into an appropriate histogram:
      dimension nct(799),tbd(800),thist(799)
c      open(7,file='hist.dat')
c      rewind(7)
C The histogram density file to be created:
      open(9,file='ff.den')
      rewind(9)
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
c     write(6,*) 'npt = ',npt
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
      write(9,*) thist(i),nct(i)
  600 continue
      close(8)
      close(9)
      stop
      end
