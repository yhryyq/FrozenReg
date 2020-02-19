c     set means
      do 100 j=1,nrv
      x(j) = xmean(j)
100   continue
      call xlim1(z)
      write(2,*) z
      do 10 j=1,nrv
c     set means
      do 200 k=1,nrv
      x(k) = xmean(k)
200   continue
c      set low
      x(j) = xlow(j)
      call xlim1(zlow)
c      set high
      x(j) = xhigh(j)
      call xlim1(zhi)
      write(2,*) zlow, zhi
10    continue
      close(2)
      stop
      end
