c  fzp4.f
	real function zp4()
	external zp3
	zp4 = sminx(4,zp3)
	return
	end
