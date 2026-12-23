10 REM after a backslash (DEC), a false IF ... THEN line goes on to the next
20 REM statement; after a colon (MS) it skips the rest of the line
30 A=0
40 IF A=1 THEN 100\PRINT "BACKSLASH CONTINUES"\IF A=2 THEN 100\PRINT "AGAIN"
50 IF A=1 THEN 100:PRINT "COLON SHOULD NOT PRINT"
60 PRINT "END"
70 END
100 PRINT "WRONG"
