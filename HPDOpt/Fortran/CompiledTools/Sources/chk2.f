      subroutine chk(neg,nix,niy,sigma5)
      dimension nix(1),niy(1),sigma5(5,5),idd(2),itt(2)
      data idd/1,-1/
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      iy=niy(n)
      itt(1)=iy
      itt(2)=ix
      nx=ix-ix/2*2
      ny=iy-iy/2*2
c      write(6,*) ix,iy,sigma5(ix,iy)
      if(nx.eq.0.and.ny.eq.0) go to 37
      if(nx.eq.0) go to 38
c niy(n) = 2 or 4
      i1=1
   31 continue
      sigma5(ix,iy)=sig2_1(itt,idd,i1,sigma5)
      go to 35
   38 continue
c nix(n) = 2 or 4
      i1=2      
      go to 31
   37 continue
c nix(n)=niy(n)= 2 or 4
      i1=2
      i2=1
      sigma5(ix,iy)=sig2_2(itt,idd,i1,i2,sigma5)
   35 continue
   34 continue
      return
      end
c
      function sig2_1(itt,idd,i1,sigma5)
      dimension sigma5(5,5),it(2),itt(1),idd(1)
      sig2_1=1.e+10
      do 100 i=1,2
      it(i)=itt(i)
  100 continue
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(2),it(1))
      sig2_1=amin1(sig2_1,sig)
   10 continue
      sig2_1=0.5*sig2_1
      return
      end
c
      function sig2_2(itt,idd,i1,i2,sigma5)
      dimension sigma5(5,5),it(2),itt(1),idd(1)
      sig2_2=1.e+10
      do 100 i=1,2
      it(i)=itt(i)
  100 continue
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(2),it(1))
      sig2_2=amin1(sig2_2,sig)
   10 continue
   20 continue
      sig2_2=0.5*sig2_2
      return
      end
