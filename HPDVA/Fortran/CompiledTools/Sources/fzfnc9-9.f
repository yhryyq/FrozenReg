        subroutine zread
c  read z-data and modify them for nrv=9 and njc=9
        parameter (nrv=9) 
        parameter (mza=nrv,mzb=nrv-1,mzc=nrv-2,mzd=nrv-3,mze=nrv-4,
     +             mzf=nrv-5,mzg=nrv-6,mzh=nrv-7,mzi=nrv-8)
        parameter (nza=3**mza,nzb=3**mzb,nzc=3**mzc,nzd=3**mzd,
     +             nze=3**mze,nzf=3**mzf,nzg=3**mzg,nzh=3**mzh,
     +             nzi=3**mzi)
        dimension zadata(nza),zalow(mza),zamid(mza),zahigh(mza)
        dimension zbdata(nzb),zblow(mzb),zbmid(mzb),zbhigh(mzb)
        dimension zcdata(nzc),zclow(mzc),zcmid(mzc),zchigh(mzc)
        dimension zddata(nzd),zdlow(mzd),zdmid(mzd),zdhigh(mzd)
        dimension zedata(nze),zelow(mze),zemid(mze),zehigh(mze)
        dimension zfdata(nzf),zflow(mzf),zfmid(mzf),zfhigh(mzf)
        dimension zgdata(nzg),zglow(mzg),zgmid(mzg),zghigh(mzg)
        dimension zhdata(nzh),zhlow(mzh),zhmid(mzh),zhhigh(mzh)
        dimension zidata(nzi),zilow(mzi),zimid(mzi),zihigh(mzi)
        dimension zaab(mza),zabc(mza),zaca(mza)
        dimension zbab(mzb),zbbc(mzb),zbca(mzb)
        dimension zcab(mzc),zcbc(mzc),zcca(mzc)
        dimension zdab(mzd),zdbc(mzd),zdca(mzd)
        dimension zeab(mze),zebc(mze),zeca(mze)
        dimension zfab(mzf),zfbc(mzf),zfca(mzf)
        dimension zgab(mzg),zgbc(mzg),zgca(mzg)
        dimension zhab(mzh),zhbc(mzh),zhca(mzh)
        dimension ziab(mzi),zibc(mzi),zica(mzi)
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
        common /zcdata1/ zclow
        common /zcdata2/ zcmid
        common /zcdata3/ zchigh
        common /zcdata4/ zcdata
        common /zcdata5/ zcab
        common /zcdata6/ zcbc
        common /zcdata7/ zcca
        common /zddata1/ zdlow
        common /zddata2/ zdmid
        common /zddata3/ zdhigh
        common /zddata4/ zddata
        common /zddata5/ zdab
        common /zddata6/ zdbc
        common /zddata7/ zdca
        common /zedata1/ zelow
        common /zedata2/ zemid
        common /zedata3/ zehigh
        common /zedata4/ zedata
        common /zedata5/ zeab
        common /zedata6/ zebc
        common /zedata7/ zeca
        common /zfdata1/ zflow
        common /zfdata2/ zfmid
        common /zfdata3/ zfhigh
        common /zfdata4/ zfdata
        common /zfdata5/ zfab
        common /zfdata6/ zfbc
        common /zfdata7/ zfca
        common /zgdata1/ zglow
        common /zgdata2/ zgmid
        common /zgdata3/ zghigh
        common /zgdata4/ zgdata
        common /zgdata5/ zgab
        common /zgdata6/ zgbc
        common /zgdata7/ zgca
        common /zhdata1/ zhlow
        common /zhdata2/ zhmid
        common /zhdata3/ zhhigh
        common /zhdata4/ zhdata
        common /zhdata5/ zhab
        common /zhdata6/ zhbc
        common /zhdata7/ zhca
        common /zidata1/ zilow
        common /zidata2/ zimid
        common /zidata3/ zihigh
        common /zidata4/ zidata
        common /zidata5/ ziab
        common /zidata6/ zibc
        common /zidata7/ zica
        open(9,file='R000za.file',status='old',err=101)
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mza) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 31 j=1,mza
        read(9,*) zalow(j),zamid(j),zahigh(j)
        zaab(j)=zalow(j)-zamid(j)
        zabc(j)=zamid(j)-zahigh(j)
        zaca(j)=zahigh(j)-zalow(j)
  31    continue
        read(9,*) (zadata(j),j=1,nza)
        close(9)
 101    continue
        open(9,file='R000zb.file',status='old',err=102)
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
 102    continue
        open(9,file='R000zc.file',status='old',err=103)
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mzc) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 33 j=1,mzc
        read(9,*) zclow(j),zcmid(j),zchigh(j)
        zcab(j)=zclow(j)-zcmid(j)
        zcbc(j)=zcmid(j)-zchigh(j)
        zcca(j)=zchigh(j)-zclow(j)
  33    continue
        read(9,*) (zcdata(j),j=1,nzc)
        close(9)
 103    continue
        open(9,file='R000zd.file',status='old',err=104)
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mzd) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 34 j=1,mzd
        read(9,*) zdlow(j),zdmid(j),zdhigh(j)
        zdab(j)=zdlow(j)-zdmid(j)
        zdbc(j)=zdmid(j)-zdhigh(j)
        zdca(j)=zdhigh(j)-zdlow(j)
  34    continue
        read(9,*) (zddata(j),j=1,nzd)
        close(9)
 104    continue
        open(9,file='R000ze.file',status='old',err=105)
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mze) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 35 j=1,mze
        read(9,*) zelow(j),zemid(j),zehigh(j)
        zeab(j)=zelow(j)-zemid(j)
        zebc(j)=zemid(j)-zehigh(j)
        zeca(j)=zehigh(j)-zelow(j)
  35    continue
        read(9,*) (zedata(j),j=1,nze)
        close(9)
 105    continue
        open(9,file='R000zf.file',status='old',err=106)
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mzf) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 36 j=1,mzf
        read(9,*) zflow(j),zfmid(j),zfhigh(j)
        zfab(j)=zflow(j)-zfmid(j)
        zfbc(j)=zfmid(j)-zfhigh(j)
        zfca(j)=zfhigh(j)-zflow(j)
  36    continue
        read(9,*) (zfdata(j),j=1,nzf)
        close(9)
 106    continue
        open(9,file='R000zg.file',status='old',err=107)
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mzg) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 37 j=1,mzg
        read(9,*) zglow(j),zgmid(j),zghigh(j)
        zgab(j)=zglow(j)-zgmid(j)
        zgbc(j)=zgmid(j)-zghigh(j)
        zgca(j)=zghigh(j)-zglow(j)
  37    continue
        read(9,*) (zgdata(j),j=1,nzg)
        close(9)
 107    continue
        open(9,file='R000zh.file',status='old',err=108)
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mzh) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 38 j=1,mzh
        read(9,*) zhlow(j),zhmid(j),zhhigh(j)
        zhab(j)=zhlow(j)-zhmid(j)
        zhbc(j)=zhmid(j)-zhhigh(j)
        zhca(j)=zhhigh(j)-zhlow(j)
  38    continue
        read(9,*) (zhdata(j),j=1,nzh)
        close(9)
 108    continue
        open(9,file='R000zi.file',status='old',err=109)
        rewind(9)
        read(9,*) nvar
        if (nvar .ne. mzi) then
         write(6,*) '  Incompatible number of variables! '
         stop
        endif
        do 39 j=1,mzi
        read(9,*) zilow(j),zimid(j),zihigh(j)
        ziab(j)=zilow(j)-zimid(j)
        zibc(j)=zimid(j)-zihigh(j)
        zica(j)=zihigh(j)-zilow(j)
  39    continue
        read(9,*) (zidata(j),j=1,nzi)
        close(9)
 109    continue
        return
        end
c  
        real function zafnc9()
        parameter (nrv=9)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3,3,3,3,3,3,3,3)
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
        zafnc9=0.
        do 20  j9=1,3
           l(9)=j9
        do 20  j8=1,3
           l(8)=j8
        do 20  j7=1,3
           l(7)=j7
        do 20  j6=1,3
           l(6)=j6
        do 20  j5=1,3
           l(5)=j5
        do 20  j4=1,3
           l(4)=j4
        do 20  j3=1,3
           l(3)=j3
        do 20  j2=1,3
           l(2)=j2
        do 20  j1=1,3
           l(1)=j1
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
        temp=dzz(j1,j2,j3,j4,j5,j6,j7,j8,j9)
        zafnc9=zafnc9+e*temp
  20    continue
        return
        end
c
        real function zbfnc8()
        parameter (nrv=8)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3,3,3,3,3,3,3)
        dimension zab(nrv),zbc(nrv),zca(nrv)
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
        zbfnc8=0.
        do 20  j8=1,3
           l(8)=j8
        do 20  j7=1,3
           l(7)=j7
        do 20  j6=1,3
           l(6)=j6
        do 20  j5=1,3
           l(5)=j5
        do 20  j4=1,3
           l(4)=j4
        do 20  j3=1,3
           l(3)=j3
        do 20  j2=1,3
           l(2)=j2
        do 20  j1=1,3
           l(1)=j1
           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k+1)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1,j2,j3,j4,j5,j6,j7,j8)
        zbfnc8=zbfnc8+e*temp
  20    continue
        return
        end
c
        real function zcfnc7()
        parameter (nrv=7)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3,3,3,3,3,3)
        dimension zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zcdata1/ zlow
        common /zcdata2/ zmid
        common /zcdata3/ zhigh
        common /zcdata4/ zdata
        common /zcdata5/ zab
        common /zcdata6/ zbc
        common /zcdata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zcfnc7=0.
        do 20  j7=1,3
           l(7)=j7
        do 20  j6=1,3
           l(6)=j6
        do 20  j5=1,3
           l(5)=j5
        do 20  j4=1,3
           l(4)=j4
        do 20  j3=1,3
           l(3)=j3
        do 20  j2=1,3
           l(2)=j2
        do 20  j1=1,3
           l(1)=j1
           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k+2)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1,j2,j3,j4,j5,j6,j7)
        zcfnc7=zcfnc7+e*temp
  20    continue
        return
        end
c
        real function zdfnc6()
        parameter (nrv=6)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3,3,3,3,3)
        dimension zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zddata1/ zlow
        common /zddata2/ zmid
        common /zddata3/ zhigh
        common /zddata4/ zdata
        common /zddata5/ zab
        common /zddata6/ zbc
        common /zddata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zdfnc6=0.
        do 20  j6=1,3
           l(6)=j6
        do 20  j5=1,3
           l(5)=j5
        do 20  j4=1,3
           l(4)=j4
        do 20  j3=1,3
           l(3)=j3
        do 20  j2=1,3
           l(2)=j2
        do 20  j1=1,3
           l(1)=j1
           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k+3)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1,j2,j3,j4,j5,j6)
        zdfnc6=zdfnc6+e*temp
  20    continue
        return
        end
c
        real function zefnc5()
        parameter (nrv=5)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3,3,3,3)
        dimension zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zedata1/ zlow
        common /zedata2/ zmid
        common /zedata3/ zhigh
        common /zedata4/ zdata
        common /zedata5/ zab
        common /zedata6/ zbc
        common /zedata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zefnc5=0.
        do 20  j5=1,3
           l(5)=j5
        do 20  j4=1,3
           l(4)=j4
        do 20  j3=1,3
           l(3)=j3
        do 20  j2=1,3
           l(2)=j2
        do 20  j1=1,3
           l(1)=j1
           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k+4)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1,j2,j3,j4,j5)
        zefnc5=zefnc5+e*temp
  20    continue
        return
        end
c
        real function zffnc4()
        parameter (nrv=4)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3,3,3)
        dimension zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zfdata1/ zlow
        common /zfdata2/ zmid
        common /zfdata3/ zhigh
        common /zfdata4/ zdata
        common /zfdata5/ zab
        common /zfdata6/ zbc
        common /zfdata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zffnc4=0.
        do 20  j4=1,3
           l(4)=j4
        do 20  j3=1,3
           l(3)=j3
        do 20  j2=1,3
           l(2)=j2
        do 20  j1=1,3
           l(1)=j1
           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k+5)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1,j2,j3,j4)
        zffnc4=zffnc4+e*temp
  20    continue
        return
        end
c
        real function zgfnc3()
        parameter (nrv=3)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3,3)
        dimension zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zgdata1/ zlow
        common /zgdata2/ zmid
        common /zgdata3/ zhigh
        common /zgdata4/ zdata
        common /zgdata5/ zab
        common /zgdata6/ zbc
        common /zgdata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zgfnc3=0.
        do 20  j3=1,3
           l(3)=j3
        do 20  j2=1,3
           l(2)=j2
        do 20  j1=1,3
           l(1)=j1
           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k+6)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1,j2,j3)
        zgfnc3=zgfnc3+e*temp
  20    continue
        return
        end
c
        real function zhfnc2()
        parameter (nrv=2)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3)
        dimension zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zhdata1/ zlow
        common /zhdata2/ zmid
        common /zhdata3/ zhigh
        common /zhdata4/ zdata
        common /zhdata5/ zab
        common /zhdata6/ zbc
        common /zhdata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zhfnc2=0.
        do 20  j2=1,3
           l(2)=j2
        do 20  j1=1,3
           l(1)=j1
           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k+7)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1,j2)
        zhfnc2=zhfnc2+e*temp
  20    continue
        return
        end
c
        real function zifnc1()
        parameter (nrv=1)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3)
        dimension zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zidata1/ zlow
        common /zidata2/ zmid
        common /zidata3/ zhigh
        common /zidata4/ zdata
        common /zidata5/ zab
        common /zidata6/ zbc
        common /zidata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zifnc1=0.
        do 20  j1=1,3
           l(1)=j1
           e=1.
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k+8)
         if (l(k)-2) 11, 21, 31
  11      e=e*(u-bb)/zab(k)*(cc-u)/zca(k)
          goto 10
  21      e=e*(u-cc)/zbc(k)*(aa-u)/zab(k)
          goto 10
  31      e=e*(u-aa)/zca(k)*(bb-u)/zbc(k)
  10    continue
c  z-value
        temp=dzz(j1)
        zifnc1=zifnc1+e*temp
  20    continue
        return
        end
