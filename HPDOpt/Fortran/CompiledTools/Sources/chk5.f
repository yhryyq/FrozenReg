      subroutine chk(neg,nix,niy,niz,niw,niu,sigma5)
      dimension nix(1),niy(1),niz(1),niw(1),niu(1),sigma5(5,5,5,5,5)
     1,idd(2),itt(5)
      data idd/1,-1/
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      iy=niy(n)
      iz=niz(n)
      iw=niw(n)
      iu=niu(n)
      itt(1)=iu
      itt(2)=iw
      itt(3)=iz
      itt(4)=iy
      itt(5)=ix
c      write(6,*) ix,iy,iz,iw,sigma5(ix,iy,iz,iw,iu)
      nx=ix-ix/2*2
      ny=iy-iy/2*2
      nz=iz-iz/2*2
      nw=iw-iw/2*2
      nu=iu-iu/2*2
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0.and.nu.eq.0) 
     1 go to 79
      if(nx.eq.0.and.ny.eq.0.and.nu.eq.0.and.nw.eq.0) go to 75
      if(nx.eq.0.and.nu.eq.0.and.nz.eq.0.and.nw.eq.0) go to 76
      if(nu.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 77
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nu.eq.0) go to 78
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 49
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0) go to 39
      if(nx.eq.0.and.ny.eq.0.and.nw.eq.0) go to 36
      if(nx.eq.0.and.ny.eq.0.and.nu.eq.0) go to 16
      if(nx.eq.0.and.nz.eq.0.and.nw.eq.0) go to 46
      if(nx.eq.0.and.nz.eq.0.and.nu.eq.0) go to 15
      if(nx.eq.0.and.nw.eq.0.and.nu.eq.0) go to 14
      if(ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 56
      if(ny.eq.0.and.nz.eq.0.and.nu.eq.0) go to 13
      if(ny.eq.0.and.nw.eq.0.and.nu.eq.0) go to 12
      if(nz.eq.0.and.nw.eq.0.and.nu.eq.0) go to 11
      if(nx.eq.0.and.ny.eq.0) go to 37
      if(nx.eq.0.and.nz.eq.0) go to 57
      if(nx.eq.0.and.nw.eq.0) go to 67
      if(nx.eq.0.and.nu.eq.0) go to 85
      if(ny.eq.0.and.nz.eq.0) go to 47
      if(ny.eq.0.and.nw.eq.0) go to 71
      if(ny.eq.0.and.nu.eq.0) go to 84
      if(nz.eq.0.and.nw.eq.0) go to 87
      if(nz.eq.0.and.nu.eq.0) go to 83
      if(nw.eq.0.and.nu.eq.0) go to 82
      if(nx.eq.0) go to 38
      if(nz.eq.0) go to 48
      if(nw.eq.0) go to 58
      if(nu.eq.0) go to 81
c nix(n) odd, niy(n) even,niz(n) odd
      i1=4
   31 continue
      sigma5(ix,iy,iz,iw,iu)=sig5_1(itt,idd,i1,sigma5)
      go to 35
   38 continue
c nix(n) = even, niy(n) odd, niz(n) odd 
      i1=5     
      go to 31
   48 continue
c nix(n) = odd, niy(n) odd, niz(n) even
      i1=3      
      go to 31
   58 continue
c nix(n) = odd, niy(n) odd, niz(n) even 
      i1=2
      go to 31
   81 continue
c nix(n) = odd, niy(n) odd, niz(n) even
      i1=1      
      go to 31
   37 continue
c nix(n), niy(n) even, niz(n) odd
      i1=5
      i2=4
   41 continue
      sigma5(ix,iy,iz,iw,iu)=sig5_2(itt,idd,i1,i2,sigma5)
      go to 35
   47 continue
c niy(n), niz(n) even, nix(n) odd
      i1=4
      i2=3
      go to 41
   57 continue
c niz(n), nix(n) even, niy(n) odd
      i1=5
      i2=3
      go to 41
   67 continue
c niz(n), nix(n) even, niy(n) odd
      i1=5
      i2=2
      go to 41
   71 continue
c niz(n), nix(n) even, niy(n) odd
      i1=4
      i2=2
      go to 41
   87 continue
c niz(n), nix(n) even, niy(n) odd
      i1=3
      i2=2
      go to 41
   85 continue
c niz(n), nix(n) even, niy(n) odd
      i1=5
      i2=1
      go to 41
   84 continue
c niz(n), nix(n) even, niy(n) odd
      i1=4
      i2=1
      go to 41
   83 continue
c niz(n), nix(n) even, niy(n) odd
      i1=3
      i2=1
      go to 41
   82 continue
c niz(n), nix(n) even, niy(n) odd
      i1=2
      i2=1
      go to 41
   39 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=4
      i3=3
   51 continue
      sigma5(ix,iy,iz,iw,iu)=sig5_3(itt,idd,i1,i2,i3,sigma5)
      go to 35
   16 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=4
      i3=1
      go to 51
   36 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=4
      i3=2
      go to 51
   46 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=3
      i3=2
      go to 51
   15 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=3
      i3=1
      go to 51
   14 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=2
      i3=1
      go to 51
   56 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=3
      i3=2
      go to 51
   13 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=3
      i3=1
      go to 51
   11 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=3
      i2=2
      i3=1
      go to 51
   12 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=2
      i3=1
      go to 51
   75 continue
c nix(n), niy(n), niu(n), niw(n) even, niz(n) odd
      i1=5
      i2=4
      i3=2
      i4=1
   61 continue
      sigma5(ix,iy,iz,iw,iu)=sig5_4(itt,idd,i1,i2,i3,i4,sigma5)
      go to 35
   76 continue
c nix(n), niu(n), niz(n), niw(n) even, niy(n) odd
      i1=5
      i2=3
      i3=2
      i4=1
      go to 61
   77 continue
c niu(n), niy(n), niz(n), niw(n) even, nix(n) odd
      i1=4
      i2=3
      i3=2
      i4=1
      go to 61
   78 continue
c nix(n), niy(n), niz(n), niu(n) even, niw(n) odd
      i1=5
      i2=4
      i3=3
      i4=1
      go to 61
   49 continue
c nix(n), niy(n), niz(n), niw(n) even, niu(n) odd
      i1=5
      i2=4
      i3=3
      i4=2
      go to 61
   79 continue
      i1=5
      i2=4
      i3=3
      i4=2
      i5=1
      sigma5(ix,iy,iz,iw,iu)=sig5_5(itt,idd,i1,i2,i3,i4,i5,sigma5)
   35 continue
   34 continue
      return
      end
c
      function sig5_1(itt,idd,i1,sigma5)
      dimension sigma5(5,5,5,5,5),it(5),itt(1),idd(1)
      sig5_1=1.e+10
      do 100 i=1,5
      it(i)=itt(i)
  100 continue
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(5),it(4),it(3),it(2),it(1))
      sig5_1=amin1(sig5_1,sig)
   10 continue
      sig5_1=0.5*sig5_1
      return
      end
c
      function sig5_2(itt,idd,i1,i2,sigma5)
      dimension sigma5(5,5,5,5,5),it(5),itt(1),idd(1)
      sig5_2=1.e+10
      do 100 i=1,5
      it(i)=itt(i)
  100 continue
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(5),it(4),it(3),it(2),it(1))
      sig5_2=amin1(sig5_2,sig)
   10 continue
   20 continue
      sig5_2=0.5*sig5_2
      return
      end
c
      function sig5_3(itt,idd,i1,i2,i3,sigma5)
      dimension sigma5(5,5,5,5,5),it(5),itt(1),idd(1)
      sig5_3=1.e+10
      do 100 i=1,5
      it(i)=itt(i)
  100 continue
      do 30 k=1,2
      it(i3)=itt(i3)+idd(k)
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(5),it(4),it(3),it(2),it(1))
      sig5_3=amin1(sig5_3,sig)
   10 continue
   20 continue
   30 continue
      sig5_3=0.5*sig5_3
      return
      end
c
      function sig5_4(itt,idd,i1,i2,i3,i4,sigma5)
      dimension sigma5(5,5,5,5,5),it(5),itt(1),idd(1)
      sig5_4=1.e+10
      do 100 i=1,5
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
      sig=sigma5(it(5),it(4),it(3),it(2),it(1))
      sig5_4=amin1(sig5_4,sig)
   10 continue
   20 continue
   30 continue
   40 continue
      sig5_4=0.5*sig5_4
      return
      end
c
      function sig5_5(itt,idd,i1,i2,i3,i4,i5,sigma5)
      dimension sigma5(5,5,5,5,5),it(5),itt(1),idd(1)
      sig5_5=1.e+10
      do 100 i=1,5
      it(i)=itt(i)
  100 continue
      do 50 m=1,2
      it(i5)=itt(i5)+idd(m)
      do 40 l=1,2
      it(i4)=itt(i4)+idd(l)
      do 30 k=1,2
      it(i3)=itt(i3)+idd(k)
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(5),it(4),it(3),it(2),it(1))
      sig5_5=amin1(sig5_5,sig)
   10 continue
   20 continue
   30 continue
   40 continue
   50 continue
      sig5_5=0.5*sig5_5
      return
      end
