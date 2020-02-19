c     subroutine for nrv =9 variables ( sprog9.f )
	real function fdenf()
	external zp8
	fdenf = sminx(9,zp8)
	return
	end
