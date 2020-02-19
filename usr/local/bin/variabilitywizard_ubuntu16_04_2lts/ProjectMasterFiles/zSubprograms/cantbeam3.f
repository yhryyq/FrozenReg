      function cantbeam3(xL,B,H)
      real xL,B,H
      w=1000.
      e=30.e+6
      Ei=e*B*H**3/12.
      cantbeam3=w*xL**3/(3.*Ei)
      return
      end 
