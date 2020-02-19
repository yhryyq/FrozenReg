c    fzp8.f
	real function zp8()
	external zp7
	zp8 = sminx(8,zp7)
	return
	end
