      subroutine chk(neg,nix,niy,niz,sigma5)
      dimension nix(1),niy(1),niz(1),sigma5(5,5,5)
     1,idd(2),itt(3)
      data idd/1,-1/
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      iy=niy(n)
      iz=niz(n)
      itt(1)=iz
      itt(2)=iy
      itt(3)=ix
      nx=ix-ix/2*2
      ny=iy-iy/2*2
      nz=iz-iz/2*2
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0) go to 39
      if(nx.eq.0.and.ny.eq.0) go to 37
      if(ny.eq.0.and.nz.eq.0) go to 47
      if(nz.eq.0.and.nx.eq.0) go to 57
      if(nx.eq.0) go to 38
      if(nz.eq.0) go to 48
c nix(n) odd, niy(n) even,niz(n) odd
      i1=2
   31 continue
      sigma5(ix,iy,iz)=sig3_1(itt,idd,i1,sigma5)
      go to 35
   38 continue
c nix(n) = even, niy(n) odd, niz(n) odd
      i1=3      
      go to 31
   48 continue
c nix(n) = odd, niy(n) odd, niz(n) even 
      i1=1     
      go to 31
   37 continue
c nix(n), niy(n) even, niz(n) odd
      i1=3
      i2=2
   41 continue
      sigma5(ix,iy,iz)=sig3_2(itt,idd,i1,i2,sigma5)
      go to 35
   47 continue
c niy(n), niz(n) even, nix(n) odd
      i1=2
      i2=1
      go to 41
   57 continue
c niz(n), nix(n) even, niy(n) odd
      i1=3
      i2=1
      go to 41
   39 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=3
      i2=2
      i3=1
      sigma5(ix,iy,iz)=sig3_3(itt,idd,i1,i2,i3,sigma5)
   35 continue
   34 continue
      return
      end
c
      function sig3_1(itt,idd,i1,sigma5)
      dimension sigma5(5,5,5),it(3),itt(1),idd(1)
      sig3_1=1.e+10
      do 100 i=1,3
      it(i)=itt(i)
  100 continue
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(3),it(2),it(1))
      sig3_1=amin1(sig3_1,sig)
   10 continue
      sig3_1=0.5*sig3_1
      return
      end
c
      function sig3_2(itt,idd,i1,i2,sigma5)
      dimension sigma5(5,5,5),it(3),itt(1),idd(1)
      sig3_2=1.e+10
      do 100 i=1,3
      it(i)=itt(i)
  100 continue
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(3),it(2),it(1))
      sig3_2=amin1(sig3_2,sig)
   10 continue
   20 continue
      sig3_2=0.5*sig3_2
      return
      end
c
      function sig3_3(itt,idd,i1,i2,i3,sigma5)
      dimension sigma5(5,5,5),it(3),itt(1),idd(1)
      sig3_3=1.e+10
      do 100 i=1,3
      it(i)=itt(i)
  100 continue
      do 30 k=1,2
      it(i3)=itt(i3)+idd(k)
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(3),it(2),it(1))
      sig3_3=amin1(sig3_3,sig)
   10 continue
   20 continue
   30 continue
      sig3_3=0.5*sig3_3
      return
      end
