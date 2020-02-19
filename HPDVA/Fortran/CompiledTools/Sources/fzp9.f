c    fzp9.f
	real function zp9()
	external zp8
	zp9 = sminx(9,zp8)
	return
	end
