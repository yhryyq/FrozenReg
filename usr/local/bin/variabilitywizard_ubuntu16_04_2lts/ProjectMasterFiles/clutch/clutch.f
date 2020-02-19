      function clutch(omeg)
      dimension omeg(1)
      b=omeg(1)
      xn=omeg(2)
      f=omeg(3)
      y=omeg(4)
      h=omeg(5)
      D=omeg(6)
      dd=omeg(7)
      rho=omeg(8)
      s=omeg(9)
      pi=3.141593
      clutch=b*(1.-exp(-2.*pi*xn*f))*(y*h**3*D*(dd-D)/
     1   (6.*(dd-h)*(D-h)**2)+(rho*s**2*h*D*(D-h)**2/8.))
       return
       end 
