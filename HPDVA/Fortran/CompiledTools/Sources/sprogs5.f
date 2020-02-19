c     subroutine for nrv = 5 variables ( sprogs5.f )
	real function fdenf()
	external zzzp4
	fdenf = sminx(5,zzzp4)
	return
	end
c     subroutine for nrv = 5 variables 
c     calculating using the result from first 4 variables
	real function zzzp4()
	external zzzp3
        zzzp4 = sminx(4,zzzp3)
        return
        end
c     subroutine for nrv = 5 variables 
c     calculating using the result from first 3 variables
	real function zzzp3()
	external zzzp2
        zzzp3 = sminx(3,zzzp2)
        return
        end
c     subroutine for nrv = 5 variables 
c     calculating using the result from first 2 variables
	real function zzzp2()
	external zzzp
        zzzp2 = sminx(2,zzzp)
        return
        end
