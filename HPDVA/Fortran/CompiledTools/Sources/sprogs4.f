c     subroutine for nrv = 4 variables ( sprogs4.f )
	real function fdenf()
	external zzzp3
	fdenf = sminx(4,zzzp3)
	return
	end
c     subroutine for nrv = 4 variables 
c     calculating using the result from first 3 variables
	real function zzzp3()
	external zzzp2
        zzzp3 = sminx(3,zzzp2)
        return
        end
c     subroutine for nrv = 4 variables 
c     calculating using the result from first 2 variables
	real function zzzp2()
	external zzzp
        zzzp2 = sminx(2,zzzp)
        return
        end
