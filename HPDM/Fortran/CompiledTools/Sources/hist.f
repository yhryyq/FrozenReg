      dimension xrange1(1001),xrange2(1001),ic(1001)
      open(unit=8,file='hist3.dat')
      rewind(8)
      open(unit=9,file='simul.dat')
      rewind(9)
      n=1
  100 continue
      read(8,*,end=200) xrange1(n),xrange2(n),ic(n)
      n=n+1
      go to 100
  200 continue
      n=n-1
c23456789012345678902234567890323456789042345678905234567890623456789072
      if(n.gt.1001) then
      write(6,*) ' Data file named "hist.dat" contains more than 1001 li
     1nes of data, EXIT'
      stop
      else
      do 300 i=1,n
      range=xrange2(i)-xrange1(i)
      ict=ic(i)
      delt=range/ict
      delt2=0.5*delt
      x1=xrange1(i)+delt2
      write(9,*) x1
      do 400 k=2,ict
      x=x1+delt*(k-1)
      write(9,*) x
  400 continue
  300 continue
      endif
      stop
      end
      
