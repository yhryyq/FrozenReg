        real function zfnc3(zab,zbc,zca,zhigh,zmid,zlow,dzz,x)
        parameter (nrv=3)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),x(nrv),zcab(nrv)
     +    ,dzz(3,3,3),zab(nrv),zbc(nrv),zca(nrv),zabc(nrv),zbca(nrv)
c       double precision e,u,aa,bb,cc,temp
c
        do 30 k=1,nrv
        aa=zab(k)
        bb=zbc(k)
        cc=zca(k)
        zabc(k)=aa*cc
        zbca(k)=bb*aa
        zcab(k)=cc*bb
   30 continue
        zfnc3=0.0
        do 20  j3=1,3
           l(3)=j3
        do 20  j2=1,3
           l(2)=j2
        do 20  j1=1,3
           l(1)=j1
           e=1.0
        do 10  k=1,nrv
c  create the Lagrange interpolation terms:
        u=x(k)
         go to ( 11, 21, 31 ), l(k)
c         if (l(k)-2) 11, 21, 31
  11      e=(u-zmid(k))*(zhigh(k)-u)/zabc(k)*e
          goto 10
  21      e=(u-zhigh(k))*(zlow(k)-u)/zbca(k)*e
          goto 10
  31      e=(u-zlow(k))*(zmid(k)-u)/zcab(k)*e
  10    continue
c  z-value
c	write(6,*) ' e = ',e
        temp=dzz(j1,j2,j3)
        zfnc3=zfnc3+e*temp
  20    continue
c	write(6,*) ' z = ',zfnc3
        return
        end



