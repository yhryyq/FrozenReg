      subroutine wrtlab1(nrv,iptmd,i6)
c     nrv  == number variables
c     iptmd  == choice of title
c     i6     == unit number for output
      character*110 title
      character*110 blanks
      character*8   tstart
      character*6   tmid1
      character*35  tmid2     
c      character*12  tend(4)
 
      blanks = '                '
      tstart = '   case#'
c      tstart = ' case#  '
      tmid1  = 'levels'
      tmid2  = '         z'
c     tmid2  = '    z'
c     prepare the  heading
      title = tstart // blanks(1:nrv+2) // tmid1 // blanks(1:nrv)
     1// tmid2 
c     insert no of blanks depending on nrv
      write(i6,1001) title
 1001 format (a110)
      return
      end
