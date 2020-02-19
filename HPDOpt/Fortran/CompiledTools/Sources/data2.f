c ifort data2.f -o data2.exe
c create data file "optd.ans" contains mean,sigma & spread from
c tava run file "R000.ans"
      character*4 ich4
      character*28 ich26
      open(unit=2,file='R000.ans')
      open(unit=3,file='optd.ans')
      rewind(2)       
      rewind(3)
      do 10 i=1,6
      read(2,1) ich4
c      write(6,1) ich4
   10 continue
    1 format(a4)
      read(2,2) ich26,spreada
    2 format(a28,g)
c     write(6,*) spreada
      do 20 i=1,5
      read(2,1) ich4
c     write(6,1) ich4
   20 continue
      read(2,*) fmean,sigma
c     write(6,*) fmean, sigma,spreada
      write(3,*) fmean,sigma,spreada
      close(2)
      close(3)
      stop
      end
