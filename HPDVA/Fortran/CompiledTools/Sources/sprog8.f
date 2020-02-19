c     subroutine for nrv = 8 variables ( sprog8.f )
	real function fdenf()
	external zp7
	fdenf = sminx(8,zp7)
	return
	end
