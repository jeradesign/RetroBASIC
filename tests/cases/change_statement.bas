10 REM CHANGE into a string array element, A(0) as the length, and no
20 REM padding of the numeric array past the characters
30 DIM G(6),G$(6),A(10)
40 FOR X=1 TO 6:G(X)=72:NEXT X
50 G(0)=3:CHANGE G TO G$:PRINT "[";G$;"]"
60 FOR X=1 TO 6:G(0)=X:CHANGE G TO G$(X):NEXT X
70 PRINT "[";G$(1);"][";G$(4);"][";G$;"]"
80 G(0)=2:G(1)=79:G(2)=75:G(3)=0:CHANGE G TO G$(2):PRINT "[";G$(2);"]"
90 A$="ABCDEFGHI":CHANGE A$ TO A
100 A$="XY":CHANGE A$ TO A:PRINT A(0);A(1);A(3);A(9)
