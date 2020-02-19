	real function zdenfn(z1,zval)
        dimension zval(1)
        common/yarg/w,idd,itt
	external zp2
        itt=0
	zdenfn = sminx(3,zp2,z1,zval)
	return
	end
c  *********
	real function zp2(z1,zval)
        dimension zval(1)
        external zp
	    zp2 = sminx(2,zp,z1,zval)
	return
	end

