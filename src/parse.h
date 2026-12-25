/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     STRING = 258,
     NUMBER = 259,
     DOUBLE = 260,
     SINGLE = 261,
     INTEGER = 262,
     VARIABLE_NAME = 263,
     FUNCTION_NAME = 264,
     HEX_STR = 265,
     OCT_STR = 266,
     BIN_STR = 267,
     REM = 268,
     QUOTEREM = 269,
     BANGREM = 270,
     BYE = 271,
     CLEAR = 272,
     CLR = 273,
     DATA = 274,
     DEF = 275,
     DIM = 276,
     COMMON = 277,
     REDIM = 278,
     END = 279,
     EXIT = 280,
     FOR = 281,
     GET = 282,
     GOSUB = 283,
     GOTO = 284,
     IF = 285,
     INPUT = 286,
     INPUT_LINE = 287,
     LET = 288,
     LIST = 289,
     LIST_FILE = 290,
     LOAD = 291,
     CHAIN = 292,
     SAVE = 293,
     NEXT = 294,
     NEW = 295,
     OF = 296,
     ON = 297,
     PRINT = 298,
     PUT = 299,
     READ = 300,
     RETURN = 301,
     RUN = 302,
     CONT = 303,
     STEP = 304,
     STOP = 305,
     THEN = 306,
     TO = 307,
     USING = 308,
     WAIT = 309,
     OPEN = 310,
     CLOSE = 311,
     STATUS = 312,
     PRINT_FILE = 313,
     INPUT_FILE = 314,
     GET_FILE = 315,
     PUT_FILE = 316,
     _EOF = 317,
     CALL = 318,
     CLS = 319,
     CMD = 320,
     OPTION = 321,
     BASE = 322,
     PEEK = 323,
     POKE = 324,
     INP = 325,
     NULLS = 326,
     POP = 327,
     RANDOMIZE = 328,
     SYS = 329,
     VARLIST = 330,
     PAUSE = 331,
     PRESERVE = 332,
     SLEEP = 333,
     RESTORE = 334,
     ABS = 335,
     SGN = 336,
     CLOG = 337,
     EXP = 338,
     LOG = 339,
     SQR = 340,
     PI = 341,
     RND = 342,
     INT = 343,
     FIX = 344,
     FRAC = 345,
     ROUND = 346,
     CINT = 347,
     CSNG = 348,
     CDBL = 349,
     MOD = 350,
     MOD_INT = 351,
     DIV = 352,
     MAX = 353,
     MIN = 354,
     COS = 355,
     SIN = 356,
     ATN = 357,
     ACS = 358,
     ASN = 359,
     TAN = 360,
     COSH = 361,
     SINH = 362,
     TANH = 363,
     ASC = 364,
     LEFT = 365,
     MID = 366,
     RIGHT = 367,
     LEN = 368,
     STR = 369,
     VAL = 370,
     CHR = 371,
     SEG = 372,
     SUBSTR = 373,
     INSTR = 374,
     INKEY = 375,
     AND = 376,
     OR = 377,
     NOT = 378,
     XOR = 379,
     EQV = 380,
     IMP = 381,
     CMP_LE = 382,
     CMP_GE = 383,
     CMP_NE = 384,
     HASH = 385,
     STMT_SEP = 386,
     ADR = 387,
     FRE = 388,
     SPC = 389,
     TAB = 390,
     POS = 391,
     USR = 392,
     LIN = 393,
     TRAP = 394,
     RESUME = 395,
     ERROR = 396,
     RAISE = 397,
     BREAK = 398,
     ERR = 399,
     EL = 400,
     ER = 401,
     DEFSTR = 402,
     DEFINT = 403,
     DEFSNG = 404,
     DEFDBL = 405,
     CHANGE = 406,
     CONVERT = 407,
     UCASE = 408,
     LCASE = 409,
     STRNG = 410,
     TIME = 411,
     TIME_STR = 412,
     CLK = 413,
     HEX = 414,
     OCT = 415,
     BIN = 416,
     HEXSTR = 417,
     OCTSTR = 418,
     BINSTR = 419,
     UBOUND = 420,
     LBOUND = 421,
     LABEL = 422,
     MAT = 423,
     MATPRINT = 424,
     MATINPUT = 425,
     MATREAD = 426,
     MATGET = 427,
     MATPUT = 428,
     MATZER = 429,
     MATNUL = 430,
     MATCON = 431,
     MATIDN = 432,
     MATTRN = 433,
     MATINV = 434,
     MATDET = 435,
     MATADD = 436,
     MATSUB = 437,
     MATMUL = 438,
     MATSCA = 439,
     MATFIL = 440,
     NUM = 441,
     DATE_STR = 442,
     IMAGE = 443,
     ENTER = 444,
     FILES = 445,
     ASSIGN = 446,
     READ_FILE = 447
   };
#endif
/* Tokens.  */
#define STRING 258
#define NUMBER 259
#define DOUBLE 260
#define SINGLE 261
#define INTEGER 262
#define VARIABLE_NAME 263
#define FUNCTION_NAME 264
#define HEX_STR 265
#define OCT_STR 266
#define BIN_STR 267
#define REM 268
#define QUOTEREM 269
#define BANGREM 270
#define BYE 271
#define CLEAR 272
#define CLR 273
#define DATA 274
#define DEF 275
#define DIM 276
#define COMMON 277
#define REDIM 278
#define END 279
#define EXIT 280
#define FOR 281
#define GET 282
#define GOSUB 283
#define GOTO 284
#define IF 285
#define INPUT 286
#define INPUT_LINE 287
#define LET 288
#define LIST 289
#define LIST_FILE 290
#define LOAD 291
#define CHAIN 292
#define SAVE 293
#define NEXT 294
#define NEW 295
#define OF 296
#define ON 297
#define PRINT 298
#define PUT 299
#define READ 300
#define RETURN 301
#define RUN 302
#define CONT 303
#define STEP 304
#define STOP 305
#define THEN 306
#define TO 307
#define USING 308
#define WAIT 309
#define OPEN 310
#define CLOSE 311
#define STATUS 312
#define PRINT_FILE 313
#define INPUT_FILE 314
#define GET_FILE 315
#define PUT_FILE 316
#define _EOF 317
#define CALL 318
#define CLS 319
#define CMD 320
#define OPTION 321
#define BASE 322
#define PEEK 323
#define POKE 324
#define INP 325
#define NULLS 326
#define POP 327
#define RANDOMIZE 328
#define SYS 329
#define VARLIST 330
#define PAUSE 331
#define PRESERVE 332
#define SLEEP 333
#define RESTORE 334
#define ABS 335
#define SGN 336
#define CLOG 337
#define EXP 338
#define LOG 339
#define SQR 340
#define PI 341
#define RND 342
#define INT 343
#define FIX 344
#define FRAC 345
#define ROUND 346
#define CINT 347
#define CSNG 348
#define CDBL 349
#define MOD 350
#define MOD_INT 351
#define DIV 352
#define MAX 353
#define MIN 354
#define COS 355
#define SIN 356
#define ATN 357
#define ACS 358
#define ASN 359
#define TAN 360
#define COSH 361
#define SINH 362
#define TANH 363
#define ASC 364
#define LEFT 365
#define MID 366
#define RIGHT 367
#define LEN 368
#define STR 369
#define VAL 370
#define CHR 371
#define SEG 372
#define SUBSTR 373
#define INSTR 374
#define INKEY 375
#define AND 376
#define OR 377
#define NOT 378
#define XOR 379
#define EQV 380
#define IMP 381
#define CMP_LE 382
#define CMP_GE 383
#define CMP_NE 384
#define HASH 385
#define STMT_SEP 386
#define ADR 387
#define FRE 388
#define SPC 389
#define TAB 390
#define POS 391
#define USR 392
#define LIN 393
#define TRAP 394
#define RESUME 395
#define ERROR 396
#define RAISE 397
#define BREAK 398
#define ERR 399
#define EL 400
#define ER 401
#define DEFSTR 402
#define DEFINT 403
#define DEFSNG 404
#define DEFDBL 405
#define CHANGE 406
#define CONVERT 407
#define UCASE 408
#define LCASE 409
#define STRNG 410
#define TIME 411
#define TIME_STR 412
#define CLK 413
#define HEX 414
#define OCT 415
#define BIN 416
#define HEXSTR 417
#define OCTSTR 418
#define BINSTR 419
#define UBOUND 420
#define LBOUND 421
#define LABEL 422
#define MAT 423
#define MATPRINT 424
#define MATINPUT 425
#define MATREAD 426
#define MATGET 427
#define MATPUT 428
#define MATZER 429
#define MATNUL 430
#define MATCON 431
#define MATIDN 432
#define MATTRN 433
#define MATINV 434
#define MATDET 435
#define MATADD 436
#define MATSUB 437
#define MATMUL 438
#define MATSCA 439
#define MATFIL 440
#define NUM 441
#define DATE_STR 442
#define IMAGE 443
#define ENTER 444
#define FILES 445
#define ASSIGN 446
#define READ_FILE 447




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 77 "src/parse.y"
{
  double d;
  int i;
  char *s;
  list_t *l;
  statement_t *statement;
  expression_t *expression;
  variable_reference_t *variable;
}
/* Line 1529 of yacc.c.  */
#line 443 "src/parse.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

