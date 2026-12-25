10 REM an empty line in a file is read by INPUT# as an empty string
20 OPEN 1,"tests/cases/input_file_empty_line.txt","R"
30 FOR I=1 TO 3:INPUT #1,A$:PRINT I;"[";A$;"]":NEXT I
40 CLOSE 1
