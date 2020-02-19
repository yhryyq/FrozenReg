      program zmean
      common/xlimc/xmax(50),xmin(50),x(50)
      dimension xlow(50), xmean(50), xhigh(50)
      open(unit=2,file='R000Zsimp.file',ACCESS='APPEND')
      endfile(2)
