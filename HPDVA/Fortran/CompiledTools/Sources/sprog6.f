c     subroutine for nrv = 6 variables ( sprog6.f )
	real function fdenf()
	external zp5
	fdenf = sminx(6,zp5)
	return
	end
