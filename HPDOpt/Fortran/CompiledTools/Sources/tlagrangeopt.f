c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort zfunc3.o tlagrangeopt.f -o tlagrangeopt.exe
c
c Testing 3 variable lagrange interpolation, using zfunc3 from HPDOpt tools
      dimension zmean(125),ixs(125),iys(125),iws(125),zs(125),xyz(5,8)
     1,dx(3),pnt(3)
      parameter(maxv=3)
      parameter(numz=3**maxv)
      dimension zdata1(numz),zlow1(maxv),zmid1(maxv),zhigh1(maxv)
     1,zab1(maxv),zbc1(maxv),zca1(maxv)
c      common/zdata11/zlow1
c     common/zdata21/zmid1
c     common/zdata31/zhigh1
c     common/zdata41/zdata1
c     common/zdata51/zab1
c     common/zdata61/zbc1
c     common/zdata71/zca1
c       data file based on MF file for test5_3_sigma.dat
        open(unit=2,file='test5_3_sigma.dat',status='old')
        rewind(2)
        open(unit=8,file='result.dat')
        rewind(8)
c       nrv is the number of design variables
        read(2,*) num
c       read the 3 values on the next line, not used for anything in this test
        read(2,*) n1, n2, n3
c       read the 3 values on each of 3 lines setting zlow, zmid and zhigh for each variable
        do 20  k=1,3
          read(2,*)   zlow1(k), zmid1(k), zhigh1(k)
          write (8,*) zlow1(k), zmid1(k), zhigh1(k)
c         calculate zab's, zbc's, zca's
          zab1(k) = zlow1(k)  - zmid1(k)
          zbc1(k) = zmid1(k)  - zhigh1(k)
          zca1(k) = zhigh1(k) - zlow1(k)
          write (8,*) zab1(k), zbc1(k), zca1(k)
  20    continue
c       read the data values for interpolation
        do 30 k=1,27
          read(2,*) zdata1(k)
          write (8,*) zdata1(k)
  30    continue
c       set the x point for each variable for the calculation
        pnt(1) = 0.7
        pnt(2) = 0.6
        pnt(3) = 0.4
        write (8,*) pnt(1), pnt(2), pnt(3)
      

       close(2)
c      perform the calculation

       thez = zfnc3(zab1,zbc1,zca1,zhigh1,zmid1,zlow1,zdata1,pnt)

       write(8,*) 'zfnc3 result = ', thez
   
       close(8)
       stop
       end
