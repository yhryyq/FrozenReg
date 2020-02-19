	real function zdenfn(z1,zval)
        dimension zval(1)
        common/yarg/w,idd,itt
	external zp3
        itt=0
	zdenfn = sminx(4,zp3,z1,zval)
	return
	end
c  *********
	real function zp3(z1,zval)
        dimension zval(1)
	external zp2
	zp3 = sminx(3,zp2,z1,zval)
	return
	end
	real function zp2(z1,zval)
        dimension zval(1)
        external zp
	    zp2 = sminx(2,zp,z1,zval)
	return
	end

