%{
/* Lexical analyser for RetroBASIC
   Copyright (C) 2020 Maury Markowitz

   Based on gnbasic
   Copyright (C) 1998 James Bowman
 
This file is part of RetroBASIC.

RetroBASIC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

RetroBASIC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with RetroBASIC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
  
/**
 * @file scan.l
 * @author Maury Markowitz
 * @brief lex/flex scanner
 *
 */

#include "retrobasic.h"
#include "strng.h"
#include "parse.h"
#include <ctype.h>

#if defined(WIN32) || defined(_WIN32)
#include <io.h>
/* Declare Windows functions for cross-compiler compatibility */
int _isatty(int fd);
#define isatty _isatty
#endif

/* the keywords a long name is checked against, as Microsoft's tokenizer
   finds a keyword anywhere in a line: "NEXTJ" is NEXT J and "WORD" is W OR D.
   Names with a $ are only keywords with it. The list also holds words
   that only some dialect branches scan as keywords, such as NULL. */
static const char *long_name_keywords[] = {
  "ABS", "ACS", "ADR", "AND", "ASC", "ASCII", "ASN", "ASSIGN", "ATN", "BASE",
  "BIN", "BIN$", "BREAK", "BYE", "CALL", "CHAIN", "CHANGE", "CHR$", "CLEAR",
  "CLK", "CLK$", "CLOG", "CLOSE", "CLR", "CLS", "CMD", "COM", "COMMON",
  "CON", "CONT", "CONVERT", "COS", "COSH", "CSH", "DAT$", "DATA", "DEF",
  "DEFDBL", "DEFINT", "DEFSNG", "DEFSTR", "DET", "DIM", "DISPOSE", "DIV",
  "ELSE", "END", "ENTER", "EOF", "EQV", "ERL", "ERN", "ERR", "ERR$", "ERROR",
  "EXEC", "EXIT", "EXP", "FIX", "FN", "FOR", "FRAC", "FRE", "GET", "GOSUB",
  "GOTO", "HEX", "HEX$", "IDN", "IF", "IMP", "INDEX", "INKEY$", "INP",
  "INPUT", "INSTR", "INT", "INV", "LABEL", "LBOUND", "LCASE$", "LEFT$",
  "LEN", "LET", "LIN", "LINPUT", "LIST", "LN", "LOAD", "LOG", "LPRINT",
  "MAT", "MAX", "MID$", "MIN", "MOD", "NEW", "NEXT", "NOT", "NUL$", "NULL",
  "NUM", "OCT", "OCT$", "OF", "ON", "OPEN", "OPTION", "OR", "PAUSE", "PEEK",
  "PI", "POKE", "POP", "POS", "PRESERVE", "PRINT", "PUT", "RAISE",
  "RANDOMIZE", "READ", "REDIM", "REM", "REPEAT$", "RESTORE", "RESUME",
  "RETURN", "RIGHT$", "RND", "ROUND", "RUN", "SAVE", "SEG$", "SGN", "SIN",
  "SINH", "SNH", "SPA", "SPACE$", "SPC", "SQR", "SST", "STATUS", "STEP",
  "STOP", "STR$", "STRING$", "SUBSTR$", "SUBSTRING$", "SYS",
  "SYSTEM", "TAB", "TAN", "TANH", "THEN", "TI", "TI$", "TIME", "TIME$",
  "TIMER", "TNH", "TO", "TRAP", "TRN", "UBOUND", "UCASE$", "USING", "USR",
  "VAL", "VARLIST", "WIDTH", "XOR", "ZER", NULL };

/* where the first keyword in a long name starts, or -1 */
static int long_name_keyword(const char *text, int len, char next)
{
  for (int i = 0; i < len; i++)
    for (int w = 0; long_name_keywords[w]; w++) {
      const char *k = long_name_keywords[w];
      int n = 0;
      while (k[n] && i + n < len && toupper((unsigned char)text[i + n]) == k[n])
        n++;
      /* SPA is only a keyword before a parenthesis, so SPACE is a name */
      if (k[n] == '\0' && strcmp(k, "SPA") == 0 && !(i + n == len && next == '('))
        continue;
      if (k[n] == '\0')
        return i;
    }
  return -1;
}

%}

%option noyywrap
%option caseless
%option yylineno
%option reject
 //%option nodefault

%x DATA_STATEMENT

%%

 /* end of file */
"\032"  {
          yyterminate();
        }
<<EOF>> {
          yyterminate();
        }

 /* statements */
 /* REM statements are odd because they consist of a token and a line of text, but
    the rest of the line is part of the statement. If you want to keep the REM part as
    a separate token, this is the simplest solution. See:
    https://stackoverflow.com/questions/59117309/rest-of-line-in-bison/59122569#59122569
  */
REM.*     { yylval.s = str_new(str_copy(yytext + 3, yyleng - 3)); return REM; }
'.*       { yylval.s = str_new(str_copy(yytext + 1, yyleng - 1)); return QUOTEREM; } // short form in MS
!.*       { yylval.s = str_new(str_copy(yytext + 1, yyleng - 1)); return BANGREM; }  // later MS allow bang as well
BYE       { return BYE; }   // also SYSTEM and GOODBYE
CLEAR     { return CLEAR; }
CLR       { return CLEAR; } // synonyms
DEF       { return DEF; }
DATA      { BEGIN(DATA_STATEMENT); return DATA; }
DIM       { return DIM; }
COM       { return COMMON; }
COMMON    { return COMMON; }
END       { return END; }
FOR       { return FOR; }
GO" "?SUB { return GOSUB; }
GO" "?TO  { return GOTO; }
IF        { return IF; }
INPUT     { return INPUT; }
LINPUT    { return INPUT_LINE; }
LINE" "?INPUT    { return INPUT_LINE; }
INPUT" "?LINE    { return INPUT_LINE; }
LET       { return LET; }
LIST      { return LIST; }
LOAD      { return LOAD; }
CHAIN     { return CHAIN; }
SAVE      { return SAVE; }
NEXT      { return NEXT; }
NEW       { return NEW; }   // also CLEAR (sometimes with options), ERASE and SCRATCH
OF        { return OF; }
ON        { return ON; }
POKE      { return POKE; }
PRINT     { return PRINT; }
\?        { return PRINT; }  /* ? is an alias for PRINT in many BASIC dialects */
READ      { return READ; }
REDIM     { return REDIM; }
RESTORE   { return RESTORE; }
RETURN    { return RETURN; }
RUN       { return RUN; }
CONT      { return CONT; }
STEP      { return STEP; }
STOP      { return STOP; }
THEN      { return THEN; }
TO        { return TO; }
USING     { return USING; }

 /* extended statements found in some versions*/
CALL      { return CALL; }    // used to call system functions in TI-99 and some other BASICs
CLS       { return CLS; }     // clear screen, do not confuse with CLR or CLEAR
CMD       { return CMD; }     // redirects output of PRINT to another device
EXEC      { return CALL; }    //
GET       { return GET; }
PUT       { return PUT; }
OPTION    { return OPTION; }
BASE      { return BASE; }
RANDOMIZE { return RANDOMIZE; }
TIMER     { return RANDOMIZE; } // this returns the RANDOMIZE token instead of making a new one
SYS       { return SYS; }     // same as CALL
SYSTEM    { return SYS; }     // same as CALL
VARLIST   { return VARLIST; }
PAUSE     { return PAUSE; }
PRESERVE  { return PRESERVE; }
POP       { return POP; }
DISPOSE   { return POP; }     // same as POP
EXIT      { return EXIT; }    // slightly different than pop
RESUME    { return RESUME; }
TRAP      { return TRAP; }
ERROR     { return ERROR; }
ERR       { return ERROR; }
RAISE     { return RAISE; }
BREAK     { return BREAK; }

 /* math functions */
ABS       { return ABS; }
ACS       { return ACS; }
ASN       { return ASN; }
ATN       { return ATN; }
COS       { return COS; }
COSH      { return COSH; }
CLOG      { return CLOG; } // CLG on Honeywell Series 60
CSH       { return COSH; }
EXP       { return EXP; }
FIX       { return FIX; }
FRAC      { return FRAC; }
INT       { return INT; }
LN        { return LOG; }
LOG       { return LOG; }
PI        { return PI; }
SIN       { return SIN; }
SINH      { return SINH; }
SGN       { return SGN; }
SQR       { return SQR; }
SNH       { return SINH; }
ROUND     { return ROUND; }
RND       { return RND; }
TAN       { return TAN; }
TANH      { return TANH; }
TNH       { return TANH; }
VAL       { return VAL; }

 /* string-related functions */
ASC       { return ASC; } // CODE on Sinclair due to being non-ASCII, CH on Atom (no parens)
ASCII     { return ASC; } // DEC version of ASC
CHR\$     { return CHR; } // CHR (SOL and SWTP), CHAR (MAX-BASIC), CHAR$ (Micropolis)
LEFT\$    { return LEFT; }
RIGHT\$   { return RIGHT; }
MID\$     { return MID; }
LEN       { return LEN; }
STR\$     { return STR; } // also NUM$ in some dialects
INSTR     { return INSTR; } // also INDEX and POS
INDEX     { return INSTR; } // also FIND and other variations
 /* aliases for MID found in some versions */
SEG\$     { return MID; }
SUBSTR\$  { return MID; }
SUBSTRING\$  { return MID; }
 /* aliases for MID found in some versions */
INKEY\$   { return INKEY; }

 /* system functions */
ADR       { return ADR; }
FRE       { return FRE; }
TAB       { return TAB; }   // also a statement in Integer BASIC
SPC       { return SPC; }
SPA/[ \t]*\( { return SPC; } // from HP, same as SPC. only before a parenthesis, so SPACE is a name
PEEK      { return PEEK; }  // also EXAM (North Star) and FETCH (Digital Group Opus)
POS       { return POS; }   // COUNT in Atom
USR       { return USR; }
LIN       { return LIN; }
ERL       { return EL; }
ERN       { return ER; }
ERR\$     { return ERR; }

 /* various operators and punctuation */
 /* DEC EduSystem dialects use backslash as a statement separator */
 \\                              { return STMT_SEP; }
 [:,;()\[\]\^=+\-*/\<\>\&]     { return yytext[0]; }
MOD       { return MOD; }
DIV       { return DIV; }
MAX       { return MAX; }
MIN       { return MIN; }

 /* alternate form for power */
"**"      { return '^'; } // FIXME: we should have a separate token for this?

 /* binary operators */
AND       { return AND; }
OR        { return OR; }
NOT       { return NOT; }
XOR       { return XOR; }
EQV       { return EQV; }
IMP       { return IMP; }

 /* comparison operators */
\<=       { return CMP_LE; }
=\<       { return CMP_LE; }
\>=       { return CMP_GE; }
=\>       { return CMP_GE; }
\<\>      { return CMP_NE; }
\>\<      { return CMP_NE; }
#         { return HASH; } // use a separate token here to preserve it in LIST

 /* defs added in Extended BASIC */
 /* FIXME: these are actually easy to do, simply run them as DIMs so they get entered into the var list */
DEFSTR    { return DEFSTR; }
DEFINT    { return DEFINT; }
DEFSNG    { return DEFSNG; }
DEFDBL    { return DEFDBL; }

 /* other string commands and functions */
CHANGE    { return CHANGE; }
CONVERT   { return CONVERT; }
UCASE\$   { return UCASE; }
LCASE\$   { return LCASE; }
SPACE\$   { return SPC; }   // returns n spaces as a value, which is how our SPC works anyway
STRING\$  { return STRNG; } // returns n copies of a given string
REPEAT\$  { return STRNG; } // alternate form of STRING

 /* commodore-style TIME and TIME$ */
TIME\$    { return TIME_STR; }
TIME      { return TIME; }
 /* and their alternate short forms */
TI\$      { return TIME_STR; }
TI        { return TIME; }
CLK       { return CLK; } // fractional hours since midnight
CLK\$     { return TIME_STR; } // from BASIC-PLUS

 /* HEX, OCT and BIN conversions */
BIN       { return BIN; }
BIN\$     { return BINSTR; }
HEX       { return HEX; }
HEX\$     { return HEXSTR; }
OCT       { return OCT; }
OCT\$     { return OCTSTR; }

 /* array utilities */
UBOUND    { return UBOUND; }
LBOUND    { return LBOUND; }

 /* line labels, procedures, etc. */
LABEL     { return LABEL; }

 /* file handling */
OPEN      { return OPEN; }
CLOSE     { return CLOSE; }
STATUS    { return STATUS; }
EOF       { return _EOF; }

 /* matrix commands and functions */
MAT       { return MAT; }     // assignments
ZER       { return MATZER; }  // all-0 matrix
NUL\$     { return MATNUL; }  // all empty string matrix
CON       { return MATCON; }  // all-1 matrix
IDN       { return MATIDN; }  // identity matrix
INV       { return MATINV; }  // invert
TRN       { return MATTRN; }  // transpose
DET       { return MATDET; }  // determinant

NUM       { return NUM; }  // number of items type in a single INPUT, or VAL in Digital Group

 /* hex, oct and bin strings encoding numbers */
\&[0-9a-fA-F]+  {
            yylval.d = (double)strtol(yytext + 1, NULL, 16);
            return NUMBER;
          }
0[x|h|X|H][0-9a-fA-F]+ {
            yylval.d = (double)strtol(yytext + 2, NULL, 16);
            return NUMBER;
          }
0[o|O][0-7]+ {
            yylval.d = (double)strtol(yytext + 2, NULL, 8);
            return NUMBER;
          }
0[b|B][0-1]+ {
            yylval.d = (double)strtol(yytext + 2, NULL, 2);
            return NUMBER;
          }

 /* other numeric constants and line numbers */
[0-9]*[0-9.][0-9]*([Ee][-+]?[0-9]+)? {
            yylval.d = strtod(yytext, NULL);
            return NUMBER;
          }

 /* user defined functions */
"FN"[A-Za-z@][A-Za-z0-9_]?[\$%\!#]? {
            yylval.s = str_new(yytext);
            return FUNCTION_NAME;
          }

 /* variable references */
 /* currently set to allow only one or two chars plus an optional type indicator
    replace the ? with a * for multi-char variables */
[A-Za-z@][A-Za-z0-9_]?[\$%\!#]? {
            yylval.s = str_new(yytext);
            return VARIABLE_NAME;
          }

 /* longer names: Microsoft BASIC allows them but only the first two
    characters count, so DXY is the same variable as DX. The name ends where
    a keyword starts, as in "XYTO5" (XY TO 5); one that starts the text, as
    in "NEXTJ", is given back to the keyword rules. */
[A-Za-z@][A-Za-z0-9_][A-Za-z0-9_]+[\$%\!#]? {
            int k = long_name_keyword(yytext, yyleng, yy_hold_char);
            char name[4];
            int n = 2;
            if (k == 0)
              REJECT;
            if (k > 0) {
              yyless(k);
              if (k < 2)
                n = k;
            }
            memcpy(name, yytext, n);
            if (k < 0 && strchr("$%!#", yytext[yyleng - 1]))
              name[n++] = yytext[yyleng - 1];
            name[n] = '\0';
            yylval.s = str_new(name);
            return VARIABLE_NAME;
          }

 /* string constants */
\"[^"^\n]*[\"\n] {
            yytext[strlen(yytext) - 1] = '\0';
            yylval.s = str_new(yytext + 1);
            return STRING;
          }

 /* preserve line ends */
[\n]        { BEGIN(INITIAL); return '\n'; }

 /* eat other whitespace */
[ \t\r\l]   {  }

 /* DATA statements convert everything to a string */
<DATA_STATEMENT>{
[^,:\n]* {
            // eat any leading and trailing whitespace
            yytext = str_trim(yytext);
            
            // and quotes
            yytext = str_unquote(yytext);

            yylval.s = str_new(yytext);
            return STRING;
          }

[,] { return ','; } // triggers the exprlist syntax
 
 /* colons or line-ends end the data statement and reset the state */
[:] { BEGIN(INITIAL); return ':'; }
[\n] { BEGIN(INITIAL); return '\n'; }
}

. printf("Bad input character '%s' at line %d\n", yytext, yylineno);

%%
