c    fzp5.f
	real function zp5()
	external zp4
	zp5 = sminx(5,zp4)
	return
	end
