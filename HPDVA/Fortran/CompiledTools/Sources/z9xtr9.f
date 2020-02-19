C  z9xtr9.f: Extract z_data file from 9 RVs to 9 RVS:
        parameter (maxvar=9)
        parameter (numz=3**maxvar)
        parameter (nrv=9)
        dimension a(nrv),b(nrv),c(nrv)
        dimension d(3,3,3,3,3,3,3,3,3),u1(3),u2(3),u3(3),u4(3),u5(3),
     +    u6(3),u7(3),u8(3),u9(3)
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
c       double precision zfnc9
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
        u2(1)=a(2)
        u3(1)=a(3)
        u4(1)=a(4)
        u5(1)=a(5)
        u6(1)=a(6)
        u7(1)=a(7)
        u8(1)=a(8)
        u9(1)=a(9)
        u1(2)=b(1)
        u2(2)=b(2)
        u3(2)=b(3)
        u4(2)=b(4)
        u5(2)=b(5)
        u6(2)=b(6)
        u7(2)=b(7)
        u8(2)=b(8)
        u9(2)=b(9)
        u1(3)=c(1)
        u2(3)=c(2)
        u3(3)=c(3)
        u4(3)=c(4)
        u5(3)=c(5)
        u6(3)=c(6)
        u7(3)=c(7)
        u8(3)=c(8)
        u9(3)=c(9)
        do 1 j9=1,3
         x(ntop(9))=u9(j9)
        do 1 j8=1,3
         x(ntop(8))=u8(j8)
        do 1 j7=1,3
         x(ntop(7))=u7(j7)
        do 1 j6=1,3
         x(ntop(6))=u6(j6)
        do 1 j5=1,3
         x(ntop(5))=u5(j5)
        do 1 j4=1,3
         x(ntop(4))=u4(j4)
        do 1 j3=1,3
         x(ntop(3))=u3(j3)
         do 1 j2=1,3
         x(ntop(2))=u2(j2)
         do 1 j1=1,3
         x(ntop(1))=u1(j1)
          d(j1,j2,j3,j4,j5,j6,j7,j8,j9)=zfnc9()
  1     continue
        do 2 n3=1,3
        do 2 n2=1,3
        do 2 n1=1,3
        do 2 n=1,3
        do 2 m=1,3
        do 2 l=1,3
        do 2 i=1,3
        do 2 j=1,3
          write(9,*) (d(k,j,i,l,m,n,n1,n2,n3),k=1,3)
  2     continue
        close(9)
        end
