	real function sdenfn(z1,zval)
        dimension zval(1)
        common/yarg/w,idd,itt
	external zpp
        itt=0
	sdenfn = sminx(2,zpp,z1,zval)
	return
	end

