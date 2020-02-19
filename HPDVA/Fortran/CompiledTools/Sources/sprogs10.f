c     subroutine for nrv = 10 variables ( sprogs10.f )
	real function fdenf()
	external zzzp9
	fdenf = sminx(10, zzzp9)
	return
	end
c     subroutine for nrv = 10 variables 
c     calculating using the result from first 8 variables
	real function zzzp9()
	external zzzp8
        zzzp9 = sminx(8, zzzp8)
        return
        end
c     subroutine for nrv = 9 variables 
c     calculating using the result from first 8 variables
	real function zzzp8()
	external zzzp7
        zzzp8 = sminx(8, zzzp7)
        return
        end
c     subroutine for nrv = 9 variables 
c     calculating using the result from first 7 variables
	real function zzzp7()
	external zzzp6
        zzzp7 = sminx(7, zzzp6)
        return
        end
c     subroutine for nrv = 9 variables 
c     calculating using the result from first 6 variables
	real function zzzp6()
	external zzzp5
        zzzp6 = sminx(6, zzzp5)
        return
        end
c     subroutine for nrv = 9 variables 
c     calculating using the result from first 5 variables
	real function zzzp5()
	external zzzp4
        zzzp5 = sminx(5, zzzp4)
        return
        end
c     subroutine for nrv = 9 variables 
c     calculating using the result from first 4 variables
	real function zzzp4()
	external zzzp3
        zzzp4 = sminx(4, zzzp3)
        return
        end
c     subroutine for nrv = 9 variables 
c     calculating using the result from first 3 variables
	real function zzzp3()
	external zzzp2
        zzzp3 = sminx(3, zzzp2)
        return
        end
c     subroutine for nrv = 9 variables 
c     calculating using the result from first 2 variables
	real function zzzp2()
	external zzzp
        zzzp2 = sminx(2, zzzp)
        return
        end
