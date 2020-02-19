        subroutine zread
c  read z-data and modify them for nrv=1 and njc=2
        parameter (nrv=1) 
c        parameter (mza=nrv,mzb=nrv-1) 
         parameter (mza=nrv,mzb=nrv)
        parameter (nza=3**mza,nzb=3**mzb) 
        dimension zadata(nza),zalow(mza),zamid(mza),zahigh(mza)
        dimension zbdata(nzb),zblow(mzb),zbmid(mzb),zbhigh(mzb)
        dimension zaab(mza),zabc(mza),zaca(mza)
        dimension zbab(mzb),zbbc(mzb),zbca(mzb)
        common /zadata1/ zalow
        common /zadata2/ zamid 
        common /zadata3/ zahigh 
        common /zadata4/ zadata
        common /zadata5/ zaab
        common /zadata6/ zabc
        common /zadata7/ zaca
        common /zbdata1/ zblow
        common /zbdata2/ zbmid 
        common /zbdata3/ zbhigh 
        common /zbdata4/ zbdata
        common /zbdata5/ zbab
        common /zbdata6/ zbbc
        common /zbdata7/ zbca
        open(9,file='R000za.file',status='old')
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mza) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 31 j=1,nrv
        read(9,*) zalow(j),zamid(j),zahigh(j)
        zaab(j)=zalow(j)-zamid(j)
        zabc(j)=zamid(j)-zahigh(j)
        zaca(j)=zahigh(j)-zalow(j)
  31    continue
        read(9,*) (zadata(j),j=1,nza)
        close(9)
c       call zamodify
        open(9,file='R000zb.file',status='old')
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mzb) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 32 j=1,mzb
        read(9,*) zblow(j),zbmid(j),zbhigh(j)
        zbab(j)=zblow(j)-zbmid(j)
        zbbc(j)=zbmid(j)-zbhigh(j)
        zbca(j)=zbhigh(j)-zblow(j)
  32    continue
        read(9,*) (zbdata(j),j=1,nzb)
        close(9)
        return
        end
c
        real function zafnc1()
        parameter (nrv=1)
        parameter (mza=nrv,mzb=nrv)
        parameter (nza=3**mza,nzb=3**mzb) 
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3)
        dimension zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zadata1/ zlow
        common /zadata2/ zmid
        common /zadata3/ zhigh
        common /zadata4/ zdata
        common /zadata5/ zab
        common /zadata6/ zbc
        common /zadata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zafnc1=0.
        do 20  j1=1,3
           l(1)=j1
c           l(1) = 1
           e=1.
c        do 20  j2=1,3

c           l(2)=j2
c           l(2) = 1      
cc       do 20  j1=1,3
c           l(1)=j1
c           l(1) = 1
c           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1)
        zafnc1=zafnc1+e*temp
  20    continue
        return
        end
c ****  for nrv=1
c
        real function zbfnc0()
        parameter (nrv=1)
        parameter (mzb=1)
        parameter (ndata=3**mzb)
        dimension l(mzb),zlow(mzb),zmid(mzb),zhigh(mzb),
     +    zdata(ndata),dzz(3)
        dimension zab(mzb),zbc(mzb),zca(mzb)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zbdata1/ zlow
        common /zbdata2/ zmid
        common /zbdata3/ zhigh
        common /zbdata4/ zdata
        common /zbdata5/ zab
        common /zbdata6/ zbc
        common /zbdata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zbfnc0=0.
        do 20  j1=1,3
           l(1)=j1
c           l(1) = 1
           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1)
        zbfnc0=zbfnc0+e*temp
  20    continue
        return
        end
