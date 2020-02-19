c     subroutine for nrv = 2 variables ( sprog2.f)
	real function fdenf()
	external zp
	fdenf = sminx(2,zp)
	return
	end
