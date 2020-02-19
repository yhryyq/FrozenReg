	real function sdenfn(z1,zval)
        dimension zval(1)
        common/yarg/w,idd,itt
	external zpp5
        itt=0
	sdenfn = sminx(6,zpp5,z1,zval)
	return
	end
	real function zpp5(z1,zval)
        dimension zval(1)
	external zpp4
	zpp5 = sminx(5,zpp4,z1,zval)
	return
	end
	real function zpp4(z1,zval)
        dimension zval(1)
	external zpp3
	zpp4 = sminx(4,zpp3,z1,zval)
	return
	end
c  *********
	real function zpp3(z1,zval)
        dimension zval(1)
	external zpp2
	zpp3 = sminx(3,zpp2,z1,zval)
	return
	end
	real function zpp2(z1,zval)
        dimension zval(1)
        external zpp
	    zpp2 = sminx(2,zpp,z1,zval)
	return
	end

