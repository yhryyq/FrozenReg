c23456789012345678902234567890323456789042345678905234567890623456789072
c
c ifort zfunc2.o tlagrange2.f -o tlagrange2.exe
c
c Testing 2 variable lagrange interpolation, using zfunc2 from VA tools

        parameter (nrv=2)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3),zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zdata1/ zlow
        common /zdata2/ zmid
        common /zdata3/ zhigh
        common /zdata4/ zdata
        common /zdata5/ zab
        common /zdata6/ zbc
        common /zdata7/ zca
        equivalence (zdata,dzz)
c       data file based on MF file for cantbeam3.file
        open(unit=2,file='cantbeam22.file',status='old')
        rewind(2)

        open(unit=8,file='result2.dat')
        rewind(8)
c       nrv is the number of design variables
        read(2,*) num
c       read the 2 values on the next line, not used for anything in this test
        read(2,*) n1, n2
c       read the 3 values on each of 2 lines setting zlow, zmid and zhigh for each variable
        do 20  k=1,2
          read(2,*)   zlow(k), zmid(k), zhigh(k)
          write (8,*) zlow(k), zmid(k), zhigh(k)
c         calculate zab's, zbc's, zca's
          zab(k) = zlow(k)  - zmid(k)
          zbc(k) = zmid(k)  - zhigh(k)
          zca(k) = zhigh(k) - zlow(k)
          write (8,*) zab(k), zbc(k), zca(k)
  20    continue
c       read the data values for interpolation
        do 30 k=1,9
          read(2,*) zdata(k)
          write (8,*) zdata(k)
  30    continue
c       set the x point for each variable for the calculation

        x(1) = 24.1667
        x(2) = 1.8333

        write (8,*) x(1), x(2)

       close(2)
c      perfom the calculation
       thez = zfnc2()

       write(8,*) 'zfnc2 result = ', thez
   
cccccc For CantBeam

       close(8)
       stop
       end
