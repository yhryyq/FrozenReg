	real function zp3(zval)
	external zp2
	zp3 = sminx(3,zp2,zval)
	return
	end
c  *********
	real function zp2(zval)
	external zp
	    zp2 = sminx(2,zp,zval)
	return
	end
	real function denfn(v,zval)
        dimension zval(1)
        common/yarg/w,idd,itt
	external zp3
        w=v
        itt=0
	denfn = sminx(4,zp3,zval)
	return
	end
