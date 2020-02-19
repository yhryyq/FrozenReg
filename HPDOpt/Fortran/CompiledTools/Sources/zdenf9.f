	real function zdenfn(z1,zval)
        dimension zval(1)
        common/yarg/w,idd,itt
	external zp8
        itt=0
	zdenfn = sminx(9,zp8,z1,zval)
	return
	end
	real function zp8(z1,zval)
        dimension zval(1)
	external zp7
	zp8 = sminx(8,zp7,z1,zval)
	return
	end
	real function zp7(z1,zval)
        dimension zval(1)
	external zp6
	zp7 = sminx(7,zp6,z1,zval)
	return
	end
	real function zp6(z1,zval)
        dimension zval(1)
	external zp5
	zp6 = sminx(6,zp5,z1,zval)
	return
	end
	real function zp5(z1,zval)
        dimension zval(1)
	external zp4
	zp5 = sminx(5,zp4,z1,zval)
	return
	end
	real function zp4(z1,zval)
        dimension zval(1)
	external zp3
	zp4 = sminx(4,zp3,z1,zval)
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

