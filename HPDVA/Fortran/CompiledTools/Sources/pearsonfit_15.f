c23456789012345678902234567890423456789052345678906234567890623456789072
c Fortran IV program "pearsonfit_15.f"
c
c Date : June 15, 2015
c
c Authors : Chun Li and Sabina Saib
c          Equations provided by Jean Parks
c
c
c Purpose : To create Pearson System fitted density distribution from equally
c           spaced histogram data or statistics of the data only.
c
c Method : Based on computed first 4 central moments from histogram data or
c          statistic data input, Pearson system fit is evaluated and one of the
c          eight types of fit is chosen to compute the density distribution.
c          ( for detail, see ..... )
c
c Input : "f1.den" :  file with histogram data or statistics of the data only
c         "opt.dat" : file with option codes
c
c Output : data used in plot saved in file "ff.dat"
c          density distribution saved in file named "life.plt"
c          cumulative distribution saved in file named "cum.dat" 
c
      real*8 m,m1,m2,kapa,sum,sum2,sum3,sum4,b0,b1,b2,beta2,a,a1,a2,
     1       tmp,tmp2,tmp3,tmp4,sumf,sum32,sum23,sum22,beta1,s2s4,zp,
     1       c0,c1,c2,deltz,zst,zz,pf,cf,ft,pi,
     1       t0,t1,t2,wbeta1
      dimension f(5000),z(200000),pf(5000),cf(5000)
      dimension aa(5000),bb(5000),cc(5000),dd(5000)
      pi=3.141592653589793
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ constants for type check $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$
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
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ read file with option codes $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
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
      sumf=0.0d0
  110 continue
c$$$$$$$$$$$$$$$$$$$$$$$
c$ read histogram file $
c$$$$$$$$$$$$$$$$$$$$$$$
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
c$$$$$$$$$$$$$$$$$$$$$$$
c$ read histogram file $
c$$$$$$$$$$$$$$$$$$$$$$$
      read(8,*,end=200) zz,f(n)
      zz=ftr*zz
      z(n)=zz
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
c$$$$$$$$$$$$$$
c$ sum = mean $
c$$$$$$$$$$$$$$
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
      write(10,*) szz,spf
      zz=zz+deltz
      szz=zz
      write(10,*) szz,spf
      write(7,*) szz, cpf
  373 continue
      spf=0.
      write(10,*) szz,spf
      write(10,*) '&'
      write(7,*) '&'
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ sum2 = second central moment $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$      
      sum2=sum2/sumf
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ sum3 = third central moment $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      sum3=sum3/sumf
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ sum4 = fourth central moment $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      sum4=sum4/sumf
      endif
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ compute Pearson fit constants $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      sum32=sum3*sum3
      sum22=sum2*sum2
      sum23=sum22*sum2
      beta1=sum32/sum23
      beta2=sum4/sum22
      s2s4=sum2*sum4
      tmp=10.d0*s2s4-12.d0*sum32-18.d0*sum23
      b2=-(2.d0*s2s4-3.d0*sum32-6.d0*sum23)/tmp
      b1=-0.5d0*sum3*(1.d0+4.d0*b2)/sum2
      b0=-(1.0d0+3.d0*b2)*sum2
      a=-b1
      kapa=0.25d0*b1*b1/(b0*b2)
      sigma=dsqrt(sum2)
      n3=(n-1)*nn+1
c      write(6,*) 'beta1=',beta1
c      write(6,*) 'beta2=',beta2
c      write(6,*) 'kapa=',kapa
c      write(6,*) 'a=',a
c      write(6,*) 'b0=',b0
c      write(6,*) 'b1=',b1
c      write(6,*) 'b2=',b2
      if (n3 .lt. 400) n3=400
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ check type of Pearson fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ if beta1 <= ckb1 = 0.05, treating the fit as beta1 = 0.0 $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      if(beta1.le.ckb1) then
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ if beta1 <= 0.05 and beta2 < 2.9, treating the fit as type II $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$ 
         if(beta2.lt.2.9) go to 2
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ if beta1 <= 0.05 and beta2 > 3.1, treating the fit as type VII $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
         if(beta2.gt.3.1) go to 7
    8 continue
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ if beta1 <= 0.05 and 2.9 < beta2 < 3.1, treating the fit as normal $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
       ic=8
c       write(6,*) ' *********  Normal distribution fit  **************'
       zz=sum-4.*sigma
       zst=zz-sum
       deltz=8.*sigma/(n3-1)
       n5=n3
       c1=1.d0/(dsqrt(2.d0*pi)*sigma)
       do 81 i=1,n5
        zp=zz
c$$$$$$$$$$$$$$$$$$$$$$
c$ compute normal fit $
c$ range = +- 4*sigma $
c$$$$$$$$$$$$$$$$$$$$$$
        pf(i)=c1*dexp(-0.5*((zz-sum)/sigma)**2)
        zz=zz+deltz
   81 continue
      go to 1000
      else
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ For case of beta1 > ckb1 = 0.05 $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ lower and upper bound of beta2 of type III fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
cc      ckb2al=3.+0.99*cka*beta1
cc      ckb2au=3.+1.01*cka*beta1
       ckb2al=3.+0.91*cka*beta1
       ckb2au=3.+1.04*cka*beta1
c      write(6,*) 'ckb2al=',ckb2al
c      write(6,*) 'ckb2au=',ckb2au
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ lower and upper bound of beta2 of type V fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      ckb2bl=3.+0.99*ckb*beta1
      ckb2bu=3.+1.01*ckb*beta1
      endif
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ For kapa < 0.0, try type I fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      if(kapa.lt.0.0) go to 1
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ For (1.- eps) <= kapa <= (1. + eps), try type V fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      if(dabs(kapa-1.0d0).le.eps) go to 5
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ For kapa > 1.0, try type VI fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      if(kapa.gt.1.0) go to 6
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ For (1.-eps) => kapa >= 0.0, try type IV fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
    4 continue
c$$$$$$$$$$$$$$$
c$ type IV fit $
c$$$$$$$$$$$$$$$
      ic=4
      c1=0.5*b1/b2
      c0=b0-0.5*c1*b1
c      write(6,*) ' **************  TYPE IV Pearson fit  **************'
      y0=1.
      zz=-sum
      zst=-sum
      deltz=0.999*z(n)/(n3-1)
      n5=n3+5
      do 41 i=1,n5
      zp=zz
c$$$$$$$$$$$$$$$$$$$$$$$
c$ compute type IV fit $
c$$$$$$$$$$$$$$$$$$$$$$$
      call ftype4(y0,zp,c0,c1,a,b2,pf(i))
      zz=zz+deltz
   41 continue
      c3=dsqrt(c0/b2)
      c2=(a-c1)/(b2*c3)
cc      c2=-(a-c1)/dsqrt(b2*c0)
cc      c3=dsqrt(c0/b2)
      go to 1000
    1 continue
c$$$$$$$$$$$$$$
c$ type I fit $
c$$$$$$$$$$$$$$
      ic=1
      n5=n3
   15 continue
      call a1a2(b0,b1,b2,a1,a2)
      tmp=b2*(a2-a1)
      m1=-(a+a1)/tmp
      m2=(a+a2)/tmp

c      write(6,*) ' **************  TYPE I Pearson fit  **************'
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ For type I fit, if beta2 in the bound of type III, treating the fit as type III $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      if(ic.eq.1.and.beta2.ge.ckb2al) go to 3
      y0=1.
      zst=a1
      if(m1.lt.0.0) then
        zst=0.99*a1
        if(a1.gt.0.0) zst=1.01*a1
      endif
      deltz=(0.99*a2-zst)/(n3-1)
      zz=zst
      do 11 i=1,n5
      zp=zz
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ compute type I or type II fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      call ftype1(y0,zp,a1,a2,m1,m2,pf(i))
      zz=zz+deltz
   11 continue
      go to 1000
    2 continue
c$$$$$$$$$$$$$$$
c$ type II fit $
c$$$$$$$$$$$$$$$
      ic=2
      n5=n3
      a1 = dsqrt((2.0*sum2*beta2)/(3.0 - beta2))
      m  = (5.0*beta2 - 9.0)/(2.0*(3.0-beta2))
c      write(6,*) ' **************  TYPE II Pearson fit  **************'
      y0=1.
      zst=-0.99*a1
      deltz=(1.98*a1)/(n3-1)
      zz = zst
      do 12 i=1,n5
      zp=zz
c$$$$$$$$$$$$$$$$$$$
c$ compute type II $
c$$$$$$$$$$$$$$$$$$$
      call ftype2(y0,zp,a1,m,pf(i))
      zz=zz+deltz
   12 continue
      go to 1000
    3 continue
c$$$$$$$$$$$$$$$$
c$ type III fit $
c$$$$$$$$$$$$$$$$
      ic=3
c     b2=0.
      sum2=(sum3**2/beta1)**0.333333
      b1=-0.5*sum3/sum2
      a=-b1
      b0=-sum2      
      m=-(b0-a*b1)/(b1*b1)
      tmp=-b0/b1
c      write(6,*) ' **************  TYPE III Pearson fit  **************'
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
cc      zp=zz-sum
      zp=zz
c$$$$$$$$$$$$$$$$$$$$$$$$
c$ compute type III fit $
c$$$$$$$$$$$$$$$$$$$$$$$$
      call ftype3(y0,zp,b0,b1,m,pf(i))
      zz=zz+deltz
   31 continue
cc      zst=zst-sum
      go to 1000
    5 continue
c$$$$$$$$$$$$$$
c$ type V fit $
c$$$$$$$$$$$$$$
      ic=5
      n5=n3
cc      aa1=4.*(beta1+3.)
cc      bb1=2.*(beta1+2.)
cc      cc1=0.25*beta1
cc      test =bb1*bb1-4.*aa1*cc1
cc      rt1=0.5*(-bb1+sqrt(test))/aa1
cc      rt2=0.5*(-bb1-sqrt(test))/aa1
cc      b2=rt1
cc      b1=-0.5d0*sum3*(1.d0+4.d0*b2)/sum2
cc      b0=-(1.0d0+3.d0*b2)*sum2
cc      a=-b1
cc      kapa=0.25d0*b1*b1/(b0*b2)
cc    sum2=(sum3**2/beta1)**0.333333
      t2=32.0-beta1
      t1= 6.0*(13.0*beta1+16.0)
      t0= 9.0*beta1*(4.0*beta1+7.0)
      wbeta1= (t1+dsqrt(t1**2-4.0*t0*t2))/(2.0*t2)
      beta2=wbeta1
      b2=-(2.0*beta2-3.0*beta1-6.0)/(10.0*beta2-12.0*beta1-18.0)
      b1=-sum3*(1.0+4.0*b2)/(2.0*sum2)
      a=-b1
      b0=-sum2*(1.0+3.0*b2)
      c1=0.5*b1/b2
      c2=-(a-c1)/b2

c      write(6,*) ' **************  TYPE V Pearson fit  **************'
      y0=1.0d0
      deltz=(z(n)-z(1))/(n3-1)
      zst=-0.99d0*c1
c      write(6,*) 'beta1=',beta1
c      write(6,*) 'wbeta1=',wbeta1
c      write(6,*) 'beta2=',beta2
c        write(6,*) 'kapa=',kapa
c      write(6,*) 'a=',a
c      write(6,*) 'b0=',b0
c      write(6,*) 'b1=',b1
c      write(6,*) 'b2=',b2
c      write(6,*) 'c1=',c1
c      write(6,*) 'c2=',c2
c      write(6,*) 't0=',t0
c      write(6,*) 't1=',t1
c      write(6,*) 't2=',t2
      sgn=1.
      if(c2.gt.0.0d0) then  
      zst=zst-(n3-1)*deltz
      sgn=-1.
      if((zst+sum).gt.z(1)) then
      zst=z(1)-sum
      deltz=(-0.99d0*c1-zst)/n3
      endif
      endif
      zz=zst

c      write(6,*) 'deltz=',deltz
c      write(6,*) 'zst=',zst
c      write(6,*) 'sum2=',sum2
c      write(6,*) 'sum3=',sum3
c       write(6,*) 'sgn=',sgn
cc      tmp3=(sgn*(zz+c1))**(sgn/b2)
cc      tmp4=dexp(c2/(zz+c1))
cc      tmp2=zz+(n3-1)*deltz
cc      tmp3=(sgn*(tmp2+c1))**(1./b2)
cc      tmp4=dexp(c2/(tmp2+c1))
      do 51 i=1,n5
      zp=zz
c$$$$$$$$$$$$$$$$$$$$$$
c$ compute type V fit $
c$$$$$$$$$$$$$$$$$$$$$$
      call ftype5(y0,zp,a,b2,c1,sgn,pf(i))
      zz=zz+deltz
   51 continue
cc    p=4.+(8.+4.*dsqrt(4.+beta1))/beta1
cc    gama=(p-2.)*dsqrt(sum2*(p-3.))
cc 52 continue      
      go to 1000
    6 continue
c$$$$$$$$$$$$$$$
c$ type VI fit $
c$$$$$$$$$$$$$$$
      ic=6
      n5=n3+5
      test=b1*b1-4.*b0*b2
      call a1a2(b0,b1,b2,a1,a2)
      tmp=b2*(a2-a1)
      m1=-(a+a1)/tmp
      m2=(a+a2)/tmp
c      write(6,*) ' **************  TYPE VI Pearson fit  **************'
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ If beta2 in the bound of type III, treating the fit as type III $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      if(beta2.le.ckb2au) go to 3
      y0=1.
      if((z(1)-sum-a1).lt.0.0) z(1)=1.01*(sum+a1)
      zst=z(1)-sum
      deltz=(0.99*z(n)-z(1))/(n3-1)
      if(a2.gt.0.0) then 
      zz=a1-(n3-1)*deltz
      else
      zz=a2
      endif
      zst=zz
      do 61 i=1,n5
      zp=zz
c$$$$$$$$$$$$$$$$$$$$$$$
c$ compute type VI fit $
c$$$$$$$$$$$$$$$$$$$$$$$
      call ftype6(y0,zp,a1,a2,m1,m2,pf(i))
      zz=zz+deltz
   61 continue
      go to 1000
    7 continue
c type VII fit
      ic=7
      n5=n3
c      write(6,*) ' **************  TYPE VII Pearson fit  **************'
      y0=1.0
      beta1=0.
      b1=0.
      a=0.
cc      b2=(3.-beta2)/(5.*beta2-9.)
cc      b0=-(1.+3.*b2)*sum22
      b0=(-2.*sum2*beta2)/(5.0*beta2-9.0)
      b2=(3.0-beta2)/(5.0*beta2-9.0)
      zst=z(1)-sum
      zz=zst
      deltz=(z(n)-z(1))/(n3-1)
      do 71 i=1,n5
      zp=zz
c$$$$$$$$$$$$$$$$$$$$$$$$
c$ compute type VII fit $
c$$$$$$$$$$$$$$$$$$$$$$$$
      call ftype7(y0,zp,b0,b2,pf(i))
      zz=zz+deltz
   71 continue
 1000 continue
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ compute cumulative distribution stored in array "cf" $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      call dqsf(deltz,pf,cf,n5)
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ ft=factor to normalize area of density distribution to 1. $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      ft=1./cf(n5)
C Write out Pearson fit equations' info:
c      if(ic.eq.1) write(9,99) ic,sum,a1+sum,a2+sum,m1,m2,ft,ft
c      if(ic.eq.2) write(9,99) ic,sum,a1+sum,a2+sum,m1,m2,ft,ft
c      if(ic.eq.3) write(9,99) ic,sum,b1*sum-b0,b1,m,ft,ft,ft
c      if(ic.eq.4) write(9,99) ic,sum,c0,c1-sum,b2,c2,c3,ft
c      if(ic.eq.5) write(9,99) ic,sum,c1-sum,b2,c2,ft,ft,ft
c      if(ic.eq.6) write(9,99) ic,sum,a1+sum,a2+sum,m1,m2,ft,ft
c      if(ic.eq.7) write(9,99) ic,sum,b0,b2,ft,ft,ft,ft
c      if(ic.eq.8) write(9,99) ic,sum,sigma,c1,ft,ft,ft,ft
c sabina change format to 7e12.3 for headings, was 7e12.4
c   99 format(i3,7e12.3)
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ write file named "ff.dat" , data used in plot parameter file $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      if(ic.eq.1) write(9,99) ic,sum,a1+sum,a2+sum,m1,m2,ft,ft,sigma,
     1                        skew,skur,beta1,beta2
      if(ic.eq.2) write(9,99) ic,sum,a1+sum,a1+sum,m,m,ft,ft,sigma,
     1                        skew,skur,beta1,beta2
      if(ic.eq.3) write(9,99) ic,sum,b1*sum-b0,b1,m,ft,ft,ft,sigma,
     1                        skew,skur,beta1,beta2
      if(ic.eq.4) write(9,99) ic,sum,c0,c1-sum,b2,c2,c3,ft,sigma,
     1                        skew,skur,beta1,beta2
      if(ic.eq.5) write(9,99) ic,sum,c1-sum,b2,c2,ft,ft,ft,sigma,
     1                        skew,skur,beta1,beta2
      if(ic.eq.6) write(9,99) ic,sum,a1+sum,a2+sum,m1,m2,ft,ft,sigma,
     1                        skew,skur,beta1,beta2
      if(ic.eq.7) write(9,99) ic,sum,b0,b2,ft,ft,ft,ft,sigma,
     1                        skew,skur,beta1,beta2
      if(ic.eq.8) write(9,99) ic,sum,sigma,c1,ft,ft,ft,ft,sigma,
     1                        skew,skur,beta1,beta2
c************sabina change format to .3 from .4
   99 format(i3,12e12.3)
      close(9)
      zz=zst+sum
      zmin=zz
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ write density distribution files "tmp.den, tmp.cum" $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      do 123 i=1,n5
C Normalize the frequency & cum:
      pf(i)=pf(i)/cf(n5)
      cf(i)=cf(i)/cf(n5)
C Write to temporary files:
      write(14,*) zz,pf(i)
      write(4,*) zz,cf(i)
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c$ write cumulative distribution file "cum.dat" $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$      
c     if(scf.lt.0.9999) write(7,*) szz,scf
      zz=zz+deltz
  123 continue
      rewind(14)
      rewind(4)
C read back frequency & cum info for 6 sigma equivalence setup:
      do 124 k=1, n5
       read(14,*) aa(k),bb(k)
       read(4,*) cc(k),dd(k)
  124 continue
      zmax=zz-deltz
      imin=0
      imax=0
      do 321 i=2,n5-1
      ii=n5-i+1
      if(imin.eq.1) go to 331
      if(cf(i).lt.0.00135) then
      zmin=zmin+deltz
      else
C The 6 sigma equivalent minimum:
      zmin=zmin+(0.00135-cf(i-1))/(cf(i)-cf(i-1))*deltz
      imin=1
      endif
  331 continue
      if(imax.eq.1) go to 341
      if(cf(ii).gt.0.99865) then
      zmax=zmax-deltz
      else
C The 6 sigma equivalent maximum:
      zmax=zmax-deltz+(0.99865-cf(ii))/(cf(ii+1)-cf(ii))*deltz
      imax=1
      endif
  341 continue
      if(imax.eq.1.and.imin.eq.1) go to 351
  321 continue
  351 continue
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
      write(10,*) aa(mend),bb(mend)
      write(10,*) aa(mend),0.
      write(7,*) cc(mend),1.
      close(10)
      close(14)
      close(4)
      close(15)
      close(7)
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
c      write(6,*) ' '
c        write(6,*) '****************************************************
c     1**************************'
c      write(6,*) ' Using the Pearson System (PS) Fit '
c      write(6,*) ' '
c      write(6,113) 6,0.00135,0.99865
c      write(6,*) ' '
c      write(6,112) zmin,zmax
c      write(6,*) ' '
c      write(6,*) ' The total spread of z is:',zmax-zmin
c        write(6,*) ' '
        write(9,*) '****************************************************
     1**************************'
c        write(6,*) '****************************************************
c     1**************************'
c      write(6,*) ' '
c      write(6,77) sum,sigma
   77 format(' Mean          =',e12.4,',  Sigma          =',e12.4)
c      write(6,*) ' '
c      write(6,78) sum3,sum4
   78 format(' 3rd C. Moment =',e12.4,',  4th C. Moment  =',e12.4)
        write(9,*) ' '
        write(9,*) '     Mean            Sigma        3rd C. Moment     
     14th C. Moment'
        write(9,*) ' ---------------------------------------------------
     1--------------'
        write(9,*) ' '
        write(9,129) sum,sigma,sum3,sum4
  129 format(e12.4,5x,e12.4,5x,e12.4,5x,e12.4)
       write(9,*) ' '
        write(9,*) '****************************************************
     1**************************'
      write(9,*) ' '
        close(9)
c      write(6,*) ' '
c        write(6,*) '****************************************************
c     1**************************'
c      write(6,*) ' '
c       write(6,*) ' *** Please IGNORE the following SYSTEM MESSAGE ***'
      stop
      end
      subroutine a1a2(b0,b1,b2,a1,a2)
c$$$$$$$$$$$$$$$$$$$$
c$ compute contants $
c$$$$$$$$$$$$$$$$$$$$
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
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c $ compute type I or II Pearson fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      real*8 m1,m2,a1,a2,z,y
      y=y0*((z-a1)**m1*(a2-z)**m2)
      return
      end
      subroutine ftype2(y0,z,a1,m,y)
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c $ compute type II Pearson fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      real*8 m,a1,z,y
      y=y0*(a1**2 - z**2)**m
      return
      end
      subroutine ftype4(y0,z,c0,c1,a,b2,y)
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c $ compute type IV Pearson fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      real*8 z,c0,c1,a,b2,tmp1,tmp2,tmp3,tmp4,y
      tmp1=-c0-b2*(z+c1)**2
      tmp2=0.5/b2
      tmp4=dsqrt(c0/b2)
      tmp3=(a-c1)/(b2*tmp4)
      y=y0*tmp1**tmp2*dexp(tmp3*datan((z+c1)/tmp4))
      return
      end
      subroutine ftype3(y0,z,b0,b1,m,y)
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c $ compute type III Pearson fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      real*8 z,b0,b1,m,y
      y=y0*(-b0-z*b1)**m*dexp(z/b1)
      return 
      end
      subroutine ftype5(y0,z,a,b2,c1,sgn,y)
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c $ compute type V Pearson fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      real*8 z,a,b2,c1,y
      y=y0*(sgn*(z+c1))**(1.0/b2)*dexp(-(a-c1)/b2/(z+c1))
      return
      end
      subroutine ftype6(y0,z,a1,a2,m1,m2,y)
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c $ compute type VI Pearson fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      real*8 z,a1,a2,m1,m2,y
      if(a2.lt.0.0d0)then
      y=y0*(z-a1)**m1*(z-a2)**m2
      else
        y=y0*(a1-z)**m1*(a2-z)**m2
      endif
      return
      end
      subroutine ftype7(y0,z,b0,b2,y)
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
c $ compute type VII Pearson fit $
c$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
      real*8 z,b0,b2,y
      y=y0*(-b0-b2*z*z)**(0.5/b2)
      return
      end
