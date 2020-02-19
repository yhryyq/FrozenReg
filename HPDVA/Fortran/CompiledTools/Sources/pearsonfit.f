C Calculate the first 4 moments from a given a histogram to make the Pearsonfit:
C23456789012345678901234567890123456789012345678901234567890123456789072
      real*8 m,m1,m2,kapa,sum,sum2,sum3,sum4,b0,b1,b2,beta2,a,a1,a2,
     1       tmp,tmp2,tmp3,tmp4,sumf,sum32,sum23,sum22,beta1,s2s4,zp,
     1       c0,c1,deltz,zst,zz,pf,cf,ft,pi
      dimension f(5000),z(200000),pf(5000),cf(5000)
      dimension aa(5000),bb(5000),cc(5000),dd(5000)
c     call getarg(1,iopt)
      pi=3.141592653589793
      ckb1=0.05
      cka=1.5
      ckb=2.44
      eps=0.05
C for plot:
      open(10,file='R000.plt')
C temporary density & cum files:
      open(14,file='tmp.den')
      open(4,file='tmp.cum')
C output density file:
      open(15,file='R000.den')
      rewind(10)
      rewind(14)
      rewind(4)
      rewind(15)
C option codes data file:
      open(9,file='opt.dat')
      rewind(9)
C read in option codes:
      read(9,*) iopt,nn
      close(9)
C to store Pearsonfit equation info:
      open(9,file='ff.dat')
      rewind(9)
C given histogram file:
      open(8,file='ff.den')
      rewind(8)
C output cum density file:
      open(7,file='R000.cum')
      rewind(7)
c      write(6,*) ' key in scale factor '
c      read(5,*) ftr
      ftr=1.0
C The 4 moments:
      sum=0.0d0
      sum2=0.0d0
      sum3=0.0d0
      sum4=0.0d0
      zmin=1.e+10
      zmax=-zmin
      n=1
C This option will not be used:
      if(iopt.eq.1) then
  110 continue
      read(8,*,end=120) zz
      zz=ftr*zz
      z(n)=zz
      sum=sum+zz
      if(zmax.lt.zz) zmax=zz
      if(zmin.gt.zz) zmin=zz
      n=n+1
      go to 110
  120 continue
      n=n-1
      sum=sum/n
c      write(6,*) ' mean = ',sum
c      n100=0
c      i100=1
c      sum=0.0d0
c      do 111 i=1,n
c      n100=n100+1
c      sum=sum+z(i)
c      if(n100.eq.100) then
c      sum100(i100)=sum
c      write(6,*) ' i100, sum=',i100,sum100(i100)
c      sum=0.0d0
c      i100=i100+1
c      n100=0
c      endif
c  111 continue
c      if(n100.eq.0) then
c      i100=i100-1
c      else
c      sum100(i100)=sum
c      endif
c      write(6,*) ' i100 =',i100
c      sum=0.0d0
c      do 112 i=1,i100
c      sum=sum+sum100(i)
c  112 continue
c      sum=sum/n
c      write(6,*) ' sum =',sum      
      do 230 i=1,n
      tmp=z(i)-sum
      tmp2=tmp*tmp
      tmp3=tmp2*tmp
      tmp4=tmp3*tmp
      sum2=sum2+tmp2
      sum3=sum3+tmp3
      sum4=sum4+tmp4
  230 continue
      sum2=sum2/n
      sum3=sum3/n
      sum4=sum4/n
      z(1)=zmin
      n=21
      z(n)=zmax
C Read in histogram info and calculate the moments:
      else
      sumf=0.0d0
  100 continue
      read(8,*,end=200) zz,f(n)
      zz=ftr*zz
      z(n)=zz
c     if(zmax.lt.zz) zmax=zz
c     if(zmin.gt.zz) zmin=zz
      sumf=sumf+f(n)
      sum=sum+z(n)*f(n)
      n=n+1
      go to 100
  200 continue
      n=n-1
      zmin=z(1)
      zmax=z(n)
      deltz=(zmax-zmin)/(n-1)
      area=sumf*deltz
      sum=sum/sumf
      do 130 i=1,n
      ff=f(i)
      tmp=z(i)-sum
      tmp2=tmp*tmp
      tmp3=tmp2*tmp
      tmp4=tmp3*tmp
      sum2=sum2+ff*tmp2
      sum3=sum3+ff*tmp3
      sum4=sum4+ff*tmp4
      pf(i)=f(i)
  130 continue
c     call dqsf(deltz,pf,cf,n)
c     cfn=cf(n)
      cfn=area
      zz=z(1)-0.5*deltz
      szz=zz
      spf=0.
      cpf=0.
C Write out normalized histogram and its cum for plot:
      write(10,*) szz, spf
C
      write(7,*) szz, cpf
c     write(6,*) ' n= ',n
      do 373 i=1,n
      szz=zz
      spf=f(i)/cfn
      cpf=cpf+spf*deltz
c     write(6,*) ' i, spf = ',i,spf
      write(10,*) szz, spf
c     write(7,*) szz, cpf
c     write(6,*) szz, spf
      zz=zz+deltz
      szz=zz
      write(10,*) szz, spf
      write(7,*) szz, cpf
c     write(6,*) szz, spf
  373 continue
      spf=0. 
      write(10,*) szz, spf
c     write(6,*) szz, spf
c      write(10,*) 'a'
c      write(7,*) 'a'
      write(10,*) '&'
      write(7,*) '&'

c     write(6,*) 'a'
      sum2=sum2/sumf
      sum3=sum3/sumf
      sum4=sum4/sumf
c     write(6,*) 'sums = ',sum2,sum3,sum4
      endif
C Set up relationship of moments for Pearsonfit equations:
      sum32=sum3*sum3
      sum22=sum2*sum2
      sum23=sum22*sum2
c     write(6,*) 'sum23 = ',sum23
      beta1=sum32/sum23
c     write(6,*) 'beta1 = ',beta1
      beta2=sum4/sum22
      s2s4=sum2*sum4
      tmp=10.d0*s2s4-12.d0*sum32-18.d0*sum23
      b2=-(2.d0*s2s4-3.d0*sum32-6.d0*sum23)/tmp
      b1=-0.5d0*sum3*(1.d0+4.d0*b2)/sum2
      b0=-(1.0d0+3.d0*b2)*sum2
      a=-b1
      kapa=0.25d0*b1*b1/(b0*b2)
      sigma=dsqrt(sum2)
c     write(6,*) ' mean, u2, u3, u4 =',sum,sum2,sum3,sum4
c     write(6,*) ' b0, b1, b2, kapa =',b0,b1,b2,kapa
      write(6,*) ' sigma, beta1, beta2 ckb1 =', sigma,beta1,beta2,ckb1
      n3=(n-1)*nn+1
      if (n3 .lt. 400) n3=400
c      go to 3
      if(beta1.le.ckb1) then
         if(beta2.lt.2.9) go to 2
         if(beta2.gt.3.1) go to 7
c normal
c      write(6,*) ' Normal distr.'
       ic=8
c      write(6,*) ' ************** Normal distrib. fit **************'
       zz=sum-4.*sigma
       zst=zz-sum
       deltz=8.*sigma/(n3-1)
       n5=n3
       c1=1.d0/(dsqrt(2.d0*pi)*sigma)
       do 81 i=1,n5
        zp=zz
        pf(i)=c1*dexp(-0.5*((zz-sum)/sigma)**2)
        zz=zz+deltz
c       write(6,*) zp,pf(i)
  81   continue
      goto 1000
      else
      ckb2al=3.+0.99*cka*beta1
      ckb2au=3.+1.01*cka*beta1
      ckb2bl=3.+0.99*ckb*beta1
      ckb2bu=3.+1.01*ckb*beta1
c     write(6,*) 'al,au,bl,bu=',ckb2al,ckb2au,ckb2bl,ckb2bu
c      if(beta2.le.ckb2al) go to 1
c      if(beta2.lt.ckb2au) go to 3
c      if(beta2.le.ckb2bl) go to 6
      endif
      if(kapa.lt.0.0) go to 1
      if(dabs(kapa-1.0d0).lt.eps) go to 5
      if(kapa.gt.1.0) go to 6
    4 continue
      ic=4
      c1=0.5*b1/b2
      c0=b0-0.5*c1*b1
c    write(6,*) ' c0, c1 =',c0,c1
c     write(6,*) ' ********************  TYPE IV  ********************'
c      if(beta2.lt.ckb2bu) go to 5
      y0=1.
      zz=-sum
      zst=-sum
      deltz=0.999*z(n)/(n3-1)
c     deltz=(0.999*z(n)+sum)/(n3-1)
      n5=n3+5
      do 41 i=1,n5
      zp=zz
      call ftype4(y0,zp,c0,c1,a,b2,pf(i))
c     write(6,*) zp+sum,pf(i)
      zz=zz+deltz
   41 continue
      c2=-(a-c1)/dsqrt(b2*c0)
      c3=dsqrt(c0/b2)
      go to 1000
    1 continue
c      if((dabs(b2/b1).lt.0.001).and.(dabs(b2/b0).lt.0.001)) go to 3
      ic=1
      n5=n3
   15 continue
      call a1a2(b0,b1,b2,a1,a2)
      tmp=b2*(a2-a1)
      m1=-(a+a1)/tmp
      m2=(a+a2)/tmp
c     write(6,*) ' A1, A2, m1, m2 =',a1,a2,m1,m2
c     write(6,*) ' ********************  TYPE I  ********************'
      if(ic.eq.1.and.beta2.gt.ckb2al) go to 3
      y0=1.
      zst=a1
      if(m1.lt.0.0) then
        zst=0.99*a1
        if(a1.gt.0.0) zst=1.01*a1
      endif
      deltz=(0.99*a2-zst)/(n3-1)
      zz=zst
c     write(6,*) ' z-a1=',zz-a1
      do 11 i=1,n5
      zp=zz
      call ftype1(y0,zp,a1,a2,m1,m2,pf(i))
c     write(6,*) 'n5,i zs =',n5,i,zp+sum, pf(i)
      zz=zz+deltz
   11 continue
      go to 1000
    2 continue
      ic=2
      n5=n3
      beta1=0.0
      a=0.0
      b1=0.0
      b2=(3.-beta2)/(5.*beta2-9.)
      b0=-(1.+3.*b2)*sum2
c     write(6,*) ' ********************  TYPE II  ********************'
c     write(6,*) ' b0, b1, b2 =',b0,b1,b2
      go to 15
    3 continue
      ic=3
      b2=0.
      b1=-0.5*sum3/sum2
      a=-b1
      b0=-sum2      
      m=-(b0-a*b1)/(b1*b1)
      tmp=-b0/b1
c     write(6,*) ' ********************  TYPE III  ********************'
      y0=1.
      if (b1 .gt. 0.) then
       zst=z(1)
       deltz=(tmp-0.0001+sum-zst)/(n3-1)
      else
       zst=tmp+0.0001
       deltz=(z(n)-tmp-0.0001-sum)/(n3-1) 
      endif
      zz=zst
      n5=n3
      do 31 i=1,n5
      zp=zz-sum
c     write(6,*) 'y0,zp,b0,b1,m = ',y0,zp,b0,b1,m
      call ftype3(y0,zp,b0,b1,m,pf(i))
c     write(6,*) zp+sum, pf(i)
      zz=zz+deltz
   31 continue
      zst=zst-sum
      go to 1000
    5 continue
      ic=5
      n5=n3
      aa1=4.*(beta1+3.)
      bb1=2.*(beta1+2.)
      cc1=0.25*beta1
      test =bb1*bb1-4.*aa1*cc1
      rt1=0.5*(-bb1+sqrt(test))/aa1
      rt2=0.5*(-bb1-sqrt(test))/aa1
c     write(6,*) ' rt1,rt2=',rt1,rt2
c      ckb2=3.+2.44*beta1
      b2=rt1
c      if(abs(ckb2-rt1).gt.abs(ckb2-rt2)) b2=rt2
      b1=-0.5d0*sum3*(1.d0+4.d0*b2)/sum2
      b0=-(1.0d0+3.d0*b2)*sum2
      a=-b1
      kapa=0.25d0*b1*b1/(b0*b2)
      c1=0.5*b1/b2
      c2=-(a-c1)/b2
c     write(6,*) ' ********************  TYPE V  ********************'
c     write(6,*) ' b0, b1, b2 kapa =',b0,b1,b2,kapa
c     write(6,*) ' c1, c2 =',c1,c2
      y0=1.
      deltz=(z(n)-z(1))/(n3-1)
      zst=-0.99*c1
      sgn=1.
      if(c2.gt.0.0) then  
      zst=zst-(n3-1)*deltz
c     write(6,*) ' zst1 =',zst
      sgn=-1.
      if((zst+sum).gt.z(1)) then
      zst=z(1)-sum
c     write(6,*) ' zst2 =',zst
      deltz=(-0.99*c1-zst)/n3
      endif
      endif
c     write(6,*) ' zst =',zst
      zz=zst
      tmp3=(sgn*(zz+c1))**(1./b2)
      tmp4=dexp(c2/(zz+c1))
c     write(6,*) ' zz,tmp3,tmp4=',zz,tmp3,tmp4
      tmp2=zz+(n3-1)*deltz
      tmp3=(sgn*(tmp2+c1))**(1./b2)
      tmp4=dexp(c2/(tmp2+c1))
c     write(6,*) ' zt,tmp3,tmp4=',tmp2,tmp3,tmp4
      do 51 i=1,n5
      zp=zz
      call ftype5(y0,zp,a,b2,c1,sgn,pf(i))
c     write(6,*) zp/ftr, pf(i)*ftr
      zz=zz+deltz
   51 continue
      p=4.+(8.+4.*dsqrt(4.+beta1))/beta1
      gama=(p-2.)*dsqrt(sum2*(p-3.))
c      zst=sum-gama/(p-2.)
c      deltz=(z(n)-z(1))/(n3-1)
c      write(6,*) ' p gama zst =',p,gama,zst
c      zst=z(1)
c      zz=z(1)
c      do 52 i=1,n3+15
c      zp=zz
c      pf(i)=zp**(-p)*dexp(-gama/zp)
c      write(6,*) zp,pf(i)
c      zz=zz+deltz
   52 continue      
      go to 1000
    6 continue
      ic=6
      n5=n3+5
      test=b1*b1-4.*b0*b2
      call a1a2(b0,b1,b2,a1,a2)
      tmp=b2*(a2-a1)
      m1=-(a+a1)/tmp
      m2=(a+a2)/tmp
c     write(6,*) ' A1, A2, m1, m2 =',a1,a2,m1,m2
c     write(6,*) ' ********************  TYPE VI  ********************'
      if(beta2.lt.ckb2au) go to 3
c      if(beta2.gt.ckb2bl) go to 5
c      if(m2.lt.-1.0.and.(m1+m2).lt.0.0) then
      y0=1.
      if((z(1)-sum-a1).lt.0.0) z(1)=1.01*(sum+a1)
      zst=z(1)-sum
      deltz=(0.99*z(n)-z(1))/(n3-1)
      if(a2.gt.0.0) then 
      zz=a1-(n3-1)*deltz
      else
      zz=a2
c      if(zz.lt.z(1)) zz=z(1)-sum
      endif
      zst=zz
      do 61 i=1,n5
      zp=zz
      call ftype6(y0,zp,a1,a2,m1,m2,pf(i))
c     write(6,*) zp+sum, pf(i)
      zz=zz+deltz
   61 continue
      go to 1000
c      else
c      write(6,*) ' solution will be inserted in the future '
c      go to 2000
c      endif
    7 continue
      ic=7
      n5=n3
c     write(6,*) ' ********************  TYPE VII  ********************'
      y0=1.0
      beta1=0.
      b1=0.
      a=0.
      b2=(3.-beta2)/(5.*beta2-9.)
      b0=-(1.+3.*b2)*sum2
c     write(6,*) ' b0, b1, b2 =',b0,b1,b2
      zst=z(1)-sum
      zz=zst
      deltz=(z(n)-z(1))/(n3-1)
      do 71 i=1,n5
      zp=zz
      call ftype7(y0,zp,b0,b2,pf(i))
c     write(6,*) zp+sum, pf(i)
      zz=zz+deltz
   71 continue
 1000 continue
C Calculate cum density cf out of frequency pf:
      call dqsf(deltz,pf,cf,n5)
      ft=1./cf(n5)
C Write out Pearson fit equations' info:
      if(ic.eq.1) write(9,99) ic,sum,a1+sum,a2+sum,m1,m2,ft,ft
      if(ic.eq.2) write(9,99) ic,sum,a1+sum,a2+sum,m1,m2,ft,ft
      if(ic.eq.3) write(9,99) ic,sum,b1*sum-b0,b1,m,ft,ft,ft
      if(ic.eq.4) write(9,99) ic,sum,c0,c1-sum,b2,c2,c3,ft
      if(ic.eq.5) write(9,99) ic,sum,c1-sum,b2,c2,ft,ft,ft
      if(ic.eq.6) write(9,99) ic,sum,a1+sum,a2+sum,m1,m2,ft,ft
      if(ic.eq.7) write(9,99) ic,sum,b0,b2,ft,ft,ft,ft
      if(ic.eq.8) write(9,99) ic,sum,sigma,c1,ft,ft,ft,ft
c sabina change format to 7e12.3 for headings, was 7e12.4
   99 format(i3,7e12.3)
      close(9)
c     open(9,file='f1.den') 
c     open(9,file='R000.den') 
c     rewind(9)
      zz=zst+sum
c      zz=zst
      zmin=zz
c     szz=zz/ftr
c     spf=0.
c     write(10,*) szz,spf
c     write(7,*) szz,spf
c     xmin=szz
c     nden=0
      do 123 i=1,n5
C Normalize the frequency & cum:
      pf(i)=pf(i)/cf(n5)
      cf(i)=cf(i)/cf(n5)
C Write to temporary files:
      write(14,*) zz,pf(i)
      write(4,*) zz,cf(i)
c     nden=nden+1
c     write(7,*) szz,scf
c     szs=szz
c     endif
      zz=zz+deltz
  123 continue
      rewind(14)
      rewind(4)
C read back frequency & cum info for 6 sigma equivalence setup:
      do 124 k=1, n5
       read(14,*) aa(k),bb(k)
       read(4,*) cc(k),dd(k)
  124 continue
c     write(6,*) ' deltz =',deltz
      zmax=zz-deltz
      imin=0
      imax=0
      do 321 i=2,n5-1
      ii=n5-i+1
      if(imin.eq.1) go to 331
      if(cf(i).lt.0.00135) then
      zmin=zmin+deltz
      else
c     write(6,*) ' i, zmin, cf(i-1), cf(i) =', i,zmin,cf(i-1),cf(i)
C The 6 sigma equivalent minimum:
      zmin=zmin+(0.00135-cf(i-1))/(cf(i)-cf(i-1))*deltz
      imin=1
      endif
  331 continue
      if(imax.eq.1) go to 341
      if(cf(ii).gt.0.99865) then
      zmax=zmax-deltz
      else
c     write(6,*) ' ii, zmax, cf(ii), cf(ii+1) =',ii,zmax,cf(ii),cf(ii+1)
C The 6 sigma equivalent maximum:
      zmax=zmax-deltz+(0.99865-cf(ii))/(cf(ii+1)-cf(ii))*deltz
      imax=1
      endif
  341 continue
      if(imax.eq.1.and.imin.eq.1) go to 351
  321 continue
  351 continue
c     write(6,*) ' zmin,zmax (equivalent to 6 sigma spread)=',zmin,zmax
C To determine 6 sigma equivalent initial and end elements in the arrays:
      do 125 k=1,n5
        minit=k
       if (aa(k) .gt. zmin) then
        btmp=bb(k-1)+(bb(k)-bb(k-1))*(zmin-aa(k-1))/(aa(k)-aa(k-1))
        minit=k-1
        aa(minit)=zmin
        cc(minit)=zmin
        bb(minit)=btmp
        go to 225
       endif
 125  continue
 225  continue
      do 126 k=1,n5
        mend=k
       if (aa(k) .ge. zmax) then
        btmp=bb(k-1)+(bb(k)-bb(k-1))*(zmax-aa(k-1))/(aa(k)-aa(k-1))
        aa(mend)=zmax
        cc(mend)=zmax
        bb(mend)=btmp
        go to 226
       endif
 126  continue
 226  continue
C Write out density & cum distribution files:
      write(15,*) 6.0, aa(minit), aa(mend), mend-minit+1
c     write(15,*) aa(minit),0.
      write(15,*) aa(minit),bb(minit)
      write(10,*) aa(minit),0.
      write(10,*) aa(minit),bb(minit)
      write(7,*) cc(minit),0.
      do 127 k=minit+1,mend-1
      write(15,*) aa(k),bb(k)
      write(10,*) aa(k),bb(k)
      write(7,*) cc(k),dd(k)
 127  continue
      write(15,*) aa(mend),bb(mend)
c     write(15,*) aa(mend),0.
      write(10,*) aa(mend),bb(mend)
      write(10,*) aa(mend),0.
      write(7,*) cc(mend),1.
      close(10)
      close(14)
      close(4)
      close(15)
      close(7)
c     write(6,*) (pf(i),i=1,n3+5)
 2000 continue
C Write out results:
      open(9,file='R000.ans')
      rewind(9)
        write(9,*) ' '
        write(9,*) '****************************************************
     1**************************'
        write(9,*) ' Using the Pearson System (PS) Fit '
        write(9,*) ' '
      write(9,113) 6,0.00135,0.99865
  113 format( ' For spread EQUIVALENT to',i2,
     1' sigma ( i.e., F(zmin)=',f8.5,'   F(zmax)=',f8.5,' ),')
      write(9,*) ' '
      write(9,112) zmin,zmax
  112 format( ' THE LOWER & UPPER z VALUES ARE:  zmin =',f14.6,',  zmax
     1=',f14.6)
      write(9,*) ' '
      write(9,*) ' THE TOTAL SPREAD OF z IS:',zmax-zmin
        write(9,*) ' '
      write(6,*) ' '
        write(6,*) '****************************************************
     1**************************'
      write(6,*) ' Using the Pearson System (PS) Fit '
      write(6,*) ' '
      write(6,113) 6,0.00135,0.99865
      write(6,*) ' '
      write(6,112) zmin,zmax
      write(6,*) ' '
      write(6,*) ' The total spread of z is:',zmax-zmin
        write(6,*) ' '
        write(9,*) '****************************************************
     1**************************'
        write(6,*) '****************************************************
     1**************************'
      write(6,*) ' '
      write(6,77) sum,sigma
   77 format(' Mean          =',e12.4,',  Sigma          =',e12.4)
      write(6,*) ' '
      write(6,78) sum3,sum4
   78 format(' 3rd C. Moment =',e12.4,',  4th C. Moment  =',e12.4)
        write(9,*) ' '
        write(9,*) '     Mean            Sigma        3rd C. Moment     
     14th C. Moment'
        write(9,*) ' ---------------------------------------------------
     1--------------'
        write(9,*) ' '
        write(9,12) sum,sigma,sum3,sum4
   12 format(e12.4,5x,e12.4,5x,e12.4,5x,e12.4)
       write(9,*) ' '
        write(9,*) '****************************************************
     1**************************'
      write(9,*) ' '
        close(9)
      write(6,*) ' '
        write(6,*) '****************************************************
     1**************************'
      write(6,*) ' '
c       write(6,*) ' *** Please IGNORE the following SYSTEM MESSAGE ***'
      stop
      end
      subroutine a1a2(b0,b1,b2,a1,a2)
      real*8 b0,b1,b2,a1,a2,tmp
      tmp=dsqrt(b1*b1-4.d0*b0*b2)
      a1=0.5d0*(-b1-tmp)/b2
      a2=0.5d0*(-b1+tmp)/b2
      if(a1.gt.a2) then
      tmp=a1
      a1=a2
      a2=tmp
      endif
      return
      end
      subroutine ftype1(y0,z,a1,a2,m1,m2,y)
      real*8 m1,m2,a1,a2,z,y
      y=y0*((z-a1)**m1*(a2-z)**m2)
      return
      end
      subroutine ftype4(y0,z,c0,c1,a,b2,y)
      real*8 z,c0,c1,a,b2,tmp1,tmp2,tmp3,tmp4,y
      tmp1=-c0-b2*(z+c1)**2
      tmp2=0.5/b2
      tmp3=-(a-c1)/dsqrt(b2*c0)
      tmp4=dsqrt(c0/b2)
      y=y0*tmp1**tmp2*dexp(tmp3*datan((z+c1)/tmp4))
      return
      end
      subroutine ftype3(y0,z,b0,b1,m,y)
      real*8 z,b0,b1,m,y
      y=y0*(-b0-z*b1)**m*dexp(z/b1)
      return 
      end
      subroutine ftype5(y0,z,a,b2,c1,sgn,y)
      real*8 z,a,b2,c1,y
      y=y0*(sgn*(z+c1))**(1./b2)*dexp(-(a-c1)/b2/(z+c1))
      return
      end
      subroutine ftype6(y0,z,a1,a2,m1,m2,y)
      real*8 z,a1,a2,m1,m2,y
      y=y0*(z-a1)**m1*(z-a2)**m2
      return
      end
      subroutine ftype7(y0,z,b0,b2,y)
      real*8 z,b0,b2,y
      y=y0*(-b0-b2*z*z)**(0.5/b2)
      return
      end
