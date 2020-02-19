	real function denfn(v,zval)
        dimension zval(1)
        common/yarg/w,idd,itt
	external zp
        w=v
        itt=0
	denfn = sminx(2,zp,zval)
	return
	end
