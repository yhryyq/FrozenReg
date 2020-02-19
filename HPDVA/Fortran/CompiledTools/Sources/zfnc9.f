        real function zfnc9()
        parameter (nrv=9)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3,3,3,3,3,3,3,3)
     +   ,zab(nrv),zbc(nrv),zca(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zdata1/ zlow
        common /zdata2/ zmid
        common /zdata3/ zhigh
        common /zdata4/ zdata
        common /zdata5/ zab
        common /zdata6/ zbc
        common /zdata7/ zca
        equivalence (zdata,dzz)
c       double precision e,u,aa,bb,cc,temp
c
        zfnc9=0.0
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
           e=1.0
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
        zfnc9=zfnc9+e*temp
  20    continue
        return
        end
