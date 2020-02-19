      function cantbeam(omeg)
      dimension omeg(1)
      xL=omeg(1)
      B=omeg(2)
      H=omeg(3)
      w=1000.
      e=30.e+6
      Ei=e*B*H**3/12.
      cantbeam=w*xL**3/(3.*Ei)
      return
      end 
