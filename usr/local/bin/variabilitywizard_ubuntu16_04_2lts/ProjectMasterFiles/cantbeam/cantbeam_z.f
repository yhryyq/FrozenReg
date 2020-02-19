      subroutine xlim1(z)
      common/xlimc/xmax(50),xmin(50),x(50)
      x01=x(1)
      x02=x(2)
      x03=x(3)
cccccc Input Fortran statements representing z ( RVs are x01 x02 x03 ) 
       w=1000.
       e=30.e+6
       Ei=e*x02*x03**3/12.
       z=w*x01**3/(3.*Ei)
       return
       end 
