	subroutine zmodify
        parameter (nrv=2)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(3**nrv),dzz(3,3)
        common /zdata1/ zlow
        common /zdata2/ zmid
        common /zdata3/ zhigh
        common /zdata4/ zdata
        equivalence (zdata,dzz)
        double precision e,aa,bb,cc,temp
c
        do 20  j2=1,3
           l(2)=j2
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
        temp=dzz(j1,j2)
        dzz(j1,j2)=e*temp
  20    continue
        return
        end
c
        subroutine zfnc(j,alpha,beta,gamma)
        parameter (nrv=2)
        parameter (ndata=3**nrv)
        dimension zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3)
c       dimension x(nrv)
        common /xlimc/ xmax(50), xmin(50), x(50)
        common /zdata1/ zlow
        common /zdata2/ zmid
        common /zdata3/ zhigh
        common /zdata4/ zdata
        equivalence (zdata,dzz)
c
        w1=0.
        w2=0.
        w3=0.
        go to (1,2) j
  1     continue
        do 51  k=1,3
           e=1.
c  create the Lagrange interpolation terms:
        aa=zlow(2)
        bb=zmid(2)
        cc=zhigh(2)
        u=x(2)
         if (k-2) 21, 31, 41
  21      e=e*(u-bb)*(u-cc)
          goto 11
  31      e=e*(u-cc)*(u-aa)
          goto 11
  41      e=e*(u-aa)*(u-bb)
  11    continue
c  z-value
        w1=w1+e*dzz(1,k)
        w2=w2+e*dzz(2,k)
        w3=w3+e*dzz(3,k)
  51    continue
        go to 100
  2     continue
        do 52  k=1,3
           e=1.
c  create the Lagrange interpolation terms:
        aa=zlow(1)
        bb=zmid(1)
        cc=zhigh(1)
        u=x(1)
         if (k-2) 22, 32, 42
  22      e=e*(u-bb)*(u-cc)
          goto 12
  32      e=e*(u-cc)*(u-aa)
          goto 12
  42      e=e*(u-aa)*(u-bb)
  12    continue
c  z-value
        w1=w1+e*dzz(k,1)
        w2=w2+e*dzz(k,2)
        w3=w3+e*dzz(k,3)
  52    continue
 100    alpha=w1+w2+w3
        beta=(zmid(j)+zhigh(j))*w1+(zhigh(j)+zlow(j))*w2+
     +          (zlow(j)+zmid(j))*w3
        gamma=zmid(j)*zhigh(j)*w1+zhigh(j)*zlow(j)*w2+
     +           zlow(j)*zmid(j)*w3
        return
        end
