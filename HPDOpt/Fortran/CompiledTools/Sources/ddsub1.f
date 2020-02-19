      subroutine ex34(xm,sgx,bn,cn,um3)
        dimension gx(201)
c        data epss/.00135,.000233,.0000317/
c        eps=epss(kopt)
c        aa=kopt+5
c        a=8.0
c        l=29
        pi2=1./sqrt(6.283185307)
        l=31
        eps=0.00135
        aa=6.0
        a=6.0
        nout=l-1
	ln = l - 1
        np=4
        nn=(l-1)*np
        nn1=nn+1
c      do 3 j = 1,nrv
		xa = .70711/sgx
		ep = .00147 * sgx
		asgx = a * sgx
		xmin = xm - asgx / 2.0
		xmax = xmin + asgx
                ddx=asgx/nn
                xn=xmin
      do 701 k=1,nn1
                ub=(xn-xm)/sgx
                ub2=ub*ub
                gx(k)=pi2/sgx*exp(-0.5*ub2)
c                call ndtr(ub,cfx(k),db)
                xn=xn+ddx
  701 continue
      call moment(xmin,ddx,nn1,gx,xm,sgx,bn,cn,um3)
c    3 continue
	return
	end
c **************
      SUBROUTINE NDTR(X,P,D)
      AX=ABS(X)
	if (ax .gt. 6.0) then
	    if (x .gt. 0.0) then
		p = 1.0
	    else
		p = 0.0
	    endif
	    return
	endif
      T=1.0/(1.0+.2316419*AX)
      D=0.3989423*EXP(-X*X/2.0)
      P = 1.0 - D*T*((((1.330274*T - 1.821256)*T + 1.781478)*T -
     1  0.3565638)*T + 0.3193815)
      IF(X)1,2,2
    1 P=1.0-P
    2 RETURN
      END
c ****************
      subroutine moment(zmin,dz,n,f,xxn,ssn,bn,cn,um3)
      dimension zz(201),tmp3(201),f(1)
      n1=n-1
c     write(6,*) ' density function'
c     write(6,*) (f(i),i=1,n)
      z=zmin
      do 2 i=1,n
      zu=bn*(z-xxn)+cn*(z*z-(ssn*ssn+xxn*xxn))
      c2=zu*zu*f(i)
      tmp3(i)=c2
c     write(6,*) z,tmp2(i),tmp3(i),tmp4(i)
      z=z+dz
    2 continue
      call qsf(dz,tmp3,zz,n)
c     write(6,*) ' integration of f(z)*z**3'
c     write(6,*) (zz(i),i=1,n)
      um3=zz(n)
      return
      end
      SUBROUTINE QSF(H,Y,Z,NDIM)
      DIMENSION Y(1),Z(1)
      HT=.3333333*H
      IF(NDIM-5)7,8,1
c     NDIM IS GREATER THAN 5. PREPARATIONS OF INTEGRATION LOOP
    1 SUM1=Y(2)+Y(2)
      SUM1=SUM1+SUM1
      SUM1=HT*(Y(1)+SUM1+Y(3))
      AUX1=Y(4)+Y(4)
      AUX1=AUX1+AUX1
      AUX1=SUM1+HT*(Y(3)+AUX1+Y(5))
      AUX2=HT*(Y(1)+3.875*(Y(2)+Y(5))+2.625*(Y(3)+Y(4))+Y(6))
      SUM2=Y(5)+Y(5)
      SUM2=SUM2+SUM2
      SUM2=AUX2-HT*(Y(4)+SUM2+Y(6))
      Z(1)=0.
      AUX=Y(3)+Y(3)
      AUX=AUX+AUX
      Z(2)=SUM2-HT*(Y(2)+AUX+Y(4))
      Z(3)=SUM1
      Z(4)=SUM2
      IF(NDIM-6)5,5,2
c     INTEGRATION LOOP
    2 DO 4 I=7,NDIM,2
      SUM1=AUX1
      SUM2=AUX2
      AUX1=Y(I-1)+Y(I-1)
      AUX1=AUX1+AUX1
      AUX1=SUM1+HT*(Y(I-2)+AUX1+Y(I))
      Z(I-2)=SUM1
      IF(I-NDIM)3,6,6
    3 AUX2=Y(I)+Y(I)
      AUX2=AUX2+AUX2
      AUX2=SUM2+HT*(Y(I-1)+AUX2+Y(I+1))
    4 Z(I-1)=SUM2
    5 Z(NDIM-1)=AUX1
      Z(NDIM)=AUX2
      RETURN
    6 Z(NDIM-1)=SUM2
      Z(NDIM)=AUX1
      RETURN
c     END OF INTEGRATION LOOP
    7 IF(NDIM-3)12,11,8
c     NDIM IS EQUAL TO 4 OR 5
    8 SUM2=1.125*HT*(Y(1)+Y(2)+Y(2)+Y(2)+Y(3)+Y(3)+Y(3)+Y(4))
      SUM1=Y(2)+Y(2)
      SUM1=SUM1+SUM1
      SUM1=HT*(Y(1)+SUM1+Y(3))
      Z(1)=0.
      AUX1=Y(3)+Y(3)
      AUX1=AUX1+AUX1
      Z(2)=SUM2-HT*(Y(2)+AUX1+Y(4))
      IF(NDIM-5)10,9,9
    9 AUX1=Y(4)+Y(4)
      AUX1=AUX1+AUX1
      Z(5)=SUM1+HT*(Y(3)+AUX1+Y(5))
   10 Z(3)=SUM1
      Z(4)=SUM2
      RETURN
c     NDIM IS EQUAL TO 3
   11 SUM1=HT*(1.25*Y(1)+Y(2)+Y(2)-.25*Y(3))
      SUM2=Y(2)+Y(2)
      SUM2=SUM2+SUM2
      Z(3)=HT*(Y(1)+SUM2+Y(3))
      Z(1)=0.
      Z(2)=SUM1
   12 RETURN
      END



