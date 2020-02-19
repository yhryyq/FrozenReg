c23456789012345678902234567890323456789042345678905234567890623456789072
      character*3 idr
      common/xlimc/xmax(50),xmin(50),x(50)
      open(unit=3,file='R000.dat')
      open(unit=9,file='tz.ans')
      rewind(9)
      rewind(3)
      nvr=1
      read(3,*) ityp
    5 continue
      read(3,*,end=3) ityp,x(nvr),rsig,idr
c      write(6,*) ityp,x(nvr),rsig,idr
      nvr=nvr+1
      go to 5
    3 continue
      nvr=nvr-1
      close(3)
      call xlim1(z)
c      write(6,*) z
      write(9,*) z
      close(9)
      stop
      end
