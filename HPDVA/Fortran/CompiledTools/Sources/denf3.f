	real function zp2(zval)
       dimension zval(1)
	external zp
	    zp2 = sminx(2,zp,zval)
	return
	end
	real function denfn(v,zval)
        dimension zval(1)
        common/yarg/w,idd,itt
	external zp2
        w=v
        itt=0
	denfn = sminx(3,zp2,zval)
	return
	end
