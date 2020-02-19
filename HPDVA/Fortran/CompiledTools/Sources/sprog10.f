c     subroutine for nrv = 10 variables ( sprog10.f )
	real function fdenf()
	external zp9
	fdenf = sminx(10,zp9)
	return
	end
