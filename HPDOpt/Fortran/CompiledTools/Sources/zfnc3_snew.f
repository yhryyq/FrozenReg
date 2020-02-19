        real function zfnc3(zab,zbc,zca,zhigh,zmid,zlow,dzz,x)
        parameter (nrv=3)
        parameter (ndata=3**nrv)
        dimension e(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),x(nrv),zcab(nrv)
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
c           l(3)=j3
        do 20  j2=1,3
c           l(2)=j2
c        do 20  j1=1,3
c           l(1)=j1
c           e=1.0
c       do 10  k=1,nrv
c  create the Lagrange interpolation terms:
c          u=x(k)
c         go to ( 11, 21, 31 ), l(k)
c          if (l(k)-2) 11, 21, 31
  11      e(1)= (x(1)-zmid(1))*(zhigh(1)-x(1))/zabc(1)
c          goto 10
  21      e(2)= (x(2)-zhigh(2))*(zlow(2)-x(2))/zbca(2)
c          goto 10
  31      e(3)= (x(3)-zlow(3))*(zmid(3)-x(3))/zcab(3)
c  10    continue
c  z-value
c	write(6,*) ' e = ',e
c        temp=dzz(j1,j2,j3)
       zfnc3=e(1)*dzz(1,j2,j3) + e(2)*dzz(2,j2,j3) + e(3)*dzz(3,j2,j3)
  20    continue
c	write(6,*) ' z = ',zfnc3
        return
        end



