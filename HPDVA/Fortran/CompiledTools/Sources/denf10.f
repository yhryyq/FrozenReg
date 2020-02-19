	real function zp9(zval)
	external zp8
	zp9 = sminx(9,zp8,zval)
	return
	end
c  *********
	real function zp8(zval)
	external zp7
	zp8 = sminx(8,zp7,zval)
	return
	end
c  *********
	real function zp7(zval)
	external zp6
	zp7 = sminx(7,zp6,zval)
	return
	end
c  *********
	real function zp6(zval)
	external zp5
	zp6 = sminx(6,zp5,zval)
	return
	end
c  *********
	real function zp5(zval)
	external zp4
	zp5 = sminx(5,zp4,zval)
	return
	end
c  *********
	real function zp4(zval)
	external zp3
	zp4 = sminx(4,zp3,zval)
	return
	end
c  *********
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
	external zp9
        w=v
        itt=0
	denfn = sminx(10,zp9,zval)
	return
	end
