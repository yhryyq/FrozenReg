c23456789012345678902234567890323456789041234567895234567890623456789072
      subroutine chk(neg,nix,niy,niz,niw,niu,niv,sigma5)
      dimension nix(1),niy(1),niz(1),niw(1),sigma5(5,5,5,5,5,5)
     1,niu(1),niv(1),idd(2),itt(6)
      data idd/1,-1/
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      iy=niy(n)
      iz=niz(n)
      iw=niw(n)
      iu=niu(n)
      iv=niv(n)
      itt(1)=iv
      itt(2)=iu
      itt(3)=iw
      itt(4)=iz
      itt(5)=iy
      itt(6)=ix
c      write(6,*) ix,iy,iz,iw,sigma5(ix,iy,iz,iw,iu,iv)
      nx=ix-ix/2*2
      ny=iy-iy/2*2
      nz=iz-iz/2*2
      nw=iw-iw/2*2
      nu=iu-iu/2*2
      nv=iv-iv/2*2
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0.and.nu.eq.0.and.
     1nv.eq.0) go to 179
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0.and.nu.eq.0)
     1 go to 79
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0.and.nv.eq.0)
     1 go to 279
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nu.eq.0.and.nv.eq.0)
     1 go to 379
      if(nx.eq.0.and.ny.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.eq.0)
     1 go to 479
      if(nx.eq.0.and.nz.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.eq.0)
     1 go to 579
      if(ny.eq.0.and.nz.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.eq.0)
     1 go to 679
      if(nx.eq.0.and.ny.eq.0.and.nu.eq.0.and.nw.eq.0) go to 75
      if(nx.eq.0.and.nu.eq.0.and.nz.eq.0.and.nw.eq.0) go to 76
      if(nu.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 77
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nu.eq.0) go to 78
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 49
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nv.eq.0) go to 149
      if(nx.eq.0.and.ny.eq.0.and.nw.eq.0.and.nv.eq.0) go to 175
      if(nx.eq.0.and.ny.eq.0.and.nu.eq.0.and.nv.eq.0) go to 178
      if(nx.eq.0.and.nz.eq.0.and.nw.eq.0.and.nv.eq.0) go to 176
      if(nx.eq.0.and.nz.eq.0.and.nu.eq.0.and.nv.eq.0) go to 177
      if(nx.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.eq.0) go to 249
      if(ny.eq.0.and.nz.eq.0.and.nw.eq.0.and.nv.eq.0) go to 275
      if(ny.eq.0.and.nz.eq.0.and.nu.eq.0.and.nv.eq.0) go to 278
      if(ny.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.eq.0) go to 276
      if(nz.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.eq.0) go to 277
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
      if(nx.eq.0.and.ny.eq.0.and.nv.eq.0) go to 139
      if(nx.eq.0.and.nz.eq.0.and.nv.eq.0) go to 136
      if(nx.eq.0.and.nw.eq.0.and.nv.eq.0) go to 116
      if(nx.eq.0.and.nu.eq.0.and.nv.eq.0) go to 146
      if(ny.eq.0.and.nz.eq.0.and.nv.eq.0) go to 115
      if(ny.eq.0.and.nw.eq.0.and.nv.eq.0) go to 114
      if(ny.eq.0.and.nu.eq.0.and.nv.eq.0) go to 156
      if(nz.eq.0.and.nw.eq.0.and.nv.eq.0) go to 113
      if(nz.eq.0.and.nu.eq.0.and.nv.eq.0) go to 112
      if(nw.eq.0.and.nu.eq.0.and.nv.eq.0) go to 111
      if(nx.eq.0.and.ny.eq.0) go to 37
      if(nx.eq.0.and.nz.eq.0) go to 57
      if(nx.eq.0.and.nw.eq.0) go to 67
      if(nx.eq.0.and.nu.eq.0) go to 85
      if(nx.eq.0.and.nv.eq.0) go to 185
      if(ny.eq.0.and.nz.eq.0) go to 47
      if(ny.eq.0.and.nw.eq.0) go to 71
      if(ny.eq.0.and.nu.eq.0) go to 84
      if(ny.eq.0.and.nv.eq.0) go to 184
      if(nz.eq.0.and.nw.eq.0) go to 87
      if(nz.eq.0.and.nu.eq.0) go to 83
      if(nz.eq.0.and.nv.eq.0) go to 183
      if(nw.eq.0.and.nu.eq.0) go to 82
      if(nw.eq.0.and.nv.eq.0) go to 182
      if(nu.eq.0.and.nv.eq.0) go to 171
      if(nx.eq.0) go to 38
      if(nz.eq.0) go to 48
      if(nw.eq.0) go to 58
      if(nu.eq.0) go to 81
      if(nv.eq.0) go to 181
c nix(n) odd, niy(n) even,niz(n) odd
      i1=5
   31 continue
      sigma5(ix,iy,iz,iw,iu,iv)=sig6_1(itt,idd,i1,sigma5)
      go to 35
   38 continue
c nix(n) = even, niy(n) odd, niz(n) odd 
      i1=6     
      go to 31
   48 continue
c nix(n) = odd, niy(n) odd, niz(n) even 
      i1=4     
      go to 31
   58 continue
c nix(n) = odd, niy(n) odd, niz(n) even
      i1=3      
      go to 31
   81 continue
c nix(n) = odd, niy(n) odd, niz(n) even
      i1=2      
      go to 31
  181 continue
c nix(n) = odd, niy(n) odd, niz(n) even 
      i1=1     
      go to 31
   37 continue
c nix(n), niy(n) even, niz(n) odd
      i1=6
      i2=5
   41 continue
      sigma5(ix,iy,iz,iw,iu,iv)=sig6_2(itt,idd,i1,i2,sigma5)
      go to 35
   47 continue
c niy(n), niz(n) even, nix(n) odd
      i1=5
      i2=4
      go to 41
   57 continue
c niz(n), nix(n) even, niy(n) odd
      i1=6
      i2=4
      go to 41
   67 continue
c niz(n), nix(n) even, niy(n) odd
      i1=6
      i2=3
      go to 41
   71 continue
c niz(n), nix(n) even, niy(n) odd
      i1=5
      i2=3
      go to 41
   87 continue
c niz(n), nix(n) even, niy(n) odd
      i1=4
      i2=3
      go to 41
   85 continue
c niz(n), nix(n) even, niy(n) odd
      i1=6
      i2=2
      go to 41
  185 continue
c niz(n), nix(n) even, niy(n) odd
      i1=6
      i2=1
      go to 41
   84 continue
c niz(n), nix(n) even, niy(n) odd
      i1=5
      i2=2
      go to 41
  184 continue
c niz(n), nix(n) even, niy(n) odd
      i1=5
      i2=1
      go to 41
   83 continue
c niz(n), nix(n) even, niy(n) odd
      i1=4
      i2=2
      go to 41
  183 continue
c niz(n), nix(n) even, niy(n) odd
      i1=4
      i2=1
      go to 41
   82 continue
c niz(n), nix(n) even, niy(n) odd
      i1=3
      i2=2
      go to 41
  182 continue
c niz(n), nix(n) even, niy(n) odd
      i1=3
      i2=1
      go to 41
  171 continue
c niz(n), nix(n) even, niy(n) odd
      i1=2
      i2=1
      go to 41
   39 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=5
      i3=4
   51 continue
      sigma5(ix,iy,iz,iw,iu,iv)=sig6_3(itt,idd,i1,i2,i3,sigma5)
      go to 35
   16 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=5
      i3=2
      go to 51
  139 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=5
      i3=1
      go to 51
   36 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=5
      i3=3
      go to 51
   46 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=4
      i3=3
      go to 51
  136 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=4
      i3=1
      go to 51
   15 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=4
      i3=2
      go to 51
  146 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=2
      i3=1
      go to 51
   14 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=3
      i3=2
      go to 51      
  116 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=6
      i2=3
      i3=1
      go to 51
   56 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=4
      i3=3
      go to 51
   13 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=4
      i3=2
      go to 51
  156 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=2
      i3=1
      go to 51
  115 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=4
      i3=1
      go to 51
   11 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=3
      i3=2
      go to 51
  113 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=3
      i3=1
      go to 51
  112 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=4
      i2=2
      i3=1
      go to 51
  111 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=3
      i2=2
      i3=1
      go to 51
   12 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=3
      i3=2
      go to 51
  114 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      i1=5
      i2=3
      i3=1
      go to 51
   75 continue
c nix(n), niy(n), niu(n), niw(n) even, niz(n) odd
      i1=6
      i2=5
      i3=3
      i4=2
   61 continue
      sigma5(ix,iy,iz,iw,iu,iv)=sig6_4(itt,idd,i1,i2,i3,i4,sigma5)
      go to 35
  175 continue
c nix(n), niy(n), niu(n), niw(n) even, niz(n) odd
      i1=6
      i2=5
      i3=3
      i4=1
      go to 61
  178 continue
c nix(n), niy(n), niu(n), niw(n) even, niz(n) odd
      i1=6
      i2=5
      i3=2
      i4=1
      go to 61
   76 continue
c nix(n), niu(n), niz(n), niw(n) even, niy(n) odd
      i1=6
      i2=4
      i3=3
      i4=2
      go to 61
  176 continue
c nix(n), niu(n), niz(n), niw(n) even, niy(n) odd
      i1=6
      i2=4
      i3=3
      i4=1
      go to 61
  177 continue
c nix(n), niu(n), niz(n), niw(n) even, niy(n) odd
      i1=6
      i2=4
      i3=2
      i4=1
      go to 61
  249 continue
c nix(n), niu(n), niz(n), niw(n) even, niy(n) odd
      i1=6
      i2=3
      i3=2
      i4=1
      go to 61
   77 continue
c niu(n), niy(n), niz(n), niw(n) even, nix(n) odd
      i1=5
      i2=4
      i3=3
      i4=2
      go to 61
  275 continue
c niu(n), niy(n), niz(n), niw(n) even, nix(n) odd
      i1=5
      i2=4
      i3=3
      i4=1
      go to 61
  278 continue
c niu(n), niy(n), niz(n), niw(n) even, nix(n) odd
      i1=5
      i2=4
      i3=2
      i4=1
      go to 61
  276 continue
c niu(n), niy(n), niz(n), niw(n) even, nix(n) odd
      i1=5
      i2=3
      i3=2
      i4=1
      go to 61
  277 continue
c niu(n), niy(n), niz(n), niw(n) even, nix(n) odd
      i1=4
      i2=3
      i3=2
      i4=1
      go to 61
   78 continue
c nix(n), niy(n), niz(n), niu(n) even, niw(n) odd
      i1=6
      i2=5
      i3=4
      i4=2
      go to 61
   49 continue
c nix(n), niy(n), niz(n), niw(n) even, niu(n) odd
      i1=6
      i2=5
      i3=4
      i4=3
      go to 61
  149 continue
c nix(n), niy(n), niz(n), niw(n) even, niu(n) odd
      i1=6
      i2=5
      i3=4
      i4=1
      go to 61
   79 continue
      i1=6
      i2=5
      i3=4
      i4=3
      i5=2
   21 continue
      sigma5(ix,iy,iz,iw,iu,iv)=sig6_5(itt,idd,i1,i2,i3,i4,i5,sigma5)
      go to 35
  279 continue
      i1=6
      i2=5
      i3=4
      i4=3
      i5=1
      go to 21
  379 continue
      i1=6
      i2=5
      i3=4
      i4=2
      i5=1
      go to 21
  479 continue
      i1=6
      i2=5
      i3=3
      i4=2
      i5=1
      go to 21
  579 continue
      i1=6
      i2=4
      i3=3
      i4=2
      i5=1
      go to 21
  679 continue
      i1=5
      i2=4
      i3=3
      i4=2
      i5=1
      go to 21
  179 continue
      i1=6
      i2=5
      i3=4
      i4=3
      i5=2
      i6=1
      sigma5(ix,iy,iz,iw,iu,iv)=sig6_6(itt,idd,i1,i2,i3,i4,i5,i6,sigma5)
   35 continue
   34 continue
      return
      end
c
      function sig6_1(itt,idd,i1,sigma5)
      dimension sigma5(5,5,5,5,5,5),it(6),itt(1),idd(1)
      sig6_1=1.e+10
      do 100 i=1,6
      it(i)=itt(i)
  100 continue
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(6),it(5),it(4),it(3),it(2),it(1))
      sig6_1=amin1(sig6_1,sig)
   10 continue
      sig6_1=0.5*sig6_1
      return
      end
c
      function sig6_2(itt,idd,i1,i2,sigma5)
      dimension sigma5(5,5,5,5,5,5),it(6),itt(1),idd(1)
      sig6_2=1.e+10
      do 100 i=1,6
      it(i)=itt(i)
  100 continue
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(6),it(5),it(4),it(3),it(2),it(1))
      sig6_2=amin1(sig6_2,sig)
   10 continue
   20 continue
      sig6_2=0.5*sig6_2
      return
      end
c
      function sig6_3(itt,idd,i1,i2,i3,sigma5)
      dimension sigma5(5,5,5,5,5,5),it(6),itt(1),idd(1)
      sig6_3=1.e+10
      do 100 i=1,6
      it(i)=itt(i)
  100 continue
      do 30 k=1,2
      it(i3)=itt(i3)+idd(k)
      do 20 j=1,2
      it(i2)=itt(i2)+idd(j)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(6),it(5),it(4),it(3),it(2),it(1))
      sig6_3=amin1(sig6_3,sig)
   10 continue
   20 continue
   30 continue
      sig6_3=0.5*sig6_3
      return
      end
c
      function sig6_4(itt,idd,i1,i2,i3,i4,sigma5)
      dimension sigma5(5,5,5,5,5,5),it(6),itt(1),idd(1)
      sig6_4=1.e+10
      do 100 i=1,6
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
      sig=sigma5(it(6),it(5),it(4),it(3),it(2),it(1))
      sig6_4=amin1(sig6_4,sig)
   10 continue
   20 continue
   30 continue
   40 continue
      sig6_4=0.5*sig6_4
      return
      end
c
      function sig6_5(itt,idd,i1,i2,i3,i4,i5,sigma5)
      dimension sigma5(5,5,5,5,5,5),it(6),itt(1),idd(1)
      sig6_5=1.e+10
      do 100 i=1,6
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
      sig=sigma5(it(6),it(5),it(4),it(3),it(2),it(1))
      sig6_5=amin1(sig6_5,sig)
   10 continue
   20 continue
   30 continue
   40 continue
   50 continue
      sig6_5=0.5*sig6_5
      return
      end
c
      function sig6_6(itt,idd,i1,i2,i3,i4,i5,i6,sigma5)
      dimension sigma5(5,5,5,5,5,5),it(6),itt(1),idd(1)
      sig6_6=1.e+10
      do 100 i=1,6
      it(i)=itt(i)
  100 continue
      do 60 n=1,2
      it(i6)=itt(i6)+idd(n)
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
      sig=sigma5(it(6),it(5),it(4),it(3),it(2),it(1))
      sig6_6=amin1(sig6_6,sig)
   10 continue
   20 continue
   30 continue
   40 continue
   50 continue
   60 continue
      sig6_6=0.5*sig6_6
      return
      end
