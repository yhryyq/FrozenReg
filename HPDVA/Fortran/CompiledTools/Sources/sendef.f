C       *************************************************************************
C       *                                                                       *
C       *       PROGRAM NAME:     SENSITIVITY Definition -- sendef.f            *
C       *                                                                       *
C       *       PURPOSE:  Redefine Sensitivity  as                              *
C       *                 the original sensitivity * (Delta- + Delta+) / 6.     *
C       *                                                                       *
C       *       METHOD:   Fortran function using the original sensitivity       *
C       *                 and the Deltas as input parameters to calculate the   *
C       *                 redefinition of sensitivity                           *
C       *       CALLS:    (NONE)                                                *
C       *                                                                       *
C       *       LABELED COMMON BLOCKS:  (NONE)                                  *
C       *                                                                       *
C       *       UNLABELED COMMON BLOCKS: (NONE)                                 *
C       *                                                                       *
C       *                                                                       *
C       *                                                                       *
C       *************************************************************************
C
        real function sendef( asen, adelta, adeltb )
 
        sendef = (asen * (adelta + adeltb) )/ 6.0
 
        return
        end
