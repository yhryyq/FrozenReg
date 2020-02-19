c zconv.f - convert mixed level zdata file into 3-level data file:
        parameter (maxvar=9)
        parameter (numz=3**maxvar)
	dimension lev(maxvar)
        dimension zlow(maxvar),zmid(maxvar),zhigh(maxvar)
        dimension a(numz,maxvar+1)
c Open user z_data file:
	open(9,file='R000Z.file',status='old')
        rewind(9)
c Read # of RV's:
        read(9,*) nvar
c       write(6,*) ' nvar = ',nvar
        if ((nvar .lt. 1) .or. (nvar .gt. 9)) then
         write(6,*) '  Incompatible FORMAT! '
         stop
        endif
        open(8,file='polylab.nrv')
	rewind(8)
	write(8,*) nvar
	close(8)
c Read level for each RV:
        read(9,*) (lev(j),j=1,nvar)
c       write(6,*) ' level = ',(lev(j),j=1,nvar)
c Calculate total # of data:
	ntotal=1
	do 10 j=1,nvar
c Level can only be 2 or 3:
	 if ((lev(j) .lt. 2) .or. (lev(j) .gt. 3)) then 
         write(6,*) '  Incompatible FORMAT! ' 
         stop 
         endif 
	 ntotal=ntotal*lev(j)
  10    continue
c       write(6,*) ' ntotal = ',ntotal
c Read RV points:
        do 11 j=1,nvar 
         if (lev(j) .eq. 2) then
c Raise 2-level to 3-level:
	  read(9,*) zlow(j),zhigh(j)
c	  write(6,*) ' j,zlow,zhigh = ', j,zlow(j),zhigh(j)
          zmid(j)=.5*(zhigh(j)+zlow(j))
         else
          read(9,*) zlow(j),zmid(j),zhigh(j)
         endif
  11    continue
c Read in z_data:
	read(9,*) (a(k,1),k=1,ntotal)
c	write(6,*) (a(k,1),k=1,ntotal)
        close(9)
c Adujst to level 3 for all RV:
	do 20 j=1,nvar
	 if (lev(j) .eq. 2) then
	  m=3**(j-1)
c Group size for incrementation:
	  lgrsze=m*2
	  do 21 k=1,ntotal/lgrsze
	   do 211 l=1,m
	    a((k-1)*lgrsze*3/2+l,j+1)=a((k-1)*lgrsze+l,j)
	    a((k-1)*lgrsze*3/2+l+m+m,j+1)=a((k-1)*lgrsze+l+m,j)
           a((k-1)*lgrsze*3/2+l+m,j+1)=.5*(a((k-1)*lgrsze*3/2+l+m+m,j+1)
     +          +a((k-1)*lgrsze*3/2+l,j+1))
c    a((k-1)*lgrsze*3/2+l+m,j+1)=a((k-1)*lgrsze+l+m,j)
c           a((k-1)*lgrsze*3/2+l+m+m,j+1)=2.*a((k-1)*lgrsze*3/2+l+m,j+1)
c    +          -a((k-1)*lgrsze*3/2+l,j+1)
  211      continue
  21      continue
          ntotal=ntotal*3/2
         else
c Pass on without change
          do 22 i=1,ntotal
            a(i,j+1)=a(i,j)
  22      continue
         endif
  20    continue
c Write out zdatafile in old format:
	open(9,file='polylab.dat')
	rewind(9)
	write(9,*) nvar
	do 30 j=1,nvar
        write(9,*) zlow(j),zmid(j),zhigh(j)
  30    continue
	do 40 k=1,ntotal
	write(9,*) a(k,nvar+1)
  40    continue
	close(9)
	end
