	real function zp5(zval)
        dimension zval(1)
	external zp4
	zp5 = sminx(5,zp4,zval)
	return
	end
c  *********
	real function zp4(zval)
        dimension zval(1)
	external zp3
	zp4 = sminx(4,zp3,zval)
	return
	end
c  *********
	real function zp3(zval)
        dimension zval(1)
	external zp2
	zp3 = sminx(3,zp2,zval)
	return
	end
c  *********
	real function zp2(zval)
       dimension zval(1)
	external zp
	    zp2 = sminx(2,zp,zval)
	return
	end
	real function denfn(v,zval)
        dimension zval(1)
        common/yarg/w,idd,itt
	external zp5
        w=v
        itt=0
	denfn = sminx(6,zp5,zval)
	return
	end
