c   fzp7.f
	real function zp7()
	external zp6
	zp7 = sminx(7,zp6)
	return
	end
