        SUBROUTINE DQSF(H,Y,Z,NDIM)
C       *************************************************************************
C       *                                                                       *
C       *       SUBROUTINE NAME:        QSF                                     *
C       *                                                                       *
C       *       PURPOSE:  Compute the vector of integral values z(i) of the     *
C       *                 function values y(j)'s, from x(1) to x(i), at equi-   *
C       *                 distant points x(i) with the increment h.             *
C       *                                                                       *
C       *       METHOD:   Apply the Simpson's rule and the Newton's 3/8 rule.   *
C       *                                                                       *
C       *       CALLED BY:              MAIN PROGRAM                            *
C       *                                                                       *
C       *       CALLS SUBROUTINES:              (NONE)                          *
C       *                                                                       *
C       *       CALLING SEQUENCE:                                               *
C       *                                                                       *
C       *          CALL QSF(ddx(j),gx(1,j),cfx,nn1)                             *
C       *                                                                       *
C       *       ARGUMENTS:                                                      *
C       *                                                                       *
C       *          INPUT:       H     - the common increment                    *
C       *                       Y     - array of the function values            *
C       *                       NDIM  - # of elements in Y                      *
C       *                                                                       *
C       *          OUTPUT:      Z     - array of the integrals                  *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:          (NONE)                          *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS:        (NONE)                          *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
      implicit double precision (A-H,O-Z)
      DIMENSION Y(10),Z(10)
      HT=H/3.d0
      IF(NDIM-5)7,8,1
c     NDIM IS GREATER THAN 5. PREPARATIONS OF INTEGRATION LOOP
    1 SUM1=Y(2)+Y(2)
      SUM1=SUM1+SUM1
      SUM1=HT*(Y(1)+SUM1+Y(3))
      AUX1=Y(4)+Y(4)
      AUX1=AUX1+AUX1
      AUX1=SUM1+HT*(Y(3)+AUX1+Y(5))
      AUX2=HT*(Y(1)+3.875d0*(Y(2)+Y(5))+2.625d0*(Y(3)+Y(4))+Y(6))
      SUM2=Y(5)+Y(5)
      SUM2=SUM2+SUM2
      SUM2=AUX2-HT*(Y(4)+SUM2+Y(6))
      Z(1)=0.d0
      AUX=Y(3)+Y(3)
      AUX=AUX+AUX
      Z(2)=SUM2-HT*(Y(2)+AUX+Y(4))
      Z(3)=SUM1
      Z(4)=SUM2
c     Fix the first points if small
      DO 33 J=2,4,1
      if (Z(2) < 1.0d-100) then
          Z(2) = 0.0d0
      endif
33    continue
      IF(NDIM-6)5,5,2
c     INTEGRATION LOOP
    2 DO 4 I=7,NDIM,2
      SUM1=AUX1
      SUM2=AUX2
      AUX1=Y(I-1)+Y(I-1)
      AUX1=AUX1+AUX1
      AUX1=SUM1+HT*(Y(I-2)+AUX1+Y(I))
      Z(I-2)=SUM1
      IF(I-NDIM)3,6,6
    3 AUX2=Y(I)+Y(I)
      AUX2=AUX2+AUX2
      AUX2=SUM2+HT*(Y(I-1)+AUX2+Y(I+1))
    4 Z(I-1)=SUM2
    5 Z(NDIM-1)=AUX1
      Z(NDIM)=AUX2
      RETURN
    6 Z(NDIM-1)=SUM2
      Z(NDIM)=AUX1
      RETURN
c     END OF INTEGRATION LOOP
    7 IF(NDIM-3)12,11,8
c     NDIM IS EQUAL TO 4 OR 5
    8 SUM2=1.125d0*HT*(Y(1)+Y(2)+Y(2)+Y(2)+Y(3)+Y(3)+Y(3)+Y(4))
      SUM1=Y(2)+Y(2)
      SUM1=SUM1+SUM1
      SUM1=HT*(Y(1)+SUM1+Y(3))
      Z(1)=0.d0
      AUX1=Y(3)+Y(3)
      AUX1=AUX1+AUX1
      Z(2)=SUM2-HT*(Y(2)+AUX1+Y(4))
      IF(NDIM-5)10,9,9
    9 AUX1=Y(4)+Y(4)
      AUX1=AUX1+AUX1
      Z(5)=SUM1+HT*(Y(3)+AUX1+Y(5))
   10 Z(3)=SUM1
      Z(4)=SUM2
      RETURN
c     NDIM IS EQUAL TO 3
   11 SUM1=HT*(1.25d0*Y(1)+Y(2)+Y(2)-.25d0*Y(3))
      SUM2=Y(2)+Y(2)
      SUM2=SUM2+SUM2
      Z(3)=HT*(Y(1)+SUM2+Y(3))
      Z(1)=0.d0
      Z(2)=SUM1
   12 RETURN
      END
