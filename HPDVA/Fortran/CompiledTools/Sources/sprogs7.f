c     subroutine for nrv = 7 variables ( sprogs7.f )
	real function fdenf()
	external zzzp6
	fdenf = sminx(7,zzzp6)
	return
	end
c     subroutine for nrv = 7 variables 
c     calculating using the result from first 6 variables
	real function zzzp6()
	external zzzp5
        zzzp6 = sminx(6,zzzp5)
        return
        end
c     subroutine for nrv = 7 variables 
c     calculating using the result from first 5 variables
	real function zzzp5()
	external zzzp4
        zzzp5 = sminx(5,zzzp4)
        return
        end
c     subroutine for nrv = 7 variables 
c     calculating using the result from first 4 variables
	real function zzzp4()
	external zzzp3
        zzzp4 = sminx(4,zzzp3)
        return
        end
c     subroutine for nrv = 7 variables 
c     calculating using the result from first 3 variables
	real function zzzp3()
	external zzzp2
        zzzp3 = sminx(3,zzzp2)
        return
        end
c     subroutine for nrv = 7 variables 
c     calculating using the result from first 2 variables
	real function zzzp2()
	external zzzp
        zzzp2 = sminx(2,zzzp)
        return
        end
