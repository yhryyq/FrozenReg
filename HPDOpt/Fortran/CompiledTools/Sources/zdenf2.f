	real function zdenfn(z1,zval)
        common/yarg/w,idd,itt
        dimension zval(1)
	external zp
        itt=0
	zdenfn = sminx(2,zp,z1,zval)
	return
	end

