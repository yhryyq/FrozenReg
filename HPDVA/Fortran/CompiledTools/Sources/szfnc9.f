	subroutine zmodify
        parameter (nrv=9)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(3**nrv),dzz(3,3,3,3,3,3,3,3,3)
        common /zdata1/ zlow
        common /zdata2/ zmid
        common /zdata3/ zhigh
        common /zdata4/ zdata
        equivalence (zdata,dzz)
        double precision e,aa,bb,cc,temp
c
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
        temp=dzz(j1,j2,j3,j4,j5,j6,j7,j8,j9)
        dzz(j1,j2,j3,j4,j5,j6,j7,j8,j9)=e*temp
  20    continue
        return
        end
c
        subroutine zfnc(j,alpha,beta,gamma)
        parameter (nrv=9)
        parameter (ndata=3**nrv)
        dimension l(nrv),zlow(nrv),zmid(nrv),zhigh(nrv),
     +    zdata(ndata),dzz(3,3,3,3,3,3,3,3,3)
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
        go to (1,2,3,4,5,6,7,8,9) j
  1     continue
        do 51  j9=1,3
           l(9)=j9
        do 51  j8=1,3
           l(8)=j8
        do 51  j7=1,3
           l(7)=j7
        do 51  j6=1,3
           l(6)=j6
        do 51  j5=1,3
           l(5)=j5
        do 51  j4=1,3
           l(4)=j4
        do 51  j3=1,3
           l(3)=j3
        do 51  j2=1,3
           l(2)=j2
           e=1.
        do 11  k=2,nrv
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(k)-2) 21, 31, 41
  21      e=e*(u-bb)*(u-cc)
          goto 11
  31      e=e*(u-cc)*(u-aa)
          goto 11
  41      e=e*(u-aa)*(u-bb)
  11    continue
c  z-value
        w1=w1+e*dzz(1,j2,j3,j4,j5,j6,j7,j8,j9)
        w2=w2+e*dzz(2,j2,j3,j4,j5,j6,j7,j8,j9)
        w3=w3+e*dzz(3,j2,j3,j4,j5,j6,j7,j8,j9)
  51    continue
        go to 100
  2     continue
        do 52  j9=1,3
           l(9)=j9
        do 52  j8=1,3
           l(8)=j8
        do 52  j7=1,3
           l(7)=j7
        do 52  j6=1,3
           l(6)=j6
        do 52  j5=1,3
           l(5)=j5
        do 52  j4=1,3
           l(4)=j4
        do 52  j3=1,3
           l(3)=j3
        do 52  j1=1,3
           l(2)=j1
           e=1.
        do 12  i=2,nrv
         if (i .le. 2) then
           k=i-1
         else
           k=i
         endif
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(i)-2) 22, 32, 42
  22      e=e*(u-bb)*(u-cc)
          goto 12
  32      e=e*(u-cc)*(u-aa)
          goto 12
  42      e=e*(u-aa)*(u-bb)
  12    continue
c  z-value
        w1=w1+e*dzz(j1,1,j3,j4,j5,j6,j7,j8,j9)
        w2=w2+e*dzz(j1,2,j3,j4,j5,j6,j7,j8,j9)
        w3=w3+e*dzz(j1,3,j3,j4,j5,j6,j7,j8,j9)
  52    continue
        go to 100
  3     continue
        do 53  j9=1,3
           l(9)=j9
        do 53  j8=1,3
           l(8)=j8
        do 53  j7=1,3
           l(7)=j7
        do 53  j6=1,3
           l(6)=j6
        do 53  j5=1,3
           l(5)=j5
        do 53  j4=1,3
           l(4)=j4
        do 53  j2=1,3
           l(3)=j2
        do 53  j1=1,3
           l(2)=j1
           e=1.
        do 13  i=2,nrv
         if (i .le. 3) then
           k=i-1
         else
           k=i
         endif
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(i)-2) 23, 33, 43
  23      e=e*(u-bb)*(u-cc)
          goto 13
  33      e=e*(u-cc)*(u-aa)
          goto 13
  43      e=e*(u-aa)*(u-bb)
  13    continue
c  z-value
        w1=w1+e*dzz(j1,j2,1,j4,j5,j6,j7,j8,j9)
        w2=w2+e*dzz(j1,j2,2,j4,j5,j6,j7,j8,j9)
        w3=w3+e*dzz(j1,j2,3,j4,j5,j6,j7,j8,j9)
  53    continue
        go to 100
  4     continue
        do 54  j9=1,3
           l(9)=j9
        do 54  j8=1,3
           l(8)=j8
        do 54  j7=1,3
           l(7)=j7
        do 54  j6=1,3
           l(6)=j6
        do 54  j5=1,3
           l(5)=j5
        do 54  j3=1,3
           l(4)=j3
        do 54  j2=1,3
           l(3)=j2
        do 54  j1=1,3
           l(2)=j1
           e=1.
        do 14  i=2,nrv
         if (i .le. 4) then
           k=i-1
         else
           k=i
         endif
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(i)-2) 24, 34, 44
  24      e=e*(u-bb)*(u-cc)
          goto 14
  34      e=e*(u-cc)*(u-aa)
          goto 14
  44      e=e*(u-aa)*(u-bb)
  14    continue
c  z-value
        w1=w1+e*dzz(j1,j2,j3,1,j5,j6,j7,j8,j9)
        w2=w2+e*dzz(j1,j2,j3,2,j5,j6,j7,j8,j9)
        w3=w3+e*dzz(j1,j2,j3,3,j5,j6,j7,j8,j9)
  54    continue
        go to 100
  5     continue
        do 55  j9=1,3
           l(9)=j9
        do 55  j8=1,3
           l(8)=j8
        do 55  j7=1,3
           l(7)=j7
        do 55  j6=1,3
           l(6)=j6
        do 55  j4=1,3
           l(5)=j4
        do 55  j3=1,3
           l(4)=j3
        do 55  j2=1,3
           l(3)=j2
        do 55  j1=1,3
           l(2)=j1
           e=1.
        do 15  i=2,nrv
         if (i .le. 5) then
           k=i-1
         else
           k=i
         endif
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(i)-2) 25, 35, 45
  25      e=e*(u-bb)*(u-cc)
          goto 15
  35      e=e*(u-cc)*(u-aa)
          goto 15
  45      e=e*(u-aa)*(u-bb)
  15    continue
c  z-value
        w1=w1+e*dzz(j1,j2,j3,j4,1,j6,j7,j8,j9)
        w2=w2+e*dzz(j1,j2,j3,j4,2,j6,j7,j8,j9)
        w3=w3+e*dzz(j1,j2,j3,j4,3,j6,j7,j8,j9)
  55    continue
        go to 100
  6     continue
        do 56  j9=1,3
           l(9)=j9
        do 56  j8=1,3
           l(8)=j8
        do 56  j7=1,3
           l(7)=j7
        do 56  j5=1,3
           l(6)=j5
        do 56  j4=1,3
           l(5)=j4
        do 56  j3=1,3
           l(4)=j3
        do 56  j2=1,3
           l(3)=j2
        do 56  j1=1,3
           l(2)=j1
           e=1.
        do 16  i=2,nrv
         if (i .le. 6) then
           k=i-1
         else
           k=i
         endif
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(i)-2) 26, 36, 46
  26      e=e*(u-bb)*(u-cc)
          goto 16
  36      e=e*(u-cc)*(u-aa)
          goto 16
  46      e=e*(u-aa)*(u-bb)
  16    continue
c  z-value
        w1=w1+e*dzz(j1,j2,j3,j4,j5,1,j7,j8,j9)
        w2=w2+e*dzz(j1,j2,j3,j4,j5,2,j7,j8,j9)
        w3=w3+e*dzz(j1,j2,j3,j4,j5,3,j7,j8,j9)
  56    continue
        go to 100
  7     continue
        do 57  j9=1,3
           l(9)=j9
        do 57  j8=1,3
           l(8)=j8
        do 57  j6=1,3
           l(7)=j6
        do 57  j5=1,3
           l(6)=j5
        do 57  j4=1,3
           l(5)=j4
        do 57  j3=1,3
           l(4)=j3
        do 57  j2=1,3
           l(3)=j2
        do 57  j1=1,3
           l(2)=j1
           e=1.
        do 17  i=2,nrv
         if (i .le. 7) then
           k=i-1
         else
           k=i
         endif
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(i)-2) 27, 37, 47
  27      e=e*(u-bb)*(u-cc)
          goto 17
  37      e=e*(u-cc)*(u-aa)
          goto 17
  47      e=e*(u-aa)*(u-bb)
  17    continue
c  z-value
        w1=w1+e*dzz(j1,j2,j3,j4,j5,j6,1,j8,j9)
        w2=w2+e*dzz(j1,j2,j3,j4,j5,j6,2,j8,j9)
        w3=w3+e*dzz(j1,j2,j3,j4,j5,j6,3,j8,j9)
  57    continue
        go to 100
  8     continue
        do 58  j9=1,3
           l(9)=j9
        do 58  j7=1,3
           l(8)=j7
        do 58  j6=1,3
           l(7)=j6
        do 58  j5=1,3
           l(6)=j5
        do 58  j4=1,3
           l(5)=j4
        do 58  j3=1,3
           l(4)=j3
        do 58  j2=1,3
           l(3)=j2
        do 58  j1=1,3
           l(2)=j1
           e=1.
        do 18  i=2,nrv
         if (i .le. 8) then
           k=i-1
         else
           k=i
         endif
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(i)-2) 28, 38, 48
  28      e=e*(u-bb)*(u-cc)
          goto 18
  38      e=e*(u-cc)*(u-aa)
          goto 18
  48      e=e*(u-aa)*(u-bb)
  18    continue
c  z-value
        w1=w1+e*dzz(j1,j2,j3,j4,j5,j6,j7,1,j9)
        w2=w2+e*dzz(j1,j2,j3,j4,j5,j6,j7,2,j9)
        w3=w3+e*dzz(j1,j2,j3,j4,j5,j6,j7,3,j9)
  58    continue
        go to 100
  9     continue
        do 59  j8=1,3
           l(8)=j8
        do 59  j7=1,3
           l(7)=j7
        do 59  j6=1,3
           l(6)=j6
        do 59  j5=1,3
           l(5)=j5
        do 59  j4=1,3
           l(4)=j4
        do 59  j3=1,3
           l(3)=j3
        do 59  j2=1,3
           l(2)=j2
        do 59  j1=1,3
           l(1)=j1
           e=1.
        do 19  k=1,nrv-1
c  create the Lagrange interpolation terms:
        aa=zlow(k)
        bb=zmid(k)
        cc=zhigh(k)
        u=x(k)
         if (l(k)-2) 29, 39, 49
  29      e=e*(u-bb)*(u-cc)
          goto 19
  39      e=e*(u-cc)*(u-aa)
          goto 19
  49      e=e*(u-aa)*(u-bb)
  19    continue
c  z-value
        w1=w1+e*dzz(j1,j2,j3,j4,j5,j6,j7,j8,1)
        w2=w2+e*dzz(j1,j2,j3,j4,j5,j6,j7,j8,2)
        w3=w3+e*dzz(j1,j2,j3,j4,j5,j6,j7,j8,3)
  59    continue
 100    alpha=w1+w2+w3
        beta=(zmid(j)+zhigh(j))*w1+(zhigh(j)+zlow(j))*w2+
     +          (zlow(j)+zmid(j))*w3
        gamma=zmid(j)*zhigh(j)*w1+zhigh(j)*zlow(j)*w2+
     +           zlow(j)*zmid(j)*w3
        return
        end
