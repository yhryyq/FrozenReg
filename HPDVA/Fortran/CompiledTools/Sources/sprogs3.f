c     subroutine for nrv = 3 variables ( sprogs3.f )
	real function fdenf()
	external zzzp2
	fdenf = sminx(3,zzzp2)
	return
	end
c     subroutine for nrv = 3 variables 
c     calculating using the result from first 2 variables
	real function zzzp2()
	external zzzp
        zzzp2 = sminx(2,zzzp)
        return
        end
