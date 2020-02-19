c     subroutine for nrv = 7 variables ( sprog7.f )
	real function fdenf()
	external zp6
	fdenf = sminx(7,zp6)
	return
	end
