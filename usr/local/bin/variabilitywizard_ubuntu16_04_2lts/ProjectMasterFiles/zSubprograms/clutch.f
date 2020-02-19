      function clutch(b,xn,f,y,h,D,dd,rho,s)
      pi=3.141593
      clutch=b*(1.-exp(-2.*pi*xn*f))*(y*h**3*D*(dd-D)/
     1   (6.*(dd-h)*(D-h)**2)+(rho*s**2*h*D*(D-h)**2/8.))
       return
       end 
