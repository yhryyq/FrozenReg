      subroutine xlim1(z)
      common/xlimc/xmax(50),xmin(50),x(50)
      x01=x(1)
      x02=x(2)
      x03=x(3)
      x04=x(4)
      x05=x(5)
      z=(x01-1.25)**2*(x02-1.55)**2*(x03-1.75)**2*(x04-2.0)**3*x05**3
      return 
      end 
