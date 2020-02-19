c   fzp6.f
	real function zp6()
	external zp5
	zp6 = sminx(6,zp5)
	return
	end
