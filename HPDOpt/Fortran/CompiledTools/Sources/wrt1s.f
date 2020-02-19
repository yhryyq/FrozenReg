      subroutine wrt1s(nrv,iptmd,i6)
c     nrv  == number variables
c     iptmd  == choice of title
c     i6     == unit number for output
c23456789012345678902234567890323456789042345678905234567890623456789072
      character*110 title
      character*110 blanks
      character*7   tstart
c      character*41  tmid
      character*5   tmid1
      character*35  tmid2     
      character*12  tend(4)
 
      blanks = '                '
      tstart = ' case# '
c      tmid   = ' level  mean        sigma   |mean|/sigma '
      tmid1  = 'level'
      tmid2  = 'mean        sigma     |mean|/sigma '
      tend(1)  = ' mean-3sigma'
      tend(2)  = ' mean+3sigma'
      tend(3)  = '     z_range' 
      tend(4)  = '            '

c     prepare the  heading
      title = tstart // blanks(1:nrv+2) // tmid1 // blanks(1:nrv)
     1// tmid2 // blanks(1:nrv) // tend(iptmd)
c     insert no of blanks depending on rv
      write(i6,1001) title
 1001 format (a110)
      return

      end
      subroutine wrt2s(nrv,iptmd,i6)
c     nrv  == number variables
c     iptmd  == choice of title
c     i6     == unit number for output
c23456789012345678902234567890323456789042345678905234567890623456789072
      character*110 title
      character*110 blanks

      character*7   tstart
      character*5   tmid1
      character*59  tmid2
      character*12  tend(4)
      blanks = '                '

      tstart = ' case# '
      tmid1  = 'level'    
      tmid2  = 
     1'mean        xsigz       ysigz       sigmaz    |mean|/sigmaz'
c     1'level  mean        xsigz       ysigz       sigmaz    |mean|/sigmaz'

      tend(1)  = ' mean-3sigma'
      tend(2)  = ' mean+3sigma'
      tend(3)  = '     z_range' 
      tend(4)  = '            '
c     prepare the  heading
      title = tstart // blanks(1:nrv+2) // tmid1 // blanks(1:nrv) 
     1// tmid2 // blanks(1:nrv) // tend(iptmd)
c     insert no of blanks depending on rv
      write(i6,1001) title
 1001 format (a110)
      return
      end



