C zsimu1.f is the source fortran code to represent a simple zdata file into a
C simple functional representation as z=b0+b1*x1+b2*x1**2+b3*x2+b4*x2**2+...
c23456789012345678902234567890323456789042345678905234567890623456789072
      dimension b1(20),c1(20),xl(20),xm(20),xh(20),z(41),b(41)
C    Read in zdata info:
      open(unit=9,file='R000Zsimp.file',status='old')
      rewind(9)
      read(9,*) nrv
      do 10 i=1,nrv
      read(9,*) xl(i),xm(i),xh(i)
   10 continue
      ndata=2*nrv+1
      read(9,*) (z(i),i=1,ndata)
C calculate the coefficients:
      call bc(xl,xm,xh,z,nrv,b1,c1)
      a=aa(xm,z(1),nrv,b1,c1)
c     write(6,*) a
c     write(6,1) (b1(i),c1(i),i=1,nrv)
c   1 format(2e12.4)
      close(9)
      open(unit=7,file='Coef.file')
      rewind(7)
      write(7,*) a
      do 20 i=1,nrv
      write(7,*) b1(i),c1(i)
   20 continue
      close(7)
        open(8,file='Z000.file')
        rewind(8)
C Adjust the coefficients to write the output:
          b(1)=a
        do 30 j=1,nrv
          b(2*j)=b1(j)
          b(2*j+1)=c1(j)
  30    continue
        do 11 j=1,2*nrv+1
         if (j .le. 9) then
          write(8,1) '      b',j,'=',b(j)
         else
          write(8,2) '      b',j,'=',b(j)
         endif
 11     continue
          write(8,*) '      z=b1+(b2+b3*x01)*x01'
        if (nrv .le. 9) then
         do 14 j=2,nrv
          if (j .le. 4) then
          write(8,3) '     + +(b',2*j,'+b',2*j+1,'*x0',j,')*x0',j
          else
          write(8,4) '     + +(b',2*j,'+b',2*j+1,'*x0',j,')*x0',j
c         write(8,4) '     + +b',2*j,'*x0',j,'+b',2*j+1,'*x0',j,'**2'
          endif
 14      continue
        else
         do 15 j=2,9
          if (j .le. 4) then
c         write(8,3) '     + +b',2*j,'*x0',j,'+b',2*j+1,'*x0',j,'**2'
          write(8,3) '     + +(b',2*j,'+b',2*j+1,'*x0',j,')*x0',j
          else
          write(8,4) '     + +(b',2*j,'+b',2*j+1,'*x0',j,')*x0',j
c         write(8,4) '     + +b',2*j,'*x0',j,'+b',2*j+1,'*x0',j,'**2'
          endif
 15      continue
         do 16 j=10,nrv
          write(8,5) '     + +(b',2*j,'+b',2*j+1,'*x',j,')*x',j
c         write(8,5) '     + +b',2*j,'*x',j,'+b',2*j+1,'*x',j,'**2'
 16      continue
        endif
 1      format(a7,i1,a1,e15.8)
 2      format(a7,i2,a1,e15.8)
 3      format(a10,i1,a2,i1,a3,i1,a4,i1)
 4      format(a10,i2,a2,i2,a3,i1,a4,i1)
 5      format(a10,i2,a2,i2,a2,i2,a3,i2)
        close(8)
        end
c det3 ****************************************************************/
      function det3(xl2,xm2,xh2,xl,xm,xh)
      d1=xm-xl
      d2=xh-xl
      d3=xh-xm
      det3=xh2*d1-xm2*d2+xl2*d3
c    write(6,*) ' det (det3) ',det3
      return
      end
c cdet3 ****************************************************************/
      function cdet3(xl,xm,xh,z1,z2,z3)
      d1=xm-xl
      d2=xh-xl
      d3=xh-xm
      cdet3=z3*d1-z2*d2+z1*d3
c    write(6,*) ' det (cdet3) ',cdet3
      return
      end
c bc *** compute all b and c ***********************/
      subroutine bc(xla,xma,xha,z,nrv,bb1,cc1)
      dimension xha(1),xma(1),xla(1),z(1),bb1(1),cc1(1)
      z2=z(1)
      do 10 i=1,nrv
      i1=i+i
      xh = xha(i)
      xm = xma(i)
      xl = xla(i)
      xl2=xl*xl
      xm2=xm*xm
      xh2=xh*xh
      z1 = z(i1)
      z3 = z(i1+1)
      det = det3(xl2,xm2,xh2,xl,xm,xh)
      bb1(i) = det3(xl2,xm2,xh2,z1,z2,z3)/det
      cc1(i) = cdet3(xl,xm,xh,z1,z2,z3)/det
   10 continue
      return
      end
c aa *** compute constant a ***********************/
      function aa(xma,z,nrv,b1,c1)
c     dimension xma(1),z,b1(1),c1(1)
      dimension xma(1),b1(1),c1(1)
      aa = z
      do 10 i=1,nrv
      xm = xma(i)
      bc = ( b1(i) + c1(i) * xm ) * xm
      aa = aa - bc
   10 continue
      return
      end
