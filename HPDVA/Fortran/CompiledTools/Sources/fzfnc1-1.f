	subroutine zamodify
        parameter (nrv=1)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(3**nrv),dzz(3)
        common /zadata1/ zlow
        common /zadata2/ zmid
        common /zadata3/ zhigh
        common /zadata4/ zdata
        equivalence (zdata,dzz)
        double precision e,aa,bb,cc,temp
c
        do 20  j1=1,3
           l(1)=j1
           e=1.
        do 10  k=1,nrv
c  create the multi-variable Lagrange coefficients:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
         if (l(k)-2) 11, 21, 31
  11      e=e/((aa-bb)*(aa-cc))
          goto 10
  21      e=e/((bb-cc)*(bb-aa))
          goto 10
  31      e=e/((cc-aa)*(cc-bb))
  10    continue
c  the Lagrange coefficients:
        temp=dzz(j1)
        dzz(j1)=e*temp
  20    continue
        return
        end
c
        real function zafnc1()
c       double precision function zafnc1()
        parameter (nrv=1)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zadata1/ zlow
        common /zadata2/ zmid
        common /zadata3/ zhigh
        common /zadata4/ zdata
        equivalence (zdata,dzz)
        double precision e,u,aa,bb,cc,temp
c
        zafnc1=0.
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
  11      e=e*(u-bb)*(u-cc)
          goto 10
  21      e=e*(u-cc)*(u-aa)
          goto 10
  31      e=e*(u-aa)*(u-bb)
  10    continue
c  z-value
        temp=dzz(j1)
        zafnc1=zafnc1+e*temp
  20    continue
        return
        end
