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
     BEEP = 319,
     CLS = 320,
     CMD = 321,
     OPTION = 322,
     BASE = 323,
     PEEK = 324,
     POKE = 325,
     INP = 326,
     NULLS = 327,
     POP = 328,
     RANDOMIZE = 329,
     SYS = 330,
     VARLIST = 331,
     PAUSE = 332,
     WIDTH = 333,
     PRESERVE = 334,
     SLEEP = 335,
     RESTORE = 336,
     ABS = 337,
     SGN = 338,
     CLOG = 339,
     EXP = 340,
     LOG = 341,
     SQR = 342,
     PI = 343,
     RND = 344,
     INT = 345,
     FIX = 346,
     FRAC = 347,
     ROUND = 348,
     CINT = 349,
     CSNG = 350,
     CDBL = 351,
     MOD = 352,
     MOD_INT = 353,
     DIV = 354,
     MAX = 355,
     MIN = 356,
     COS = 357,
     SIN = 358,
     ATN = 359,
     ACS = 360,
     ASN = 361,
     TAN = 362,
     COSH = 363,
     SINH = 364,
     TANH = 365,
     ASC = 366,
     LEFT = 367,
     MID = 368,
     RIGHT = 369,
     LEN = 370,
     STR = 371,
     VAL = 372,
     CHR = 373,
     SEG = 374,
     SUBSTR = 375,
     INSTR = 376,
     INKEY = 377,
     AND = 378,
     OR = 379,
     NOT = 380,
     XOR = 381,
     EQV = 382,
     IMP = 383,
     CMP_LE = 384,
     CMP_GE = 385,
     CMP_NE = 386,
     HASH = 387,
     STMT_SEP = 388,
     ADR = 389,
     FRE = 390,
     SPC = 391,
     TAB = 392,
     POS = 393,
     USR = 394,
     LIN = 395,
     TRAP = 396,
     RESUME = 397,
     ERROR = 398,
     RAISE = 399,
     BREAK = 400,
     ERR = 401,
     EL = 402,
     ER = 403,
     DEFSTR = 404,
     DEFINT = 405,
     DEFSNG = 406,
     DEFDBL = 407,
     CHANGE = 408,
     CONVERT = 409,
     UCASE = 410,
     LCASE = 411,
     STRNG = 412,
     TIME = 413,
     TIME_STR = 414,
     CLK = 415,
     HEX = 416,
     OCT = 417,
     BIN = 418,
     HEXSTR = 419,
     OCTSTR = 420,
     BINSTR = 421,
     UBOUND = 422,
     LBOUND = 423,
     LABEL = 424,
     MAT = 425,
     MATPRINT = 426,
     MATINPUT = 427,
     MATREAD = 428,
     MATGET = 429,
     MATPUT = 430,
     MATZER = 431,
     MATNUL = 432,
     MATCON = 433,
     MATIDN = 434,
     MATTRN = 435,
     MATINV = 436,
     MATDET = 437,
     MATADD = 438,
     MATSUB = 439,
     MATMUL = 440,
     MATSCA = 441,
     MATFIL = 442,
     NUM = 443,
     DATE_STR = 444,
     IMAGE = 445,
     ENTER = 446,
     FILES = 447,
     ASSIGN = 448,
     READ_FILE = 449,
     ELSE = 450,
     PRINT_AT = 451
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
#define BEEP 319
#define CLS 320
#define CMD 321
#define OPTION 322
#define BASE 323
#define PEEK 324
#define POKE 325
#define INP 326
#define NULLS 327
#define POP 328
#define RANDOMIZE 329
#define SYS 330
#define VARLIST 331
#define PAUSE 332
#define WIDTH 333
#define PRESERVE 334
#define SLEEP 335
#define RESTORE 336
#define ABS 337
#define SGN 338
#define CLOG 339
#define EXP 340
#define LOG 341
#define SQR 342
#define PI 343
#define RND 344
#define INT 345
#define FIX 346
#define FRAC 347
#define ROUND 348
#define CINT 349
#define CSNG 350
#define CDBL 351
#define MOD 352
#define MOD_INT 353
#define DIV 354
#define MAX 355
#define MIN 356
#define COS 357
#define SIN 358
#define ATN 359
#define ACS 360
#define ASN 361
#define TAN 362
#define COSH 363
#define SINH 364
#define TANH 365
#define ASC 366
#define LEFT 367
#define MID 368
#define RIGHT 369
#define LEN 370
#define STR 371
#define VAL 372
#define CHR 373
#define SEG 374
#define SUBSTR 375
#define INSTR 376
#define INKEY 377
#define AND 378
#define OR 379
#define NOT 380
#define XOR 381
#define EQV 382
#define IMP 383
#define CMP_LE 384
#define CMP_GE 385
#define CMP_NE 386
#define HASH 387
#define STMT_SEP 388
#define ADR 389
#define FRE 390
#define SPC 391
#define TAB 392
#define POS 393
#define USR 394
#define LIN 395
#define TRAP 396
#define RESUME 397
#define ERROR 398
#define RAISE 399
#define BREAK 400
#define ERR 401
#define EL 402
#define ER 403
#define DEFSTR 404
#define DEFINT 405
#define DEFSNG 406
#define DEFDBL 407
#define CHANGE 408
#define CONVERT 409
#define UCASE 410
#define LCASE 411
#define STRNG 412
#define TIME 413
#define TIME_STR 414
#define CLK 415
#define HEX 416
#define OCT 417
#define BIN 418
#define HEXSTR 419
#define OCTSTR 420
#define BINSTR 421
#define UBOUND 422
#define LBOUND 423
#define LABEL 424
#define MAT 425
#define MATPRINT 426
#define MATINPUT 427
#define MATREAD 428
#define MATGET 429
#define MATPUT 430
#define MATZER 431
#define MATNUL 432
#define MATCON 433
#define MATIDN 434
#define MATTRN 435
#define MATINV 436
#define MATDET 437
#define MATADD 438
#define MATSUB 439
#define MATMUL 440
#define MATSCA 441
#define MATFIL 442
#define NUM 443
#define DATE_STR 444
#define IMAGE 445
#define ENTER 446
#define FILES 447
#define ASSIGN 448
#define READ_FILE 449
#define ELSE 450
#define PRINT_AT 451




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 139 "src/parse.y"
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
#line 451 "src/parse.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

