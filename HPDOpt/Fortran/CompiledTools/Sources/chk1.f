      subroutine chk(neg,nix,sigma5)
      dimension nix(1),sigma5(5),idd(2),itt(1)
      data idd/1,-1/
      if(neg.eq.0) goto 34
      do 35 n=1,neg
      ix=nix(n)
      itt(1)=ix
      nx=ix-ix/2*2
c      write(6,*) ix,sigma5(ix)
      if(nx.ne.0) go to 35
c nix(n) = 2 or 4
      i1=1
      sigma5(ix)=sig1_1(itt,idd,i1,sigma5)
   35 continue
   34 continue
      return
      end
c
      function sig1_1(itt,idd,i1,sigma5)
      dimension sigma5(5),it(1),itt(1),idd(1)
      sig1_1=1.e+10
      it(1)=itt(1)
      do 10 i=1,2
      it(i1)=itt(i1)+idd(i)
      sig=sigma5(it(1))
      sig1_1=amin1(sig1_1,sig)
   10 continue
      sig1_1=0.5*sig1_1
      return
      end
