C  z2xtr1.f: Extract z_data file from 2 RVs to 1 RVS:
        parameter (maxvar=2)
        parameter (numz=3**maxvar)
        parameter (nrv=1)
        dimension a(nrv),b(nrv),c(nrv)
        dimension d(3),u1(3)
        dimension ntop(nrv)
        dimension zdata(numz),zlow(maxvar),zmid(maxvar),zhigh(maxvar)
        dimension zab(maxvar),zbc(maxvar),zca(maxvar)
        common /zdata1/ zlow
        common /zdata2/ zmid
        common /zdata3/ zhigh
        common /zdata4/ zdata
        common /zdata5/ zab
        common /zdata6/ zbc
        common /zdata7/ zca
        common /xlimc/ xmax(50), xmin(50), x(50)
c       double precision zfnc2
C    Read in old zdata info:
        open(9,file='S000z.file',status='old')
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. maxvar) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 37 j=1,nvar
        read(9,*) zlow(j),zmid(j),zhigh(j)
        zab(j)=zlow(j)-zmid(j)
        zbc(j)=zmid(j)-zhigh(j)
        zca(j)=zhigh(j)-zlow(j)
  37    continue
        read(9,*) (zdata(j),j=1,numz)
        close(9)
C    Read in old RVs' mean:
        open(9,file='S000.mux',status='old')
        rewind(9)
        read(9,*) (x(j),j=1,nvar)
        close(9)
C    Read in selected RV info:
        open(9,file='top.file',status='old')
        rewind(9)
        read(9,*) (ntop(j),j=1,nrv)
        close(9)
C    Write out new z_data file:
        open(9,file='R000z.file')
        rewind(9)
        write(9,*) nrv
        do 11 j=1,nrv
        write(9,*) zlow(ntop(j)),zmid(ntop(j)),zhigh(ntop(j))
        a(j)=zlow(ntop(j))
        b(j)=zmid(ntop(j))
        c(j)=zhigh(ntop(j))
  11    continue
        u1(1)=a(1)
        u1(2)=b(1)
        u1(3)=c(1)
         do 1 j1=1,3
         x(ntop(1))=u1(j1)
          d(j1)=zfnc2()
  1     continue
          write(9,*) (d(k),k=1,3)
        close(9)
        end
