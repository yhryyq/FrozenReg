c     subroutine for nrv = 3 variables ( sprog3.f )
	real function fdenf()
	external zp2
	fdenf = sminx(3,zp2)
	return
	end
