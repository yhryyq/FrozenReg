      subroutine xlim1(z)
      common/xlimc/xmax(50),xmin(50),x(50)
      x01=x(1)
      x02=x(2)
      x03=x(3)
      x04=x(4)
      x05=x(5)
      x06=x(6)
      x07=x(7)
      x08=x(8)
      x09=x(9)
cccccc Input Fortran statements representing z ( RVs are x01 x02 x03 x04 x05 x06 x07 x08 x09 ) 
      pi=3.141593
      z=x01*(1. - exp(-2.*pi*x02*x03))*(x04*x05**3*x06*(x07-x06)/
     1   (6.*(x07-x05)*(x06-x05)**2)+(x08*x09**2*x05*x06*(x06-x05)**2
     2   /8.))
       return
       end 
