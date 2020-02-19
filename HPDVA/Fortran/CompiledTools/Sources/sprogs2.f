c     subroutine for nrv = 2 variables (sprogs2.f)
	real function fdenf()
	external zzzp
	fdenf = sminx(2,zzzp)
	return
	end
