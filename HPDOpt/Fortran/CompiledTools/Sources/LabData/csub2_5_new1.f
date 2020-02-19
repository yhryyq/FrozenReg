c23456789012345678902234567890323456789042345678905234567890623456789072
c  ifort csub2_5_new1.f zfnc5.o csub2_s1.o -o csub2_5.exe
c For 5 RV, compute 3 level solutions and then 5 level solution & 
c range of mean, and locate min. of sigma & max. of |mean|/sigma
      dimension xyz(5,8)
     1,value(243),dx(5),mean(243),sigma(243)
     2,zab(5),zbc(5),zca(5),zlow(5),zmid(5),zhigh(5)
     3,xsigma(243),vsigma(243),spread(243),value2(243)
     5,zmin(243),zmax(243)
      real mean
      open(unit=2,file='xlv3.dat',status='old')
      open(unit=3,file='dopt.ans',status='old')
      open(unit=7,file='option_l.dat',status='old')
      open(unit=9,file='zrange.ans')
      rewind(2)
      rewind(3)
      rewind(7)
      rewind(9)
      read(7,*) n1,n2,n3,isigv,n5,iptmm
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
      call sub1_1(isigv,nv,mean,sigma,zmin,zmax,spread,value,value2,
     1            xsigma,vsigma)
      else
      write(6,*) '    mean      xsigz       ysigz       sigmaz   |mean|/
     1sigmaz'
      call sub1_2(isigv,nv,mean,sigma,value,xsigma,vsigma)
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
      subroutine chk(neg,nix,niy,niz,niw,niu,sigma5)
      dimension nix(1),niy(1),niz(1),niw(1),niu(1),sigma5(5,5,5,5,5)
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      iy=niy(n)
      iz=niz(n)
      iw=niw(n)
      iu=niu(n)
c      write(6,*) ix,iy,iz,iw,sigma5(ix,iy,iz,iw,iu)
      nx=ix-ix/2*2
      ny=iy-iy/2*2
      nz=iz-iz/2*2
      nw=iw-iw/2*2
      nu=iu-iu/2*2
      ixp=ix+1
      ixm=ix-1
      iyp=iy+1
      iym=iy-1
      izp=iz+1
      izm=iz-1
      iwp=iw+1
      iwm=iw-1
      iup=iu+1
      ium=iu-1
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
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iym,iz,iw,iu)
     1                         ,sigma5(ix,iyp,iz,iw,iu))
      go to 35
   38 continue
c nix(n) = even, niy(n) odd, niz(n) odd      
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iy,iz,iw,iu)
     1                         ,sigma5(ixp,iy,iz,iw,iu))
      go to 35
   48 continue
c nix(n) = odd, niy(n) odd, niz(n) even      
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iy,izm,iw,iu)
     1                         ,sigma5(ix,iy,izp,iw,iu))
      go to 35
   58 continue
c nix(n) = odd, niy(n) odd, niz(n) even      
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iy,iz,iwm,iu)
     1                         ,sigma5(ix,iy,iz,iwp,iu))
      go to 35
   81 continue
c nix(n) = odd, niy(n) odd, niz(n) even      
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iy,iz,iw,ium)
     1                         ,sigma5(ix,iy,iz,iw,iup))
      go to 35
   37 continue
c nix(n), niy(n) even, niz(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iym,iz,iw,iu)
     1                   ,sigma5(ixp,iyp,iz,iw,iu)
     2    ,sigma5(ixm,iyp,iz,iw,iu),sigma5(ixp,iym,iz,iw,iu))
      go to 35
   47 continue
c niy(n), niz(n) even, nix(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iym,izm,iw,iu)
     1                   ,sigma5(ix,iyp,izp,iw,iu)
     2    ,sigma5(ix,iym,izp,iw,iu),sigma5(ix,iyp,izm,iw,iu))
      go to 35
   57 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iy,izm,iw,iu)
     1                   ,sigma5(ixp,iy,izp,iw,iu)
     2    ,sigma5(ixm,iy,izp,iw,iu),sigma5(ixp,iy,izm,iw,iu))
      go to 35
   67 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iy,iz,iwm,iu)
     1                   ,sigma5(ixp,iy,iz,iwp,iu)
     2    ,sigma5(ixm,iy,iz,iwp,iu),sigma5(ixp,iy,iz,iwm,iu))
      go to 35
   71 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iym,iz,iwm,iu)
     1                   ,sigma5(ix,iyp,iz,iwp,iu)
     2    ,sigma5(ix,iym,iz,iwp,iu),sigma5(ix,iyp,iz,iwm,iu))
      go to 35
   87 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iy,izm,iwm,iu)
     1                   ,sigma5(ix,iy,izp,iwp,iu)
     2    ,sigma5(ix,iy,izp,iwm,iu),sigma5(ix,iy,izm,iwp,iu))
      go to 35
   85 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iy,iz,iw,ium)
     1                   ,sigma5(ixp,iy,iz,iw,iup)
     2    ,sigma5(ixp,iy,iz,iw,ium),sigma5(ixm,iy,iz,iw,iup))
      go to 35
   84 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iym,iz,iw,ium)
     1                   ,sigma5(ix,iyp,iz,iw,iup)
     2    ,sigma5(ix,iyp,iz,iw,ium),sigma5(ix,iym,iz,iw,iup))
      go to 35
   83 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iy,izm,iw,ium)
     1                   ,sigma5(ix,iy,izp,iw,iup)
     2    ,sigma5(ix,iy,izp,iw,ium),sigma5(ix,iy,izm,iw,iup))
      go to 35
   82 continue
c niz(n), nix(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iy,iz,iwm,ium)
     1                   ,sigma5(ix,iy,iz,iwp,iup)
     2    ,sigma5(ix,iy,iz,iwm,iup),sigma5(ix,iy,iz,iwp,ium))
      go to 35
   39 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iym,izm,iw,iu)
     1                        ,sigma5(ixp,iyp,izm,iw,iu)
     2  ,sigma5(ixm,iyp,izm,iw,iu),sigma5(ixp,iym,izm,iw,iu)
     3  ,sigma5(ixm,iym,izp,iw,iu),sigma5(ixp,iyp,izp,iw,iu)
     4  ,sigma5(ixm,iyp,izp,iw,iu),sigma5(ixp,iym,izp,iw,iu))
      go to 35
   16 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iym,iz,iw,ium)
     1                        ,sigma5(ixp,iyp,iz,iw,ium)
     2  ,sigma5(ixm,iyp,iz,iw,ium),sigma5(ixp,iym,iz,iw,ium)
     3  ,sigma5(ixm,iym,iz,iw,iup),sigma5(ixp,iyp,iz,iw,iup)
     4  ,sigma5(ixm,iyp,iz,iw,iup),sigma5(ixp,iym,iz,iw,iup))
      go to 35
   36 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iym,iz,iwm,iu)
     1                        ,sigma5(ixp,iyp,iz,iwm,iu)
     2  ,sigma5(ixm,iyp,iz,iwm,iu),sigma5(ixp,iym,iz,iwm,iu)
     3  ,sigma5(ixm,iym,iz,iwp,iu),sigma5(ixp,iyp,iz,iwp,iu)
     4  ,sigma5(ixm,iyp,iz,iwp,iu),sigma5(ixp,iym,iz,iwp,iu))
      go to 35
   46 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iy,izm,iwm,iu)
     1                        ,sigma5(ixp,iy,izm,iwp,iu)
     2  ,sigma5(ixm,iy,izm,iwp,iu),sigma5(ixp,iy,izm,iwm,iu)
     3  ,sigma5(ixm,iy,izp,iwm,iu),sigma5(ixp,iy,izp,iwp,iu)
     4  ,sigma5(ixm,iy,izp,iwp,iu),sigma5(ixp,iy,izp,iwm,iu))
      go to 35
   15 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iy,izm,iw,ium)
     1                        ,sigma5(ixp,iy,izm,iw,iup)
     2  ,sigma5(ixm,iy,izm,iw,iup),sigma5(ixp,iy,izm,iw,ium)
     3  ,sigma5(ixm,iy,izp,iw,ium),sigma5(ixp,iy,izp,iw,iup)
     4  ,sigma5(ixm,iy,izp,iw,iup),sigma5(ixp,iy,izp,iw,ium))
      go to 35
   14 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ixm,iy,iz,iwm,ium)
     1                        ,sigma5(ixp,iy,iz,iwp,ium)
     2  ,sigma5(ixm,iy,iz,iwp,ium),sigma5(ixp,iy,iz,iwm,ium)
     3  ,sigma5(ixm,iy,iz,iwm,iup),sigma5(ixp,iy,iz,iwp,iup)
     4  ,sigma5(ixm,iy,iz,iwp,iup),sigma5(ixp,iy,iz,iwm,iup))
      go to 35
   56 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iym,izm,iwm,iu)
     1                        ,sigma5(ix,iyp,izm,iwp,iu)
     2  ,sigma5(ix,iyp,izm,iwm,iu),sigma5(ix,iym,izm,iwp,iu)
     3  ,sigma5(ix,iym,izp,iwm,iu),sigma5(ix,iyp,izp,iwp,iu)
     4  ,sigma5(ix,iyp,izp,iwm,iu),sigma5(ix,iym,izp,iwp,iu))
      go to 35
   13 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iym,izm,iw,ium)
     1                        ,sigma5(ix,iyp,izm,iw,iup)
     2  ,sigma5(ix,iyp,izm,iw,ium),sigma5(ix,iym,izm,iw,iup)
     3  ,sigma5(ix,iym,izp,iw,ium),sigma5(ix,iyp,izp,iw,iup)
     4  ,sigma5(ix,iyp,izp,iw,ium),sigma5(ix,iym,izp,iw,iup))
      go to 35
   11 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iy,izm,iwm,ium)
     1                        ,sigma5(ix,iy,izm,iwp,iup)
     2  ,sigma5(ix,iy,izm,iwm,iup),sigma5(ix,iy,izm,iwp,ium)
     3  ,sigma5(ix,iy,izp,iwm,ium),sigma5(ix,iy,izp,iwp,iup)
     4  ,sigma5(ix,iy,izp,iwm,iup),sigma5(ix,iy,izp,iwp,ium))
      go to 35
   12 continue
c nix(n), niy(n) even, niz(n) even, niz(n) even
      sigma5(ix,iy,iz,iw,iu)=0.5*amin1(sigma5(ix,iym,iz,iwm,ium)
     1                        ,sigma5(ix,iym,iz,iwp,iup)
     2  ,sigma5(ix,iym,iz,iwm,iup),sigma5(ix,iym,iz,iwp,ium)
     3  ,sigma5(ix,iyp,iz,iwm,ium),sigma5(ix,iyp,iz,iwp,iup)
     4  ,sigma5(ix,iyp,iz,iwm,iup),sigma5(ix,iyp,iz,iwp,ium))
      go to 35
   75 continue
c nix(n), niy(n), niu(n), niw(n) even, niz(n) odd
      sigma5(ix,iy,iz,iw,iu)=.5*amin1(sigma5(ixm,iym,iz,iwm,ium)
     1                        ,sigma5(ixp,iyp,iz,iwm,ium)
     2,sigma5(ixm,iyp,iz,iwm,ium),sigma5(ixp,iym,iz,iwm,ium)
     3,sigma5(ixm,iym,iz,iwp,ium),sigma5(ixp,iyp,iz,iwp,ium)
     4,sigma5(ixm,iyp,iz,iwp,ium),sigma5(ixp,iym,iz,iwp,ium)
     1,sigma5(ixm,iym,iz,iwm,iup),sigma5(ixp,iyp,iz,iwm,iup)
     2,sigma5(ixm,iyp,iz,iwm,iup),sigma5(ixp,iym,iz,iwm,iup)
     3,sigma5(ixm,iym,iz,iwp,iup),sigma5(ixp,iyp,iz,iwp,iup)
     4,sigma5(ixm,iyp,iz,iwp,iup),sigma5(ixp,iym,iz,iwp,iup))
      go to 35
   76 continue
c nix(n), niu(n), niz(n), niw(n) even, niy(n) odd
      sigma5(ix,iy,iz,iw,iu)=.5*amin1(sigma5(ixm,iy,izm,iwm,ium)
     1                        ,sigma5(ixp,iy,izp,iwm,ium)
     2,sigma5(ixm,iy,izp,iwm,ium),sigma5(ixp,iy,izm,iwm,ium)
     3,sigma5(ixm,iy,izm,iwp,ium),sigma5(ixp,iy,izp,iwp,ium)
     4,sigma5(ixm,iy,izp,iwp,ium),sigma5(ixp,iy,izm,iwp,ium)
     1,sigma5(ixm,iy,izm,iwm,iup),sigma5(ixp,iy,izp,iwm,iup)
     2,sigma5(ixm,iy,izp,iwm,iup),sigma5(ixp,iy,izm,iwm,iup)
     3,sigma5(ixm,iy,izm,iwp,iup),sigma5(ixp,iy,izp,iwp,iup)
     4,sigma5(ixm,iy,izp,iwp,iup),sigma5(ixp,iy,izm,iwp,iup))
      go to 35
   77 continue
c niu(n), niy(n), niz(n), niw(n) even, nix(n) odd
      sigma5(ix,iy,iz,iw,iu)=.5*amin1(sigma5(ix,iym,izm,iwm,ium)
     1                        ,sigma5(ix,iyp,izp,iwm,ium)
     2,sigma5(ix,iym,izp,iwm,ium),sigma5(ix,iyp,izm,iwm,ium)
     3,sigma5(ix,iym,izm,iwp,ium),sigma5(ix,iyp,izp,iwp,ium)
     4,sigma5(ix,iym,izp,iwp,ium),sigma5(ix,iyp,izm,iwp,ium)
     1,sigma5(ix,iym,izm,iwm,iup),sigma5(ix,iyp,izp,iwm,iup)
     2,sigma5(ix,iym,izp,iwm,iup),sigma5(ix,iyp,izm,iwm,iup)
     3,sigma5(ix,iym,izm,iwp,iup),sigma5(ix,iyp,izp,iwp,iup)
     4,sigma5(ix,iym,izp,iwp,iup),sigma5(ix,iyp,izm,iwp,iup))
      go to 35
   78 continue
c nix(n), niy(n), niz(n), niu(n) even, niw(n) odd
      sigma5(ix,iy,iz,iw,iu)=.5*amin1(sigma5(ixm,iym,izm,iw,ium)
     1                        ,sigma5(ixp,iyp,izm,iw,ium)
     2,sigma5(ixm,iyp,izm,iw,ium),sigma5(ixp,iym,izm,iw,ium)
     3,sigma5(ixm,iym,izp,iw,ium),sigma5(ixp,iyp,izp,iw,ium)
     4,sigma5(ixm,iyp,izp,iw,ium),sigma5(ixp,iym,izp,iw,ium)
     1,sigma5(ixm,iym,izm,iw,iup),sigma5(ixp,iyp,izm,iw,iup)
     2,sigma5(ixm,iyp,izm,iw,iup),sigma5(ixp,iym,izm,iw,iup)
     3,sigma5(ixm,iym,izp,iw,iup),sigma5(ixp,iyp,izp,iw,iup)
     4,sigma5(ixm,iyp,izp,iw,iup),sigma5(ixp,iym,izp,iw,iup))
      go to 35
   49 continue
c nix(n), niy(n), niz(n), niw(n) even, niu(n) odd
      sigma5(ix,iy,iz,iw,iu)=.5*amin1(sigma5(ixm,iym,izm,iwm,iu)
     1                        ,sigma5(ixp,iyp,izm,iwm,iu)
     2,sigma5(ixm,iyp,izm,iwm,iu),sigma5(ixp,iym,izm,iwm,iu)
     3,sigma5(ixm,iym,izp,iwm,iu),sigma5(ixp,iyp,izp,iwm,iu)
     4,sigma5(ixm,iyp,izp,iwm,iu),sigma5(ixp,iym,izp,iwm,iu)
     1,sigma5(ixm,iym,izm,iwp,iu),sigma5(ixp,iyp,izm,iwp,iu)
     2,sigma5(ixm,iyp,izm,iwp,iu),sigma5(ixp,iym,izm,iwp,iu)
     3,sigma5(ixm,iym,izp,iwp,iu),sigma5(ixp,iyp,izp,iwp,iu)
     4,sigma5(ixm,iyp,izp,iwp,iu),sigma5(ixp,iym,izp,iwp,iu))
      go to 35
   79 continue
      sigma5(ix,iy,iz,iw,iu)=.5*amin1(sigma5(ixm,iym,izm,iwm,ium)
     1                        ,sigma5(ixp,iyp,izm,iwm,ium)
     2,sigma5(ixm,iyp,izm,iwm,ium),sigma5(ixp,iym,izm,iwm,ium)
     3,sigma5(ixm,iym,izp,iwm,ium),sigma5(ixp,iyp,izp,iwm,ium)
     4,sigma5(ixm,iyp,izp,iwm,ium),sigma5(ixp,iym,izp,iwm,ium)
     1,sigma5(ixm,iym,izm,iwp,ium),sigma5(ixp,iyp,izm,iwp,ium)
     2,sigma5(ixm,iyp,izm,iwp,ium),sigma5(ixp,iym,izm,iwp,ium)
     3,sigma5(ixm,iym,izp,iwp,ium),sigma5(ixp,iyp,izp,iwp,ium)
     4,sigma5(ixm,iyp,izp,iwp,ium),sigma5(ixp,iym,izp,iwp,ium)
     1,sigma5(ixm,iym,izm,iwm,iup),sigma5(ixp,iyp,izm,iwm,iup)
     2,sigma5(ixm,iyp,izm,iwm,iup),sigma5(ixp,iym,izm,iwm,iup)
     3,sigma5(ixm,iym,izp,iwm,iup),sigma5(ixp,iyp,izp,iwm,iup)
     4,sigma5(ixm,iyp,izp,iwm,iup),sigma5(ixp,iym,izp,iwm,iup)
     1,sigma5(ixm,iym,izm,iwp,iup),sigma5(ixp,iyp,izm,iwp,iup)
     2,sigma5(ixm,iyp,izm,iwp,iup),sigma5(ixp,iym,izm,iwp,iup)
     3,sigma5(ixm,iym,izp,iwp,iup),sigma5(ixp,iyp,izp,iwp,iup)
     4,sigma5(ixm,iyp,izp,iwp,iup),sigma5(ixp,iym,izp,iwp,iup)
     5)
   35 continue
   34 continue
      return
      end
      subroutine sub2_2(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean,
     1                  sigma,xsigma,vsigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),xsigma(1),vsigma(1)
      dimension pnt(5),xsigma5(5,5,5,5,5),nixx(1441),niyx(1441)
     1,vsigma5(5,5,5,5,5),nixv(1441),niyv(1441),nizv(1441),nizx(1441)
     2,niwv(1441),niux(1441),niuv(1441),niwx(1441)
      real mean
      zmin1=1.e+10
      zmax4=-zmin1
      negx=0
      negv=0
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
      z2=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,xsigma,pnt)
      z1=0.0
      if(isigv.eq.0) z1=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,vsigma,pnt)
      xsigma5(ix,iy,iz,iw,iu)=z2
      vsigma5(ix,iy,iz,iw,iu)=z1
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
      niux(negx)=iu
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
      if(isigv.eq.0 .and. z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      niuv(negv)=iu
      endif
c      sigma5(ix,iy,iz,iw)=z2
   33 continue
   32 continue
   93 continue
   94 continue
   95 continue
      call chk(negx,nixx,niyx,nizx,niwx,niux,xsigma5)
      if (isigv.eq.0) call chk(negv,nixv,niyv,nizv,niwv,niuv,vsigma5)
      xmin=zmin1
      xmax=-xmin
      do 99 iu=1,5
      pnt(4)=xyz(1,5)+(iu-1)*dx(5)
      do 98 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      xs=xsigma5(ix,iy,iz,iw,iu)
      vs=vsigma5(ix,iy,iz,iw,iu)
      z2=sqrt(xs**2+vs**2)                                      
c      z2=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
c      z3=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,spread,pnt)
c      call fsigma(pnt,z2)
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
c      z5=(z1/z3)**2
      write(6,1) ix,iy,iz,iw,iu,z1,xs,vs,z2,z4
    1 format(5i2,4e12.4,e13.4)
c      write(9,*) ix,z2
c      write(8,*) ix,z3
      if(zmin1.lt.z2) go to 100
      zmin1=z2
      minix1=ix
      miniy1=iy
      miniz1=iz
      miniw1=iw
      miniu1=iu
  100 continue
      if(zmax4.gt.z4) go to 53
      zmax4=z4
      maxix4=ix
      maxiy4=iy
      maxiz4=iz
      maxiw4=iw
      maxiu4=iu
   53 continue
   43 continue
c      write(9,*) iy,iz,iw
c      write(8,*) iy,iz,iw
   42 continue
   92 continue
   98 continue
   99 continue
   41 continue
   44 continue
      write(6,*) ' *** Minium sigma at ',minix1,miniy1,miniz1,miniw1
     1,miniu1,' ***'
      write(6,*) ' *** Maxium |mean|/sigma at ',maxix4,maxiy4,maxiz4,
     1maxiw4,maxiu4,' ***'
c      close(8)
      write(6,*) ' '
      write(6,*) ' *** Next, you have the option to input a zTarget rang
     1e.   ***'
c      write(6,*) '     The range of the value of z in your Design Region
c     1'
c      write(6,*) '           is between',xmin,' and ',xmax,';'
c      write(6,*) '        the zTarget range SHOULD BE INSIDE this interv
c     1al.'
      write(9,*) xmin,xmax
      close(9)
      return
      end
      subroutine sub2_1(isigv,xyz,dx,zab,zbc,zca,zhigh,zmid,zlow,mean
     1                  ,sigma,zmin,zmax,xsigma,vsigma)
      dimension xyz(5,1),dx(1),zab(1),zbc(1),zca(1),zhigh(1),zmid(1)
     1,zlow(1),sigma(1),mean(1),zmin(1),zmax(1),xsigma(1),vsigma(1)
      dimension pnt(5),nixx(272),niyx(1441),nizx(1441)
     1,nixv(1441),niyv(1441),nizv(1441),zmin5(5,5,5,5,5)
     2,vsigma5(5,5,5,5,5),niwx(1441),niwv(1441),niux(1441),niuv(1441)
     3,zmax5(5,5,5,5,5),xsigma5(5,5,5,5,5)
      real mean
      zmin1=1.e+10
      zmax6=-zmin1
      zmin3=zmin1
      zmax4=-zmin1
      negx=0
      negv=0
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
      z2=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,xsigma,pnt)
      z1=0.0
      if(isigv.eq.0) z1=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,vsigma,pnt)
      xsigma5(ix,iy,iz,iw,iu)=z2
      vsigma5(ix,iy,iz,iw,iu)=z1
      if(z2.lt.0.0) then
      negx=negx+1
      nixx(negx)=ix
      niyx(negx)=iy
      nizx(negx)=iz
      niwx(negx)=iw
      niux(negx)=iu
c      write(6,*) neg,nix(neg),niy(neg),niz(neg),niw(neg),z2
      endif
      if(isigv.eq.0 .and. z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      niuv(negv)=iu
      endif
      z1=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,zmin,pnt)
      z2=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,zmax,pnt)
      zmin5(ix,iy,iz,iw,iu)=z1
      zmax5(ix,iy,iz,iw,iu)=z2
      if(z2-z1.lt.0.0) then
      negv=negv+1
      nixv(negv)=ix
      niyv(negv)=iy
      nizv(negv)=iz
      niwv(negv)=iw
      niuv(negv)=iu
      endif
c      sigma5(ix,iy,iz,iw)=z2
   33 continue
   32 continue
   93 continue
   94 continue
   95 continue
      call chk(negx,nixx,niyx,nizx,niwx,niux,xsigma5)
      if (isigv.eq.0) call chk(negv,nixv,niyv,nizv,niwv,niuv,vsigma5)
      call chk(negv,nixv,niyv,nizv,niwv,niuv,zmin5)
      call chk(negv,nixv,niyv,nizv,niwv,niuv,zmax5)
      xmin=zmin1
      xmax=-xmin
      do 99 iu=1,5
      pnt(4)=xyz(1,5)+(iu-1)*dx(5)
      do 98 iw=1,5
      pnt(4)=xyz(1,4)+(iw-1)*dx(4)
      do 92 iz=1,5
      pnt(3)=xyz(1,3)+(iz-1)*dx(3)
      do 42 iy=1,5
      pnt(2)=xyz(1,2)+(iy-1)*dx(2)
      do 43 ix=1,5
      pnt(1)=xyz(1,1)+(ix-1)*dx(1)
      z1=zfnc5(zab,zbc,zca,zhigh,zmid,zlow,mean,pnt)
      xs=xsigma5(ix,iy,iz,iw,iu)
      vs=vsigma5(ix,iy,iz,iw,iu)
      z2=sqrt(xs**2+vs**2)                                      
c      z2=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,sigma,pnt)
c      z3=zfnc2(zab,zbc,zca,zhigh,zmid,zlow,spread,pnt)
c      call fsigma(pnt,z2)
      if(xmin.gt.z1) xmin=z1
      if(xmax.lt.z1) xmax=z1
      z4=abs(z1)/z2
c      z5=(z1/z3)**2
      z6=zmin5(ix,iy,iz,iw,iu)
      z7=zmax5(ix,iy,iz,iw,iu)
      z3=z7-z6
      z5=abs(z1)/z3
      write(6,1) ix,iy,iz,iw,iu,z1,xs,vs,z2,z6,z7,z4,z5
    1 format(5i2,6e12.4,2e13.4)
c      write(9,*) ix,z2
c      write(8,*) ix,z3
      if(zmin1.lt.z2) go to 100
      zmin1=z2
      minix1=ix
      miniy1=iy
      miniz1=iz
      miniw1=iw
      miniu1=iu
  100 continue
      if(zmax4.gt.z4) go to 53
      zmax4=z4
      maxix4=ix
      maxiy4=iy
      maxiz4=iz
      maxiw4=iw
      maxiu4=iu
   53 continue
      if(zmin3.lt.z3) go to 73
      zmin3=z3
      minix3=ix
      miniy3=iy
      miniz3=iz
      miniw3=iw
      miniu3=iu
   73 continue
      if(zmax6.gt.z5) go to 63
      zmax6=z5
      maxix5=ix
      maxiy5=iy
      maxiz5=iz
      maxiw5=iw
      maxiu5=iu
   63 continue
   43 continue
c      write(9,*) iy,iz,iw
c      write(8,*) iy,iz,iw
   42 continue
   92 continue
   98 continue
   99 continue
   41 continue
   44 continue
      write(6,*) ' *** Minimum sigma at ',minix1,miniy1,miniz1,miniw1
     1,miniu1,' ***'
      write(6,*) ' *** Minimum spread at ',minix3,miniy3,miniz3,miniw3
     1,miniu3,' ***'
      write(6,*) ' *** Maximum |mean|/sigma at ',maxix4,maxiy4,maxiz4,
     1maxiw4,maxiu4,' ***'

      write(6,*) ' *** Maximum |mean|/spread at ',maxix5,maxiy5,maxiz5,
     1maxiw5,maxiu5,' ***'
c      close(8)
      write(6,*) ' '
      write(6,*) ' *** Next, you have the option to input a zTarget rang
     1e.   ***'
      write(9,*) xmin,xmax
      close(9)
      return
      end
