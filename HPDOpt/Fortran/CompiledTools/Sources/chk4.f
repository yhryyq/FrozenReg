      subroutine chk(neg,nix,niy,niz,niw,sigma5)
      dimension nix(1),niy(1),niz(1),niw(1),sigma5(5,5,5,5)
     1,idd(2),itt(4)
      data idd/1,-1/
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      iy=niy(n)
      iz=niz(n)
      iw=niw(n)
      itt(1)=iw
      itt(2)=iz
      itt(3)=iy
      itt(4)=ix
c      write(6,*) ix,iy,iz,iw,sigma5(ix,iy,iz,iw)
      nx=ix-ix/2*2
      ny=iy-iy/2*2
      nz=iz-iz/2*2
      nw=iw-iw/2*2
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 49
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0) go to 39
      if(nx.eq.0.and.ny.eq.0.and.nw.eq.0) go to 36
      if(nx.eq.0.and.nz.eq.0.and.nw.eq.0) go to 46
      if(ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 56
      if(nx.eq.0.and.ny.eq.0) go to 37
      if(ny.eq.0.and.nz.eq.0) go to 47
      if(nz.eq.0.and.nx.eq.0) go to 57
      if(nx.eq.0.and.nw.eq.0) go to 67
      if(ny.eq.0.and.nw.eq.0) go to 77
      if(nz.eq.0.and.nw.eq.0) go to 87
      if(nx.eq.0) go to 38
      if(nz.eq.0) go to 48
      if(nw.eq.0) go to 58
c nix(n) odd, niy(n) even,niz(n) odd
      i1=3
   31 continue
      sigma5(ix,iy,iz,iw)=sig4_1(itt,idd,i1,sigma5)
      go to 35
   38 continue
c nix(n) = even, niy(n) odd, niz(n) odd 
      i1=4     
      go to 31
   48 continue
c nix(n) = odd, niy(n) odd, niz(n) even 
      i1=2     
      go to 31
   58 continue
c nix(n) = odd, niy(n) odd, niz(n) even 
      i1=1     
      go to 31
   37 continue
c nix(n), niy(n) even, niz(n) odd
      i1=4
      i2=3
   41 continue
      sigma5(ix,iy,iz,iw)=sig4_2(itt,idd,i1,i2,sigma5)
      go to 35
   47 continue
c niy(n), niz(n) even, nix(n) odd
      i1=3
      i2=2
      go to 41
   57 continue
c niz(n), nix(n) even, niy(n) odd
      i1=4
      i2=2
      go to 41
   67 continue
c niz(n), nix(n) even, niy(n) odd
      i1=4
      i2=1
      go to 41
   77 continue
c niz(n), nix(n) even, niy(n) odd
      i1=3
      i2=1
      go to 41
   87 continue
c niz(n), nix(n) even, niy(n) odd
      i1=2
      i2=1
      go to 41
   39 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=3
      i3=2
   51 continue
      sigma5(ix,iy,iz,iw)=sig4_3(itt,idd,i1,i2,i3,sigma5)
      go to 35
   36 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=3
      i3=1
      go to 51
   46 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=2
      i3=1
      go to 51
   56 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=3
      i2=2
      i3=1
      go to 51
   49 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=3
      i3=2
      i4=1
   61 continue
      sigma5(ix,iy,iz,iw)=sig4_4(itt,idd,i1,i2,i3,i4,sigma5)
   35 continue
   34 continue
      return
      end
c
      function sig4_1(itt,idd,i1,sigma5)
      dimension sigma5(5,5,5,5),it(4),itt(1),idd(1)
      sig4_1=1.e+10
      do 100 i=1,4
      it(i)=itt(i)
  100 continue
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(4),it(3),it(2),it(1))
      sig4_1=amin1(sig4_1,sig)
   10 continue
      sig4_1=0.5*sig4_1
      return
      end
c
      function sig4_2(itt,idd,i1,i2,sigma5)
      dimension sigma5(5,5,5,5),it(4),itt(1),idd(1)
      sig4_2=1.e+10
      do 100 i=1,4
      it(i)=itt(i)
  100 continue
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(4),it(3),it(2),it(1))
      sig4_2=amin1(sig4_2,sig)
   10 continue
   20 continue
      sig4_2=0.5*sig4_2
      return
      end
c
      function sig4_3(itt,idd,i1,i2,i3,sigma5)
      dimension sigma5(5,5,5,5),it(4),itt(1),idd(1)
      sig4_3=1.e+10
      do 100 i=1,4
      it(i)=itt(i)
  100 continue
      do 30 k=1,2
      it(i3)=itt(i3)+idd(k)
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(4),it(3),it(2),it(1))
      sig4_3=amin1(sig4_3,sig)
   10 continue
   20 continue
   30 continue
      sig4_3=0.5*sig4_3
      return
      end
c
      function sig4_4(itt,idd,i1,i2,i3,i4,sigma5)
      dimension sigma5(5,5,5,5),it(4),itt(1),idd(1)
      sig4_4=1.e+10
      do 100 i=1,4
      it(i)=itt(i)
  100 continue
      do 40 l=1,2
      it(i4)=itt(i4)+idd(l)
      do 30 k=1,2
      it(i3)=itt(i3)+idd(k)
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(4),it(3),it(2),it(1))
      sig4_4=amin1(sig4_4,sig)
   10 continue
   20 continue
   30 continue
   40 continue
      sig4_4=0.5*sig4_4
      return
      end
