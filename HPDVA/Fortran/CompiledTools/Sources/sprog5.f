c     subroutine for nrv = 5 variables ( sprog5.f )
	real function fdenf()
	external zp4
	fdenf = sminx(5,zp4)
	return
	end
