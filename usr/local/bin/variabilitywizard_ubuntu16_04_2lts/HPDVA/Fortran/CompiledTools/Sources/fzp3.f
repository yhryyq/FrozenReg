c    fzp3.f
	real function zp3()
	external zp2
	zp3 = sminx(3,zp2)
	return
	end
