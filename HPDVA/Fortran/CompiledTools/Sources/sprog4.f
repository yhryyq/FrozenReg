c     subroutine for nrv = 4 variables ( sprog4.f )
	real function fdenf()
	external zp3
	fdenf = sminx(4,zp3)
	return
	end
