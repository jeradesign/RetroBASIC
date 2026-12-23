10 DIM A$(5)
20 C$=A$(1)
30 PRINT "[";LEFT$(C$,1);"]";LEN(A$(2));"[";B$(3);"]"
40 IF A$(4)="" THEN PRINT "EMPTY"
50 A$(5)="X": PRINT A$(5)+A$(0)
