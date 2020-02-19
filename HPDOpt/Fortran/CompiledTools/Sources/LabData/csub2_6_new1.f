c23456789012345678902234567890323456789042345678905234567890623456789072
c  ifort csub2_6_new1.f zfnc6.o  csub2_s1.o -o csub2_6.exe
      dimension xyz(5,8)
     1,value(243),dx(6),mean(243),sigma(243)
     2,zab(6),zbc(6),zca(6),zlow(6),zmid(6),zhigh(6)
     3,xsigma(243),vsigma(243),spread(243),value2(243)
     6,zmin(243),zmax(243)
      real mean
      open(unit=2,file='xlv3.dat',status='old')
      open(unit=3,file='dopt.ans',status='old')
      open(unit=4,file='tzsigma.dat',status='old')
      open(unit=7,file='option_l.dat',status='old')
      open(unit=9,file='zrange.ans')
      rewind(2)
      rewind(3)
      rewind(7)
      rewind(9)
      read(7,*) n1,n2,n3,isigv,n4,iptmm
      close(7)
      if(isigv.eq.0) then
      open(unit=4,file='tzsigma.dat',status='old')
      rewind(4)
      endif
      nv=1
    6 continue
      read(2,*,end=5) xyz(1,nv),dummy,xyz(2,nv)
      nv=nv+1
      go to 6
    5 continue
      close(2)
      nv=nv-1
c      write(6,*) ' nv = ',nv
      write(6,*) ' 3 levels analysis :'
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1000) '    mean      xsigz       ysigz       sigmaz      spre
     1ad    |mean|/sigmaz |mean|/spread'
1000  format(a88)
      call sub1_1(nv,mean,sigma,zmin,zmax,spread,value,value2)
      else
      write(6,*) '    mean      xsigz       ysigz       sigmaz   |mean|/
     1sigmaz'
      call sub1_2(nv,mean,sigma,value)
      endif
      if(isigv.eq.0) close(4)
      do 40 i=1,nv
      dx(i)=0.5*(xyz(2,i)-xyz(1,i))
c      write(6,*) xyz(2,i),xyz(1,i),dx(i)
	zab(i)=-dx(i)
	zbc(i)=-dx(i)
	zca(i)=2.0*dx(i)
        zlow(i)=xyz(1,i)
        zhigh(i)=xyz(2,i)
        zmid(i)=zlow(i)+dx(i)
        dx(i)=0.5*dx(i)
   40 continue
      write(6,*) ' '
      write(6,*) ' '
c      write(6,*) ' 5 levels analysis & solution :'
       write(6,*) ' 5 levels analysis & solutions -
     1 these have NOT addressed meeting Target :'
      if(isigv.ne.0 .and. iptmm.eq.1) then
      write(6,1001) '          mean      xsigz       ysigz       sigmaz    
     1  zmin        zmax      |mean|/sigmaz  |mean|/spread'
1001  format(a106)
      call sub2_1(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma
     1            ,zmin,zmax,xsigma,vsigma)
      else
      write(6,*) '              mean      xsigz       ysigz       sigmaz
     1   |mean|/sigmaz'
      call sub2_2(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,sigma,
     1            xsigma,vsigma)
      endif
      stop
      end
      subroutine chk(neg,nix,niy,niz,niw,niu,niv,sigma5)
      dimension nix(1),niy(1),niz(1),niw(1),niu(1),sigma5(5,5,5,5,5,5)
     1,niv(1)
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      iy=niy(n)
      iz=niz(n)
      iw=niw(n)
      iu=niu(n)
      iv=niv(n)
c      write(6,*) ix,iy,iz,iw,sigma5(ix,iy,iz,iw,iu)
      nx=ix-ix/2*2
      ny=iy-iy/2*2
      nz=iz-iz/2*2
      nw=iw-iw/2*2
      nu=iu-iu/2*2
      nv=iv-iv/2*2
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.
     1eq.0) go to 179
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nw.eq.0.and.nv.eq.0) 
     1 go to 110
      if(nx.eq.0.and.ny.eq.0.and.nz.eq.0.and.nu.eq.0.and.nv.eq.0) 
     1 go to 120
      if(ny.eq.0.and.nz.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.eq.0) 
     1 go to 130
      if(nx.eq.0.and.nz.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.eq.0) 
     1 go to 140
      if(nx.eq.0.and.ny.eq.0.and.nw.eq.0.and.nu.eq.0.and.nv.eq.0) 
     1 go to 150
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
      if(nx.eq.0.and.ny.eq.0.and.nv.eq.0) go to 112
      if(nx.eq.0.and.nz.eq.0.and.nw.eq.0) go to 46
      if(nx.eq.0.and.nz.eq.0.and.nu.eq.0) go to 15
      if(nx.eq.0.and.nz.eq.0.and.nv.eq.0) go to 122
      if(nx.eq.0.and.nw.eq.0.and.nu.eq.0) go to 14
      if(nx.eq.0.and.nw.eq.0.and.nv.eq.0) go to 132
      if(ny.eq.0.and.nz.eq.0.and.nw.eq.0) go to 56
      if(ny.eq.0.and.nz.eq.0.and.nu.eq.0) go to 13
      if(ny.eq.0.and.nz.eq.0.and.nv.eq.0) go to 142
      if(ny.eq.0.and.nw.eq.0.and.nu.eq.0) go to 12
      if(ny.eq.0.and.nw.eq.0.and.nv.eq.0) go to 152
      if(nz.eq.0.and.nw.eq.0.and.nu.eq.0) go to 11
      if(nz.eq.0.and.nw.eq.0.and.nv.eq.0) go to 162
      if(nw.eq.0.and.nu.eq.0.and.nv.eq.0) go to 172
      if(nx.eq.0.and.ny.eq.0) go to 37
      if(nx.eq.0.and.nz.eq.0) go to 57
      if(nx.eq.0.and.nw.eq.0) go to 67
      if(nx.eq.0.and.nu.eq.0) go to 85
      if(nx.eq.0.and.nv.eq.0) go to 114
      if(ny.eq.0.and.nz.eq.0) go to 47
      if(ny.eq.0.and.nw.eq.0) go to 71
      if(ny.eq.0.and.nu.eq.0) go to 84
      if(ny.eq.0.and.nv.eq.0) go to 124
      if(nz.eq.0.and.nw.eq.0) go to 87
      if(nz.eq.0.and.nu.eq.0) go to 83
      if(nz.eq.0.and.nv.eq.0) go to 134
      if(nw.eq.0.and.nu.eq.0) go to 82
      if(nw.eq.0.and.nv.eq.0) go to 144
      if(nu.eq.0.and.nv.eq.0) go to 154
      if(nx.eq.0) go to 38
      if(nz.eq.0) go to 48
      if(nw.eq.0) go to 58
      if(nu.eq.0) go to 81
      if(nv.eq.0) go to 116
c nix(n) odd, niy(n) even,niz(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy-1,iz,iw,iu,iv)
     1                         ,sigma5(ix,iy+1,iz,iw,iu,iv))
      go to 35
   38 continue
c nix(n) = even, niy(n) odd, niz(n) odd      
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix-1,iy,iz,iw,iu,iv)
     1                         ,sigma5(ix+1,iy,iz,iw,iu,iv))
      go to 35
   48 continue
c nix(n) = odd, niy(n) odd, niz(n) even      
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz-1,iw,iu,iv)
     1                         ,sigma5(ix,iy,iz+1,iw,iu,iv))
      go to 35
   58 continue
c nix(n) = odd, niy(n) odd, niz(n) even      
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz,iw-1,iu,iv)
     1                         ,sigma5(ix,iy,iz,iw+1,iu,iv))
      go to 35
   81 continue
c nix(n) = odd, niy(n) odd, niz(n) even      
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz,iw,iu-1,iv)
     1                         ,sigma5(ix,iy,iz,iw,iu+1,iv))
      go to 35
  116 continue
c nix(n) = odd, niy(n) odd, niz(n) even      
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz,iw,iu,iv-1)
     1                         ,sigma5(ix,iy,iz,iw,iu,iv+1))
      go to 35
   37 continue
c nix(n), niy(n) even, niz(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix-1,iy-1,iz,iw,iu,iv)
     1                   ,sigma5(ix+1,iy+1,iz,iw,iu,iv)
     2    ,sigma5(ix-1,iy+1,iz,iw,iu,iv),sigma5(ix+1,iy-1,iz,iw,iu,iv))
      go to 35
   47 continue
c niy(n), niz(n) even, nix(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy-1,iz-1,iw,iu,iv)
     1                   ,sigma5(ix,iy+1,iz+1,iw,iu,iv)
     2    ,sigma5(ix,iy-1,iz+1,iw,iu,iv),sigma5(ix,iy+1,iz-1,iw,iu,iv))
      go to 35
   57 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix-1,iy,iz-1,iw,iu,iv)
     1                   ,sigma5(ix+1,iy,iz+1,iw,iu,iv)
     2    ,sigma5(ix-1,iy,iz+1,iw,iu,iv),sigma5(ix+1,iy,iz-1,iw,iu,iv))
      go to 35
   67 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix-1,iy,iz,iw-1,iu,iv)
     1                   ,sigma5(ix+1,iy,iz,iw+1,iu,iv)
     2    ,sigma5(ix-1,iy,iz,iw+1,iu,iv),sigma5(ix+1,iy,iz,iw-1,iu,iv))
      go to 35
   71 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy-1,iz,iw-1,iu,iv)
     1                   ,sigma5(ix,iy+1,iz,iw+1,iu,iv)
     2    ,sigma5(ix,iy-1,iz,iw+1,iu,iv),sigma5(ix,iy+1,iz,iw-1,iu,iv))
      go to 35
   87 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz-1,iw-1,iu,iv)
     1                   ,sigma5(ix,iy,iz+1,iw+1,iu,iv)
     2    ,sigma5(ix,iy,iz+1,iw-1,iu,iv),sigma5(ix,iy,iz-1,iw+1,iu,iv))
      go to 35
   85 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix-1,iy,iz,iw,iu-1,iv)
     1                   ,sigma5(ix+1,iy,iz,iw,iu+1,iv)
     2    ,sigma5(ix+1,iy,iz,iw,iu-1,iv),sigma5(ix-1,iy,iz,iw,iu+1,iv))
      go to 35
  114 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix-1,iy,iz,iw,iu,iv-1)
     1                   ,sigma5(ix+1,iy,iz,iw,iu,iv+1)
     2    ,sigma5(ix+1,iy,iz,iw,iu,iv-1),sigma5(ix-1,iy,iz,iw,iu,i+1))
      go to 35
   84 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy-1,iz,iw,iu-1,iv)
     1                   ,sigma5(ix,iy+1,iz,iw,iu+1,iv)
     2    ,sigma5(ix,iy+1,iz,iw,iu-1,iv),sigma5(ix,iy-1,iz,iw,iu+1,iv))
      go to 35
  124 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy-1,iz,iw,iu,iv-1)
     1                   ,sigma5(ix,iy+1,iz,iw,iu,iv+1)
     2    ,sigma5(ix,iy+1,iz,iw,iu,iv-1),sigma5(ix,iy-1,iz,iw,iu,iv+1))
      go to 35
   83 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz-1,iw,iu-1,iv)
     1                   ,sigma5(ix,iy,iz+1,iw,iu+1,iv)
     2    ,sigma5(ix,iy,iz+1,iw,iu-1,iv),sigma5(ix,iy,iz-1,iw,iu+1,iv))
      go to 35
  134 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz-1,iw,iu,iv-1)
     1                   ,sigma5(ix,iy,iz+1,iw,iu,iv+1)
     2    ,sigma5(ix,iy,iz+1,iw,iu,iv-1),sigma5(ix,iy,iz-1,iw,iu,iv+1))
      go to 35
   82 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz,iw-1,iu-1,iv)
     1                   ,sigma5(ix,iy,iz,iw+1,iu+1,iv)
     2    ,sigma5(ix,iy,iz,iw-1,iu+1,iv),sigma5(ix,iy,iz,iw+1,iu-1,iv))
      go to 35
  144 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz,iw-1,iu,iv-1)
     1                   ,sigma5(ix,iy,iz,iw+1,iu,iv+1)
     2    ,sigma5(ix,iy,iz,iw-1,iu,iv+1),sigma5(ix,iy,iz,iw+1,iu,iv-1))
      go to 35
  154 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sigma5(ix,iy,iz,iw,iu-1,iv-1)
     1                   ,sigma5(ix,iy,iz,iw,iu+1,iv+1)
     2    ,sigma5(ix,iy,iz,iw,iu-1,iv+1),sigma5(ix,iy,iz,iw,iu+1,iv-1))
      go to 35
   39 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(
     1 sigma5(ix-1,iy-1,iz-1,iw,iu,iv),sigma5(ix+1,iy+1,iz-1,iw,iu,iv)
     2,sigma5(ix-1,iy+1,iz-1,iw,iu,iv),sigma5(ix+1,iy-1,iz-1,iw,iu,iv)
     3,sigma5(ix-1,iy-1,iz+1,iw,iu,iv),sigma5(ix+1,iy+1,iz+1,iw,iu,iv)
     4,sigma5(ix-1,iy+1,iz+1,iw,iu,iv),sigma5(ix+1,iy-1,iz+1,iw,iu,iv))
      go to 35
   16 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(
     1 sigma5(ix-1,iy-1,iz,iw-1,iu,iv),sigma5(ix+1,iy+1,iz,iw-1,iu,iv)
     2,sigma5(ix-1,iy+1,iz,iw-1,iu,iv),sigma5(ix+1,iy-1,iz,iw-1,iu,iv)
     3,sigma5(ix-1,iy-1,iz,iw+1,iu,iv),sigma5(ix+1,iy+1,iz,iw+1,iu,iv)
     4,sigma5(ix-1,iy+1,iz,iw+1,iu,iv),sigma5(ix+1,iy-1,iz,iw+1,iu,iv))
      go to 35
  112 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(
     1 sigma5(ix-1,iy-1,iz,iw-1,iu,iv),sigma5(ix+1,iy+1,iz,iw-1,iu,iv)
     2,sigma5(ix-1,iy+1,iz,iw-1,iu,iv),sigma5(ix+1,iy-1,iz,iw-1,iu,iv)
     3,sigma5(ix-1,iy-1,iz,iw+1,iu,iv),sigma5(ix+1,iy+1,iz,iw+1,iu,iv)
     4,sigma5(ix-1,iy+1,iz,iw+1,iu,iv),sigma5(ix+1,iy-1,iz,iw+1,iu,iv))
      go to 35
   36 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(
     1 sigma5(ix-1,iy-1,iz,iw-1,iu,iv),sigma5(ix+1,iy+1,iz,iw-1,iu,iv)
     2,sigma5(ix-1,iy+1,iz,iw-1,iu,iv),sigma5(ix+1,iy-1,iz,iw-1,iu,iv)
     3,sigma5(ix-1,iy-1,iz,iw+1,iu,iv),sigma5(ix+1,iy+1,iz,iw+1,iu,iv)
     4,sigma5(ix-1,iy+1,iz,iw+1,iu,iv),sigma5(ix+1,iy-1,iz,iw+1,iu,iv))
      go to 35
   46 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(
     1 sigma5(ix-1,iy,iz-1,iw-1,iu,iv),sigma5(ix+1,iy,iz-1,iw+1,iu,iv)
     2,sigma5(ix-1,iy,iz-1,iw+1,iu,iv),sigma5(ix+1,iy,iz-1,iw-1,iu,iv)
     3,sigma5(ix-1,iy,iz+1,iw-1,iu,iv),sigma5(ix+1,iy,iz+1,iw+1,iu,iv)
     4,sigma5(ix-1,iy,iz+1,iw+1,iu,iv),sigma5(ix+1,iy,iz+1,iw-1,iu,iv))
      go to 35
   15 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix-1,iy,iz-1,iw,iu-1,iv)
     1                        ,sigma5(ix+1,iy,iz-1,iw,iu+1,iv)
     2,sigma5(ix-1,iy,iz-1,iw,iu+1,iv),sigma5(ix+1,iy,iz-1,iw,iu-1,iv)
     3,sigma5(ix-1,iy,iz+1,iw,iu-1,iv),sigma5(ix+1,iy,iz+1,iw,iu+1,iv)
     4,sigma5(ix-1,iy,iz+1,iw,iu+1,iv),sigma5(ix+1,iy,iz+1,iw,iu-1,iv))
      go to 35
  122 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix-1,iy,iz-1,iw,iu,iv-1)
     1                        ,sigma5(ix+1,iy,iz-1,iw,iu,iv+1)
     2,sigma5(ix-1,iy,iz-1,iw,iu,iv+1),sigma5(ix+1,iy,iz-1,iw,iu,iv-1)
     3,sigma5(ix-1,iy,iz+1,iw,iu,iv-1),sigma5(ix+1,iy,iz+1,iw,iu,iv+1)
     4,sigma5(ix-1,iy,iz+1,iw,iu,iv+1),sigma5(ix+1,iy,iz+1,iw,iu,iv-1))
      go to 35
   14 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix-1,iy,iz,iw-1,iu-1,iv)
     1                        ,sigma5(ix+1,iy,iz,iw+1,iu-1,iv)
     2,sigma5(ix-1,iy,iz,iw+1,iu-1,iv),sigma5(ix+1,iy,iz,iw-1,iu-1,iv)
     3,sigma5(ix-1,iy,iz,iw-1,iu+1,iv),sigma5(ix+1,iy,iz,iw+1,iu+1,iv)
     4,sigma5(ix-1,iy,iz,iw+1,iu+1,iv),sigma5(ix+1,iy,iz,iw-1,iu+1,iv))
      go to 35
  132 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix-1,iy,iz,iw-1,iu,iv-1)
     1                        ,sigma5(ix+1,iy,iz,iw+1,iu,iv-1)
     2,sigma5(ix-1,iy,iz,iw+1,iu,iv-1),sigma5(ix+1,iy,iz,iw-1,iu,iv-1)
     3,sigma5(ix-1,iy,iz,iw-1,iu,iv+1),sigma5(ix+1,iy,iz,iw+1,iu,iv+1)
     4,sigma5(ix-1,iy,iz,iw+1,iu,iv+1),sigma5(ix+1,iy,iz,iw-1,iu,iv+1))
      go to 35
   56 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix,iy-1,iz-1,iw-1,iu,iv)
     1                        ,sigma5(ix,iy+1,iz-1,iw+1,iu,iv)
     2,sigma5(ix,iy+1,iz-1,iw-1,iu,iv),sigma5(ix,iy-1,iz-1,iw+1,iu,iv)
     3,sigma5(ix,iy-1,iz+1,iw-1,iu,iv),sigma5(ix,iy+1,iz+1,iw+1,iu,iv)
     4,sigma5(ix,iy+1,iz+1,iw-1,iu,iv),sigma5(ix,iy-1,iz+1,iw+1,iu,iv))
      go to 35
   13 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix,iy-1,iz-1,iw,iu-1,iv)
     1                        ,sigma5(ix,iy+1,iz-1,iw,iu+1,iv)
     2,sigma5(ix,iy+1,iz-1,iw,iu-1,iv),sigma5(ix,iy-1,iz-1,iw,iu+1,iv)
     3,sigma5(ix,iy-1,iz+1,iw,iu-1,iv),sigma5(ix,iy+1,iz+1,iw,iu+1,iv)
     4,sigma5(ix,iy+1,iz+1,iw,iu-1,iv),sigma5(ix,iy-1,iz+1,iw,iu+1,iv))
      go to 35
  142 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix,iy-1,iz-1,iw,iu,iv-1)
     1                        ,sigma5(ix,iy+1,iz-1,iw,iu,iv+1)
     2,sigma5(ix,iy+1,iz-1,iw,iu,iv-1),sigma5(ix,iy-1,iz-1,iw,iu,iv+1)
     3,sigma5(ix,iy-1,iz+1,iw,iu,iv-1),sigma5(ix,iy+1,iz+1,iw,iu,iv+1)
     4,sigma5(ix,iy+1,iz+1,iw,iu,iv-1),sigma5(ix,iy-1,iz+1,iw,iu,iv+1))
      go to 35
   11 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix,iy,iz-1,iw-1,iu-1,iv)
     1                        ,sigma5(ix,iy,iz-1,iw+1,iu+1,iv)
     2,sigma5(ix,iy,iz-1,iw-1,iu+1,iv),sigma5(ix,iy,iz-1,iw+1,iu-1,iv)
     3,sigma5(ix,iy,iz+1,iw-1,iu-1,iv),sigma5(ix,iy,iz+1,iw+1,iu+1,iv)
     4,sigma5(ix,iy,iz+1,iw-1,iu+1,iv),sigma5(ix,iy,iz+1,iw+1,iu-1,iv))
      go to 35
  162 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix,iy,iz-1,iw-1,iu,iv-1)
     1                        ,sigma5(ix,iy,iz-1,iw+1,iu,iv+1)
     2,sigma5(ix,iy,iz-1,iw-1,iu,iv+1),sigma5(ix,iy,iz-1,iw+1,iu,iv-1)
     3,sigma5(ix,iy,iz+1,iw-1,iu,iv-1),sigma5(ix,iy,iz+1,iw+1,iu,iv+1)
     4,sigma5(ix,iy,iz+1,iw-1,iu,iv+1),sigma5(ix,iy,iz+1,iw+1,iu,iv-1))
      go to 35
  152 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix,iy-1,iz,iw-1,iu,iv-1)
     1                        ,sigma5(ix,iy-1,iz,iw+1,iu,iv+1)
     2,sigma5(ix,iy-1,iz,iw-1,iu,iv+1),sigma5(ix,iy-1,iz,iw+1,iu,iv-1)
     3,sigma5(ix,iy+1,iz,iw-1,iu,iv-1),sigma5(ix,iy+1,iz,iw+1,iu,iv+1)
     4,sigma5(ix,iy+1,iz,iw-1,iu,iv+1),sigma5(ix,iy+1,iz,iw+1,iu,iv-1))
      go to 35
  172 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix,iy,iz,iw-1,iu-1,iv-1)
     1                        ,sigma5(ix,iy,iz,iw+1,iu-1,iv+1)
     2,sigma5(ix,iy,iz,iw-1,iu-1,iv+1),sigma5(ix,iy,iz,iw+1,iu-1,iv-1)
     3,sigma5(ix,iy,iz,iw-1,iu+1,iv-1),sigma5(ix,iy,iz,iw+1,iu+1,iv+1)
     4,sigma5(ix,iy,iz,iw-1,iu+1,iv+1),sigma5(ix,iy,iz,iw+1,iu+1,iv-1))
      go to 35
   12 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sigma5(ix,iy-1,iz,iw-1,iu-1,iv)
     1                        ,sigma5(ix,iy-1,iz,iw+1,iu+1,iv)
     2,sigma5(ix,iy-1,iz,iw-1,iu+1,iv),sigma5(ix,iy-1,iz,iw+1,iu-1,iv)
     3,sigma5(ix,iy+1,iz,iw-1,iu-1,iv),sigma5(ix,iy+1,iz,iw+1,iu+1,iv)
     4,sigma5(ix,iy+1,iz,iw-1,iu+1,iv),sigma5(ix,iy+1,iz,iw+1,iu-1,iv))
      go to 35
   75 continue
c nix(n), niy(n), niu(n), niw(n) even, niz(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=
     1.5*amin1(sigma5(ix-1,iy-1,iz,iw-1,iu-1,iv)
     1        ,sigma5(ix+1,iy+1,iz,iw-1,iu-1,iv)
     2,sigma5(ix-1,iy+1,iz,iw-1,iu-1,iv)
     1,sigma5(ix+1,iy-1,iz,iw-1,iu-1,iv)
     3,sigma5(ix-1,iy-1,iz,iw+1,iu-1,iv)
     1,sigma5(ix+1,iy+1,iz,iw+1,iu-1,iv)
     4,sigma5(ix-1,iy+1,iz,iw+1,iu-1,iv)
     1,sigma5(ix+1,iy-1,iz,iw+1,iu-1,iv)
     1,sigma5(ix-1,iy-1,iz,iw-1,iu+1,iv)
     1,sigma5(ix+1,iy+1,iz,iw-1,iu+1,iv)
     2,sigma5(ix-1,iy+1,iz,iw-1,iu+1,iv)
     1,sigma5(ix+1,iy-1,iz,iw-1,iu+1,iv)
     3,sigma5(ix-1,iy-1,iz,iw+1,iu+1,iv)
     1,sigma5(ix+1,iy+1,iz,iw+1,iu+1,iv)
     4,sigma5(ix-1,iy+1,iz,iw+1,iu+1,iv)
     1,sigma5(ix+1,iy-1,iz,iw+1,iu+1,iv))
      go to 35
   76 continue
c nix(n), niu(n), niz(n), niw(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=
     1.5*amin1(sigma5(ix-1,iy,iz-1,iw-1,iu-1,iv)
     1        ,sigma5(ix+1,iy,iz+1,iw-1,iu-1,iv)
     2,sigma5(ix-1,iy,iz+1,iw-1,iu-1,iv)
     1,sigma5(ix+1,iy,iz-1,iw-1,iu-1,iv)
     3,sigma5(ix-1,iy,iz-1,iw+1,iu-1,iv)
     1,sigma5(ix+1,iy,iz+1,iw+1,iu-1,iv)
     4,sigma5(ix-1,iy,iz+1,iw+1,iu-1,iv)
     1,sigma5(ix+1,iy,iz-1,iw+1,iu-1,iv)
     1,sigma5(ix-1,iy,iz-1,iw-1,iu+1,iv)
     1,sigma5(ix+1,iy,iz+1,iw-1,iu+1,iv)
     2,sigma5(ix-1,iy,iz+1,iw-1,iu+1,iv)
     1,sigma5(ix+1,iy,iz-1,iw-1,iu+1,iv)
     3,sigma5(ix-1,iy,iz-1,iw+1,iu+1,iv)
     1,sigma5(ix+1,iy,iz+1,iw+1,iu+1,iv)
     4,sigma5(ix-1,iy,iz+1,iw+1,iu+1,iv)
     1,sigma5(ix+1,iy,iz-1,iw+1,iu+1,iv))
      go to 35
   77 continue
c niu(n), niy(n), niz(n), niw(n) even, nix(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=
     1.5*amin1(sigma5(ix,iy-1,iz-1,iw-1,iu-1,iv)
     1        ,sigma5(ix,iy+1,iz+1,iw-1,iu-1,iv)
     2,sigma5(ix,iy-1,iz+1,iw-1,iu-1,iv)
     1,sigma5(ix,iy+1,iz-1,iw-1,iu-1,iv)
     3,sigma5(ix,iy-1,iz-1,iw+1,iu-1,iv)
     1,sigma5(ix,iy+1,iz+1,iw+1,iu-1,iv)
     4,sigma5(ix,iy-1,iz+1,iw+1,iu-1,iv)
     1,sigma5(ix,iy+1,iz-1,iw+1,iu-1,iv)
     1,sigma5(ix,iy-1,iz-1,iw-1,iu+1,iv)
     1,sigma5(ix,iy+1,iz+1,iw-1,iu+1,iv)
     2,sigma5(ix,iy-1,iz+1,iw-1,iu+1,iv)
     1,sigma5(ix,iy+1,iz-1,iw-1,iu+1,iv)
     3,sigma5(ix,iy-1,iz-1,iw+1,iu+1,iv)
     1,sigma5(ix,iy+1,iz+1,iw+1,iu+1,iv)
     4,sigma5(ix,iy-1,iz+1,iw+1,iu+1,iv)
     1,sigma5(ix,iy+1,iz-1,iw+1,iu+1,iv))
      go to 35
   78 continue
c nix(n), niy(n), niz(n), niu(n) even, niw(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=
     1.5*amin1(sigma5(ix-1,iy-1,iz-1,iw,iu-1,iv)
     1        ,sigma5(ix+1,iy+1,iz-1,iw,iu-1,iv)
     2,sigma5(ix-1,iy+1,iz-1,iw,iu-1,iv)
     2,sigma5(ix+1,iy-1,iz-1,iw,iu-1,iv)
     3,sigma5(ix-1,iy-1,iz+1,iw,iu-1,iv)
     3,sigma5(ix+1,iy+1,iz+1,iw,iu-1,iv)
     4,sigma5(ix-1,iy+1,iz+1,iw,iu-1,iv)
     4,sigma5(ix+1,iy-1,iz+1,iw,iu-1,iv)
     1,sigma5(ix-1,iy-1,iz-1,iw,iu+1,iv)
     1,sigma5(ix+1,iy+1,iz-1,iw,iu+1,iv)
     2,sigma5(ix-1,iy+1,iz-1,iw,iu+1,iv)
     2,sigma5(ix+1,iy-1,iz-1,iw,iu+1,iv)
     3,sigma5(ix-1,iy-1,iz+1,iw,iu+1,iv)
     3,sigma5(ix+1,iy+1,iz+1,iw,iu+1,iv)
     4,sigma5(ix-1,iy+1,iz+1,iw,iu+1,iv)
     4,sigma5(ix+1,iy-1,iz+1,iw,iu+1,iv))
      go to 35
   49 continue
c nix(n), niy(n), niz(n), niw(n) even, niu(n) odd
      sigma5(ix,iy,iz,iw,iu,iv)=
     1.5*amin1(sigma5(ix-1,iy-1,iz-1,iw-1,iu,iv)
     1        ,sigma5(ix+1,iy+1,iz-1,iw-1,iu,iv)
     2,sigma5(ix-1,iy+1,iz-1,iw-1,iu,iv)
     2,sigma5(ix+1,iy-1,iz-1,iw-1,iu,iv)
     3,sigma5(ix-1,iy-1,iz+1,iw-1,iu,iv)
     3,sigma5(ix+1,iy+1,iz+1,iw-1,iu,iv)
     4,sigma5(ix-1,iy+1,iz+1,iw-1,iu,iv)
     4,sigma5(ix+1,iy-1,iz+1,iw-1,iu,iv)
     1,sigma5(ix-1,iy-1,iz-1,iw+1,iu,iv)
     1,sigma5(ix+1,iy+1,iz-1,iw+1,iu,iv)
     2,sigma5(ix-1,iy+1,iz-1,iw+1,iu,iv)
     2,sigma5(ix+1,iy-1,iz-1,iw+1,iu,iv)
     3,sigma5(ix-1,iy-1,iz+1,iw+1,iu,iv)
     3,sigma5(ix+1,iy+1,iz+1,iw+1,iu,iv)
     4,sigma5(ix-1,iy+1,iz+1,iw+1,iu,iv)
     4,sigma5(ix+1,iy-1,iz+1,iw+1,iu,iv))
      go to 35
   79 continue
      sig1=amin1(sigma5(ix-1,iy-1,iz-1,iw-1,iu-1,iv)
     1        ,sigma5(ix+1,iy+1,iz-1,iw-1,iu-1,iv)
     2        ,sigma5(ix-1,iy+1,iz-1,iw-1,iu-1,iv)
     1        ,sigma5(ix+1,iy-1,iz-1,iw-1,iu-1,iv)
     3        ,sigma5(ix-1,iy-1,iz+1,iw-1,iu-1,iv)
     1        ,sigma5(ix+1,iy+1,iz+1,iw-1,iu-1,iv)
     4        ,sigma5(ix-1,iy+1,iz+1,iw-1,iu-1,iv)
     1        ,sigma5(ix+1,iy-1,iz+1,iw-1,iu-1,iv)
     1        ,sigma5(ix-1,iy-1,iz-1,iw+1,iu-1,iv)
     1        ,sigma5(ix+1,iy+1,iz-1,iw+1,iu-1,iv)
     2        ,sigma5(ix-1,iy+1,iz-1,iw+1,iu-1,iv)
     1        ,sigma5(ix+1,iy-1,iz-1,iw+1,iu-1,iv)
     3        ,sigma5(ix-1,iy-1,iz+1,iw+1,iu-1,iv)
     1        ,sigma5(ix+1,iy+1,iz+1,iw+1,iu-1,iv)
     4        ,sigma5(ix-1,iy+1,iz+1,iw+1,iu-1,iv)
     1        ,sigma5(ix+1,iy-1,iz+1,iw+1,iu-1,iv))
      sig2=amin1(sigma5(ix-1,iy-1,iz-1,iw-1,iu+1,iv)
     1        ,sigma5(ix+1,iy+1,iz-1,iw-1,iu+1,iv)
     2        ,sigma5(ix-1,iy+1,iz-1,iw-1,iu+1,iv)
     1        ,sigma5(ix+1,iy-1,iz-1,iw-1,iu+1,iv)
     3        ,sigma5(ix-1,iy-1,iz+1,iw-1,iu+1,iv)
     1        ,sigma5(ix+1,iy+1,iz+1,iw-1,iu+1,iv)
     4        ,sigma5(ix-1,iy+1,iz+1,iw-1,iu+1,iv)
     1        ,sigma5(ix+1,iy-1,iz+1,iw-1,iu+1,iv)
     1        ,sigma5(ix-1,iy-1,iz-1,iw+1,iu+1,iv)
     1        ,sigma5(ix+1,iy+1,iz-1,iw+1,iu+1,iv)
     2        ,sigma5(ix-1,iy+1,iz-1,iw+1,iu+1,iv)
     1        ,sigma5(ix+1,iy-1,iz-1,iw+1,iu+1,iv)
     3        ,sigma5(ix-1,iy-1,iz+1,iw+1,iu+1,iv)
     1        ,sigma5(ix+1,iy+1,iz+1,iw+1,iu+1,iv)
     4        ,sigma5(ix-1,iy+1,iz+1,iw+1,iu+1,iv)
     1        ,sigma5(ix+1,iy-1,iz+1,iw+1,iu+1,iv))
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sig1,sig2)
      go to 35
  110 continue

      sig1=amin1(sigma5(ix-1,iy-1,iz-1,iw-1,iu,iv-1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw-1,iu,iv-1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw-1,iu,iv-1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw-1,iu,iv-1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw-1,iu,iv-1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw-1,iu,iv-1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw-1,iu,iv-1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw-1,iu,iv-1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw+1,iu,iv-1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw+1,iu,iv-1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw+1,iu,iv-1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw+1,iu,iv-1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw+1,iu,iv-1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw+1,iu,iv-1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw+1,iu,iv-1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw+1,iu,iv-1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw-1,iu,iv+1))
      sig2=amin1(sigma5(ix+1,iy+1,iz-1,iw-1,iu,iv+1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw-1,iu,iv+1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw-1,iu,iv+1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw-1,iu,iv+1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw-1,iu,iv+1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw-1,iu,iv+1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw-1,iu,iv+1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw+1,iu,iv+1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw+1,iu,iv+1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw+1,iu,iv+1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw+1,iu,iv+1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw+1,iu,iv+1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw+1,iu,iv+1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw+1,iu,iv+1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw+1,iu,iv+1))
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sig1,sig2)
      go to 35
  120 continue
      sig1=amin1(sigma5(ix-1,iy-1,iz-1,iw,iu-1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw,iu-1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw,iu-1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw,iu-1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw,iu-1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw,iu-1,iv-1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw,iu-1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw,iu-1,iv-1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw,iu-1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw,iu-1,iv+1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw,iu-1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw,iu-1,iv+1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw,iu-1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw,iu-1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw,iu-1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw,iu-1,iv+1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw,iu+1,iv-1))
      sig2=amin1(sigma5(ix+1,iy+1,iz-1,iw,iu+1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw,iu+1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw,iu+1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw,iu+1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw,iu+1,iv-1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw,iu+1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw,iu+1,iv-1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw,iu+1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw,iu+1,iv+1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw,iu+1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw,iu+1,iv+1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw,iu+1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw,iu+1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw,iu+1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw,iu+1,iv+1))
      sigma5(ix,iy,iz,iw,iu,iv)=0.5*amin1(sig1,sig2)
      go to 35
  130 continue
      sig1=amin1(sigma5(ix,iy-1,iz-1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix,iy+1,iz-1,iw-1,iu-1,iv+1)
     2        ,sigma5(ix,iy+1,iz-1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix,iy-1,iz-1,iw-1,iu-1,iv+1)
     3        ,sigma5(ix,iy-1,iz+1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix,iy+1,iz+1,iw-1,iu-1,iv+1)
     4        ,sigma5(ix,iy+1,iz+1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix,iy-1,iz+1,iw-1,iu-1,iv+1)
     1        ,sigma5(ix,iy-1,iz-1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix,iy+1,iz-1,iw+1,iu-1,iv+1)
     2        ,sigma5(ix,iy+1,iz-1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix,iy-1,iz-1,iw+1,iu-1,iv+1)
     3        ,sigma5(ix,iy-1,iz+1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix,iy+1,iz+1,iw+1,iu-1,iv+1)
     4        ,sigma5(ix,iy+1,iz+1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix,iy-1,iz+1,iw+1,iu-1,iv+1))
      sig2=amin1(sigma5(ix,iy-1,iz-1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix,iy+1,iz-1,iw-1,iu+1,iv+1)
     2        ,sigma5(ix,iy+1,iz-1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix,iy-1,iz-1,iw-1,iu+1,iv+1)
     3        ,sigma5(ix,iy-1,iz+1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix,iy+1,iz+1,iw-1,iu+1,iv+1)
     4        ,sigma5(ix,iy+1,iz+1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix,iy-1,iz+1,iw-1,iu+1,iv+1)
     1        ,sigma5(ix,iy-1,iz-1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix,iy+1,iz-1,iw+1,iu+1,iv+1)
     2        ,sigma5(ix,iy+1,iz-1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix,iy-1,iz-1,iw+1,iu+1,iv+1)
     3        ,sigma5(ix,iy-1,iz+1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix,iy+1,iz+1,iw+1,iu+1,iv+1)
     4        ,sigma5(ix,iy+1,iz+1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix,iy-1,iz+1,iw+1,iu+1,iv+1))
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sig1,sig2)
      go to 35
  140 continue
      sig1=amin1(sigma5(ix-1,iy,iz-1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy,iz-1,iw-1,iu-1,iv+1)
     2        ,sigma5(ix-1,iy,iz-1,iw-1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy,iz-1,iw-1,iu-1,iv-1)
     3        ,sigma5(ix-1,iy,iz+1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy,iz+1,iw-1,iu-1,iv+1)
     4        ,sigma5(ix-1,iy,iz+1,iw-1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy,iz+1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix-1,iy,iz-1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy,iz-1,iw+1,iu-1,iv+1)
     2        ,sigma5(ix-1,iy,iz-1,iw+1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy,iz-1,iw+1,iu-1,iv-1)
     3        ,sigma5(ix-1,iy,iz+1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy,iz+1,iw+1,iu-1,iv+1)
     4        ,sigma5(ix-1,iy,iz+1,iw+1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy,iz+1,iw+1,iu-1,iv-1))
      sig2=amin1(sigma5(ix-1,iy,iz-1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy,iz-1,iw-1,iu+1,iv+1)
     2        ,sigma5(ix-1,iy,iz-1,iw-1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy,iz-1,iw-1,iu+1,iv-1)
     3        ,sigma5(ix-1,iy,iz+1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy,iz+1,iw-1,iu+1,iv+1)
     4        ,sigma5(ix-1,iy,iz+1,iw-1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy,iz+1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix-1,iy,iz-1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy,iz-1,iw+1,iu+1,iv+1)
     2        ,sigma5(ix-1,iy,iz-1,iw+1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy,iz-1,iw+1,iu+1,iv-1)
     3        ,sigma5(ix-1,iy,iz+1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy,iz+1,iw+1,iu+1,iv+1)
     4        ,sigma5(ix-1,iy,iz+1,iw+1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy,iz+1,iw+1,iu+1,iv-1))
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sig1,aig2)
      go to 35
  150 continue
      sig1=amin1(sigma5(ix-1,iy-1,iz,iw-1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz,iw-1,iu-1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz,iw-1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz,iw-1,iu-1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz,iw-1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz,iw-1,iu-1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz,iw-1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz,iw-1,iu-1,iv+1)
     1        ,sigma5(ix-1,iy-1,iz,iw+1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz,iw+1,iu-1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz,iw+1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz,iw+1,iu-1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz,iw+1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz,iw+1,iu-1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz,iw+1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz,iw+1,iu-1,iv+1))
      sig2=amin1(sigma5(ix-1,iy-1,iz,iw-1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz,iw-1,iu+1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz,iw-1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz,iw-1,iu+1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz,iw-1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz,iw-1,iu+1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz,iw-1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz,iw-1,iu+1,iv+1)
     1        ,sigma5(ix-1,iy-1,iz,iw+1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz,iw+1,iu+1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz,iw+1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz,iw+1,iu+1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz,iw+1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz,iw+1,iu+1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz,iw+1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz,iw+1,iu+1,iv+1))
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sig1,sig2)
      go to 35
  179 continue      
      sig1=amin1(sigma5(ix-1,iy-1,iz-1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw-1,iu-1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw-1,iu-1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw-1,iu-1,iv-1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw-1,iu-1,iv-1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw+1,iu-1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw+1,iu-1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw+1,iu-1,iv-1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw+1,iu-1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw+1,iu-1,iv-1))
      sig3=amin1(sigma5(ix-1,iy-1,iz-1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw-1,iu+1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw-1,iu+1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw-1,iu+1,iv-1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw-1,iu+1,iv-1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw+1,iu+1,iv-1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw+1,iu+1,iv-1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw+1,iu+1,iv-1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw+1,iu+1,iv-1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw+1,iu+1,iv-1))
      sig2=amin1(sigma5(ix-1,iy-1,iz-1,iw-1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw-1,iu-1,iv+1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw-1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw-1,iu-1,iv+1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw-1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw-1,iu-1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw-1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw-1,iu-1,iv+1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw+1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw+1,iu-1,iv+1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw+1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw+1,iu-1,iv+1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw+1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw+1,iu-1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw+1,iu-1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw+1,iu-1,iv+1))
      sig4=amin1(sigma5(ix-1,iy-1,iz-1,iw-1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw-1,iu+1,iv+1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw-1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw-1,iu+1,iv+1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw-1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw-1,iu+1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw-1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw-1,iu+1,iv+1)
     1        ,sigma5(ix-1,iy-1,iz-1,iw+1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz-1,iw+1,iu+1,iv+1)
     2        ,sigma5(ix-1,iy+1,iz-1,iw+1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz-1,iw+1,iu+1,iv+1)
     3        ,sigma5(ix-1,iy-1,iz+1,iw+1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy+1,iz+1,iw+1,iu+1,iv+1)
     4        ,sigma5(ix-1,iy+1,iz+1,iw+1,iu+1,iv+1)
     1        ,sigma5(ix+1,iy-1,iz+1,iw+1,iu+1,iv+1))
      sigma5(ix,iy,iz,iw,iu,iv)=.5*amin1(sig1,sig3,sig2,sig4)
   35 continue
   34 continue
      return
      end
      subroutine sub2_2(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,
     1                  sigma,xsigma,vsigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),xsigma(1),vsigma(1)
      dimension pnt(6),xsigma5(5,5,5,5,5,5),nixx(1441),niyx(1441)
     1,vsigma5(5,5,5,5,5,5),nixv(1441),niyv(1441),nizv(1441),nizx(1441)
     2,niwv(1441),niux(1441),niuv(1441),niwx(1441),nivx(1441),nivv(1441)
      real mean
      zmin1=1.e+10
      zmax4=-zmin1
      negx=0
      negv=0
      do 96 iv=1,5
      pnt(6)=xyz(1,6)+(iv-1)*dx(6)
      do 95 iu=1,5
      pnt(5)=xyz(1,5)+(iu-1)*dx(5)
      do 94 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 93 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z2=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,xsigma,pnt)
      z1=0.0
      if(isigv.eq.0) z1=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,vsigma,pnt)
      xsigma5(ix,iy,iz,iw,iu,iv)=z2
      vsigma5(ix,iy,iz,iw,iu,iv)=z1
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
      niux(negx)=iu
      nivx(negx)=iv
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
      if(isigv.eq.0 .and.z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      niuv(negv)=iu
      nivv(negv)=iv
      endif
c      sigma5(ix,iy,iz,iw)=z2
   33 continue
   32 continue
   93 continue
   94 continue
   95 continue
   96 continue
      call chk(negx,nixx,niyx,nizx,niwx,niux,nivx,xsigma5)
      if(isigv.eq.0)call chk(negv,nixv,niyv,nizv,niwv,niuv,nivv,vsigma5)
      xmin=zmin1
      xmax=-xmin
      do 110 iv=1,5
      pnt(6)=xyz(1,6)+(iv-1)*dx(6)
      do 99 iu=1,5
      pnt(5)=xyz(1,5)+(iu-1)*dx(5)
      do 98 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      xs=xsigma5(ix,iy,iz,iw,iu,iv)
      vs=vsigma5(ix,iy,iz,iw,iu,iv)
      z2=sqrt(xs**2+vs**2)                                      
c      z2=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
c      z3=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,spread,pnt)
c      call fsigma(pnt,z2)
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
c      z5=(z1/z3)**2
      write(6,1) ix,iy,iz,iw,iu,iv,z1,xs,vs,z2,z4
    1 format(6i2,4e12.4,e13.4)
c      write(9,*) ix,z2
c      write(8,*) ix,z3
      if(zmin1.lt.z2) go to 100
      zmin1=z2
      minix1=ix
      miniy1=iy
      miniz1=iz
      miniw1=iw
      miniu1=iu
      miniv1=iv
  100 continue
      if(zmax4.gt.z4) go to 53
      zmax4=z4
      maxix4=ix
      maxiy4=iy
      maxiz4=iz
      maxiw4=iw
      maxiu4=iu
      maxiv4=iv
   53 continue
   43 continue
c      write(9,*) iy,iz,iw
c      write(8,*) iy,iz,iw
   42 continue
   92 continue
   98 continue
   99 continue
  110 continue
   41 continue
   44 continue
      write(6,*) ' *** Minium sigma at ',minix1,miniy1,miniz1,miniw1
     1,miniu1,miniv1,' ***'
      write(6,*) ' *** Maxium |mean|/sigma at ',maxix4,maxiy4,maxiz4,
     1maxiw4,maxiu4,maxiv4,' ***'
      write(6,*) ' '
      write(6,*) ' *** Next, you have the option to input a zTarget rang
     1e.   ***'
      write(6,*) '     The range of the value of z in your design region
     1'
      write(6,*) '           is between',xmin,' and ',xmax
      write(6,*) '     The zTarget range SHOULD BE INSIDE the above inte
     1rval.'
      write(9,*) xmin,xmax
      close(9)
      return
      end
      subroutine sub2_1(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean
     1                  ,sigma,zmin,zmax,xsigma,vsigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),zmin(1),zmax(1),xsigma(1),vsigma(1)
      dimension pnt(6),nixx(272),niyx(1441),nizx(1441)
     1,nixv(1441),niyv(1441),nizv(1441),zmin5(5,5,5,5,5,5)
     2,vsigma5(5,5,5,5,5,5),niwx(1441),niwv(1441),niux(1441),niuv(1441)
     3,zmax5(5,5,5,5,5,5),xsigma5(5,5,5,5,5,5),nivx(1441),nivv(1441)
      real mean
      zmin1=1.e+10
      zmax6=-zmin1
      zmin3=zmin1
      zmax4=-zmin1
      negx=0
      negv=0
      do 96 iv=1,5
      pnt(6)=xyz(1,6)+(iv-1)*dx(6)
      do 95 iu=1,5
      pnt(5)=xyz(1,5)+(iu-1)*dx(5)
      do 94 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 93 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 32 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 33 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z2=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,xsigma,pnt)
      z1=0.0
      if(isigv.eq.0) z1=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,vsigma,pnt)
      xsigma5(ix,iy,iz,iw,iu,iv)=z2
      vsigma5(ix,iy,iz,iw,iu,iv)=z1
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
      niux(negx)=iu
      nivx(negx)=iv
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
      if(isigv.eq.0 .and.z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      niuv(negv)=iu
      nivv(negv)=iv
      endif
      z1=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,zmin,pnt)
      z2=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,zmax,pnt)
      zmin5(ix,iy,iz,iw,iu,iv)=z1
      zmax5(ix,iy,iz,iw,iu,iv)=z2
      if(z2-z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      niuv(negv)=iu
      nivv(negv)=iv
      endif
c      sigma5(ix,iy,iz,iw)=z2
   33 continue
   32 continue
   93 continue
   94 continue
   95 continue
   96 continue
      call chk(negx,nixx,niyx,nizx,niwx,niux,nivx,xsigma5)
      if(isigv.eq.0)call chk(negv,nixv,niyv,nizv,niwv,niuv,nivv,vsigma5)
      call chk(negv,nixv,niyv,nizv,niwv,niuv,nivv,zmin5)
      call chk(negv,nixv,niyv,nizv,niwv,niuv,nivv,zmax5)
      xmin=zmin1
      xmax=-xmin
      do 110 iv=1,5
      pnt(6)=xyz(1,6)+(iv-1)*dx(6)
      do 99 iu=1,5
      pnt(5)=xyz(1,5)+(iu-1)*dx(5)
      do 98 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc6(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      xs=xsigma5(ix,iy,iz,iw,iu,iv)
      vs=vsigma5(ix,iy,iz,iw,iu,iv)
      z2=sqrt(xs**2+vs**2)                                      
c      z2=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
c      z3=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,spread,pnt)
c      call fsigma(pnt,z2)
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
c      z5=(z1/z3)**2
      z6=zmin5(ix,iy,iz,iw,iu,iv)
      z7=zmax5(ix,iy,iz,iw,iu,iv)
      z3=z7-z6
      z5=abs(z1)/z3
      write(6,1) ix,iy,iz,iw,iu,iv,z1,xs,vs,z2,z6,z7,z4,z5
    1 format(6i2,6e12.4,2e13.4)
c      write(9,*) ix,z2
c      write(8,*) ix,z3
      if(zmin1.lt.z2) go to 100
      zmin1=z2
      minix1=ix
      miniy1=iy
      miniz1=iz
      miniw1=iw
      miniu1=iu
      miniv1=iv
  100 continue
      if(zmax4.gt.z4) go to 53
      zmax4=z4
      maxix4=ix
      maxiy4=iy
      maxiz4=iz
      maxiw4=iw
      maxiu4=iu
      maxiv4=iv
   53 continue
      if(zmin3.lt.z3) go to 73
      zmin3=z3
      minix3=ix
      miniy3=iy
      miniz3=iz
      miniw3=iw
      miniu3=iu
      miniv3=iv
   73 continue
      if(zmax6.gt.z5) go to 63
      zmax6=z5
      maxix5=ix
      maxiy5=iy
      maxiz5=iz
      maxiw5=iw
      maxiu5=iu
      maxiv5=iv
   63 continue
   43 continue
c      write(9,*) iy,iz,iw
c      write(8,*) iy,iz,iw
   42 continue
   92 continue
   98 continue
   99 continue
  110 continue
   41 continue
   44 continue
      write(6,*) ' *** Minimum sigma at ',minix1,miniy1,miniz1,miniw1
     1,miniu1,miniv1,' ***'
      write(6,*) ' *** Minimum spread at ',minix3,miniy3,miniz3,miniw3
     1,miniu3,miniv3,' ***'
      write(6,*) ' *** Maximum |mean|/sigma at ',maxix4,maxiy4,maxiz4,
     1maxiw4,maxiu4,maxiv4,' ***'

      write(6,*) ' *** Maximum |mean|/spread at ',maxix5,maxiy5,maxiz5,
     1maxiw5,maxiu5,maxiv5,' ***'
c      close(8)
      write(6,*) ' '
      write(6,*) ' *** Next, you have the option to input a zTarget rang
     1e.   ***'
      write(9,*) xmin,xmax
      close(9)
      return
      end
