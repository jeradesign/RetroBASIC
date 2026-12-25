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

#include <strings.h>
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

/* set while a DATA statement still owes an item: at its start and after each
   comma. A comma, colon or line end that arrives then ends an empty item. */
static int data_item_pending = 0;


/* keywords that could otherwise be split by the crunched-code rule; see the
   rule for the reason. The text is yytext, then the held character, then
   what follows it in the buffer. */
static int keyword_starts_here(const char *text, int len, char held)
{
  static const char *words[] = { "ABS", "ACS", "BYE", "CLS", "COS", "DET",
    "FRE", "GET", "INT", "LET", "LIST", "LOG", "MAT", "NOT", "OCT", "POS",
    "PUT", "SPA", "SYS", "TAN", "TO", NULL };
  char buf[8];
  int n = 0;
  for (int i = 0; i < len && n < 7; i++)
    buf[n++] = text[i];
  if (n < 7)
    buf[n++] = held;
  for (const char *rest = text + len + 1; n < 7 && *rest; rest++)
    buf[n++] = *rest;
  buf[n] = '\0';
  for (int i = 0; words[i]; i++) {
    const char *w = words[i];
    int k = 0;
    while (w[k] && buf[k] && toupper((unsigned char)buf[k]) == w[k])
      k++;
    if (w[k] == '\0' && k > len)
      return 1;
  }
  return 0;
}

/* the action for the crunched-code rules. Each head has a fixed length, so
   flex can find where the trailing keyword starts. But a keyword that starts
   at the name's first letter wins, as in "1TOR(K)" (TO R) or "TAND" (TAN D),
   so give way when the text here begins one. */
#define CRUNCHED_NAME \
  do { \
    if (keyword_starts_here(yytext, yyleng, yy_hold_char)) \
      REJECT; \
    yylval.s = str_new(yytext); \
    return VARIABLE_NAME; \
  } while (0)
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
IMAGE.*   { yylval.s = str_new(str_copy(yytext + 5, yyleng - 5)); return IMAGE; } // HP format line for PRINT USING
FILES.*   { yylval.s = str_new(str_copy(yytext + 5, yyleng - 5)); return FILES; } // HP: FILES name,name,... or *
'.*       { yylval.s = str_new(str_copy(yytext + 1, yyleng - 1)); return QUOTEREM; } // short form in MS
!.*       { yylval.s = str_new(str_copy(yytext + 1, yyleng - 1)); return BANGREM; }  // later MS allow bang as well
BYE       { return BYE; }   // also SYSTEM and GOODBYE
CLEAR     { return CLEAR; }
CLR       { return CLEAR; } // synonyms
DEF       { return DEF; }
DATA      { BEGIN(DATA_STATEMENT); data_item_pending = 1; return DATA; }
DIM       { return DIM; }
COM       { return COMMON; }
COMMON    { return COMMON; }
END       { return END; }
FNEND     { return FNEND; }
FOR       { return FOR; }
GO" "?SUB { return GOSUB; }
GO" "?TO  { return GOTO; }
GOT       { return GOTO; }    // three-letter abbreviation, as in WAR-2 (101 BASIC Computer Games)
GOT/[0-9]+ { return GOTO; }   // GOT500: the digits count toward the match, so a long name does not take it
IF        { return IF; }
INPUT     { return INPUT; }
LINPUT    { return INPUT_LINE; }
ENTER     { return ENTER; } // HP timed input, ENTER limit,time,variable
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
NULL      { return NULLS; }   // MS BASIC, nulls after each line; ignored
PRINT     { return PRINT; }
PRINT[ \t]*@ { return PRINT_AT; } /* TRS-80 PRINT @ position */
PRI       { return PRINT; }   // three-letter abbreviation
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
ELSE      { return ELSE; }
THE       { return THEN; }    // three-letter abbreviation
THE/[0-9]+ { return THEN; }   // THE20, as GOT500
TO        { return TO; }
USING     { return USING; }

 /* extended statements found in some versions*/
BEEP      { return BEEP; }    // sounds the bell, in GW-BASIC and others
CALL      { return CALL; }    // used to call system functions in TI-99 and some other BASICs
CLS       { return CLS; }     // clear screen, do not confuse with CLR or CLEAR
HOME      { return HOME; }    // Applesoft: clear the screen and home the cursor
TEXT      { return TEXT_MODE; } // Applesoft: back to the text screen
INVERSE   { return INVERSE; } // Applesoft: print black on white
NORMAL    { return NORMAL; }  // Applesoft: print white on black
FLASH     { return FLASH; }   // Applesoft: print flashing text
HTAB      { return HTAB; }    // Applesoft: move the cursor to a column
VTAB      { return VTAB; }    // Applesoft: move the cursor to a row
SPEED     { return SPEED; }   // Applesoft: SPEED=n sets the output speed
CMD       { return CMD; }     // redirects output of PRINT to another device
EXEC      { return CALL; }    //
GET       { return GET; }
PUT       { return PUT; }
OPTION    { return OPTION; }
BASE      { return BASE; }
RANDOMIZE { return RANDOMIZE; }
RANDOM    { return RANDOMIZE; } // DEC BASIC-PLUS spells it RANDOM
TIMER     { return RANDOMIZE; } // this returns the RANDOMIZE token instead of making a new one
SYS       { return SYS; }     // same as CALL
SYSTEM    { return SYS; }     // same as CALL
VARLIST   { return VARLIST; }
PAUSE     { return PAUSE; }
LPRINT    { return PRINT; }  // MS BASIC line printer; printed to the console
WIDTH     { return WIDTH; }  // MS BASIC terminal width; ignored
SLEEP     { return SLEEP; }   // BASIC-PLUS and EduSystem, in seconds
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
COT       { return COT; }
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
ASC[ ]*"("[ ]*(NUL|SOH|STX|ETX|EOT|ENQ|ACK|BEL|DLE|DC1|DC2|DC3|DC4|NAK|SYN|ETB|CAN|SUB|ESC|DEL)[ ]*")" {
            /* Dartmouth: ASC of an ASCII character's name is its code; the
               three-letter names are read here, before a long variable name
               would be cut to two letters */
            static const char *names[] = { "NUL", "SOH", "STX", "ETX", "EOT", "ENQ", "ACK", "BEL",
              "DLE", "DC1", "DC2", "DC3", "DC4", "NAK", "SYN", "ETB", "CAN", "SUB", "ESC", "DEL" };
            static const int codes[] = { 0, 1, 2, 3, 4, 5, 6, 7,
              16, 17, 18, 19, 20, 21, 22, 23, 24, 26, 27, 127 };
            const char *p = strchr(yytext, '(') + 1;
            while (*p == ' ') p++;
            yylval.d = 0;
            for (int i = 0; i < 20; i++)
              if (strncasecmp(p, names[i], 3) == 0)
                yylval.d = codes[i];
            return NUMBER;
          }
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
SST       { return MID; } // from PDP-11 BASIC
 /* aliases for MID found in some versions */
INKEY\$   { return INKEY; }

 /* system functions */
ADR       { return ADR; }
FRE       { return FRE; }
TAB       { return TAB; }   // also a statement in Integer BASIC
SPC       { return SPC; }
SPA/[ \t]*\( { return SPC; } // from HP, same as SPC. only before a parenthesis, so SPACE is a name
INP       { return INP; }   // MS BASIC, read an I/O port; always 0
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
 /* Applesoft ignores spaces inside these, and its LIST prints <> as "<  >" */
\<[ \t]*=       { return CMP_LE; }
=[ \t]*\<       { return CMP_LE; }
\>[ \t]*=       { return CMP_GE; }
=[ \t]*\>       { return CMP_GE; }
\<[ \t]*\>      { return CMP_NE; }
\>[ \t]*\<      { return CMP_NE; }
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
TIM/[ ]*"(" { return TIM; } // HP TIM(X): minute, hour, day of year or year
CLK       { return CLK; } // fractional hours since midnight
CLK\$     { return TIME_STR; } // from BASIC-PLUS
DAT\$     { return DATE_STR; } // from PDP-11 BASIC, the date as MM/DD/YY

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
ASSIGN    { return ASSIGN; } // HP: ASSIGN name,file,return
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
\&[Hh][0-9a-fA-F]+ {
            /* Microsoft style, as in POKE &H4020,T */
            yylval.d = (double)strtol(yytext + 2, NULL, 16);
            return NUMBER;
          }
\&[Oo][0-7]+ {
            yylval.d = (double)strtol(yytext + 2, NULL, 8);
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

 /* other numeric constants and line numbers; MS BASIC allows a
    single (!) or double (#) precision suffix on a constant, as in
    M=33000!, and DEC BASIC-PLUS marks an integer constant with %, as
    in I%=1%; strtod ignores the suffix */
[0-9]*[0-9.][0-9]*([Ee][-+]?[0-9]+)?[!#%]? {
            yylval.d = strtod(yytext, NULL);
            return NUMBER;
          }

 /* user defined functions: Microsoft BASIC allows spaces after FN, as in
    DEF FN A(X), and FN A is the same function as FNA, so drop them */
"FN"[ \t]*[A-Za-z@][A-Za-z0-9_]?[\$%\!#]? {
            char *name = str_new(yytext);
            int j = 0;
            for (int i = 0; name[i]; i++)
              if (name[i] != ' ' && name[i] != '\t')
                name[j++] = name[i];
            name[j] = '\0';
            yylval.s = name;
            return FUNCTION_NAME;
          }

 /* variable references */
 /* a letter and two or more digits, as in Z10 or A12$: Microsoft BASIC
    allows longer names but only the first two characters count, so Z10 is
    the same variable as Z1. Only digits follow the letter, so this can't
    take in a keyword: TO11 is still TO 11. */
[A-Za-z@][0-9][0-9]+[\$%\!#]? {
            char name[4];
            int n = 2;
            name[0] = yytext[0];
            name[1] = yytext[1];
            if (strchr("$%!#", yytext[yyleng - 1]))
              name[n++] = yytext[yyleng - 1];
            name[n] = '\0';
            yylval.s = str_new(name);
            return VARIABLE_NAME;
          }

 /* currently set to allow only one or two chars plus an optional type indicator
    replace the ? with a * for multi-char variables */
[A-Za-z@][A-Za-z0-9_]?[\$%\!#]? {
            /* HP has no # type suffix: there, # is not-equal, so in IF I#J
               the # is given back to be scanned as an operator */
            if (string_slicing && yyleng > 1 && yytext[yyleng - 1] == '#')
              yyless(yyleng - 1);
            yylval.s = str_new(yytext);
            return VARIABLE_NAME;
          }

 /* crunched code: in "IFA=BTHEN" or "U-C=XANDV" the name stops where a
    keyword begins, as in Microsoft's tokenizer. The keyword is trailing
    context, so it counts toward the longest match but is scanned next. */
[A-Za-z@]/(AND|OR|THEN|TO|STEP|GOTO|GOSUB|ELSE) { CRUNCHED_NAME; }
[A-Za-z@][\$%\!#]/(AND|OR|THEN|TO|STEP|GOTO|GOSUB|ELSE) { CRUNCHED_NAME; }
[A-Za-z@][A-Za-z0-9_]/(AND|OR|THEN|TO|STEP|GOTO|GOSUB|ELSE) { CRUNCHED_NAME; }
[A-Za-z@][A-Za-z0-9_][\$%\!#]/(AND|OR|THEN|TO|STEP|GOTO|GOSUB|ELSE) { CRUNCHED_NAME; }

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
\"[^"\n]*[\"\n] {
            if (yytext[yyleng - 1] == '\n')
              yyless(yyleng - 1); /* unterminated string: give the line end back */
            else
              yytext[yyleng - 1] = '\0';
            yylval.s = str_new(yytext + 1);
            return STRING;
          }

 /* preserve line ends */
[\n]        { BEGIN(INITIAL); return '\n'; }

 /* eat other whitespace */
[ \t\r\l]   {  }

 /* DATA statements convert everything to a string */
<DATA_STATEMENT>{
 /* a quoted item may contain commas and colons */
[ \t]*\"[^"\n]*\"[ \t]* {
            yytext = str_trim(yytext);
            yytext = str_unquote(yytext);
            yylval.s = str_new(yytext);
            data_item_pending = 0;
            return STRING;
          }

 /* a quoted item with no closing quote runs to the end of the line, colons
    and commas included, as it does in Microsoft BASIC */
[ \t]*\"[^"\n]*/\n {
            yylval.s = str_new(strchr(yytext, '"') + 1);
            data_item_pending = 0;
            return STRING;
          }

[^,:\n]* {
            // with --data-comments, an apostrophe outside quotes starts a
            // remark, as in Dartmouth BASIC: hand the rest of the line back
            // to the normal scanner, which reads it as a ' remark
            if (data_comments) {
              char *apostrophe = strchr(yytext, '\'');
              if (apostrophe != NULL) {
                int item_length = (int)(apostrophe - yytext);
                yyless(item_length);
                BEGIN(INITIAL);
                if (strspn(yytext, " \t") == (size_t)item_length)
                  break; // only blanks before the remark, so no item here
              }
            }

            // eat any leading and trailing whitespace
            yytext = str_trim(yytext);
            
            // and quotes
            yytext = str_unquote(yytext);

            yylval.s = str_new(yytext);
            data_item_pending = 0;
            return STRING;
          }

 /* an item left empty, as in "DATA A,,B" or "DATA A,", is an empty string;
    the separator is scanned again once the item has been returned */
[,:\n] {
            if (data_item_pending) {
              yyless(0);
              data_item_pending = 0;
              yylval.s = str_new("");
              return STRING;
            }
            if (yytext[0] == ',') {
              data_item_pending = 1;
              return ','; // triggers the exprlist syntax
            }
            /* colons or line-ends end the data statement and reset the state */
            BEGIN(INITIAL);
            return yytext[0];
          }
}

. printf("Bad input character '%s' at line %d\n", yytext, yylineno);

%%
