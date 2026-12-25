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
     HOME = 321,
     TEXT_MODE = 322,
     INVERSE = 323,
     NORMAL = 324,
     FLASH = 325,
     HTAB = 326,
     VTAB = 327,
     SPEED = 328,
     CMD = 329,
     OPTION = 330,
     BASE = 331,
     PEEK = 332,
     POKE = 333,
     INP = 334,
     NULLS = 335,
     POP = 336,
     RANDOMIZE = 337,
     SYS = 338,
     VARLIST = 339,
     PAUSE = 340,
     WIDTH = 341,
     PRESERVE = 342,
     SLEEP = 343,
     RESTORE = 344,
     ABS = 345,
     SGN = 346,
     CLOG = 347,
     EXP = 348,
     LOG = 349,
     SQR = 350,
     PI = 351,
     RND = 352,
     INT = 353,
     FIX = 354,
     FRAC = 355,
     ROUND = 356,
     CINT = 357,
     CSNG = 358,
     CDBL = 359,
     MOD = 360,
     MOD_INT = 361,
     DIV = 362,
     MAX = 363,
     MIN = 364,
     COS = 365,
     SIN = 366,
     ATN = 367,
     ACS = 368,
     ASN = 369,
     TAN = 370,
     COSH = 371,
     SINH = 372,
     TANH = 373,
     ASC = 374,
     LEFT = 375,
     MID = 376,
     RIGHT = 377,
     LEN = 378,
     STR = 379,
     VAL = 380,
     CHR = 381,
     SEG = 382,
     SUBSTR = 383,
     INSTR = 384,
     INKEY = 385,
     AND = 386,
     OR = 387,
     NOT = 388,
     XOR = 389,
     EQV = 390,
     IMP = 391,
     CMP_LE = 392,
     CMP_GE = 393,
     CMP_NE = 394,
     HASH = 395,
     STMT_SEP = 396,
     ADR = 397,
     FRE = 398,
     SPC = 399,
     TAB = 400,
     POS = 401,
     USR = 402,
     LIN = 403,
     TRAP = 404,
     RESUME = 405,
     ERROR = 406,
     RAISE = 407,
     BREAK = 408,
     ERR = 409,
     EL = 410,
     ER = 411,
     DEFSTR = 412,
     DEFINT = 413,
     DEFSNG = 414,
     DEFDBL = 415,
     CHANGE = 416,
     CONVERT = 417,
     UCASE = 418,
     LCASE = 419,
     STRNG = 420,
     TIME = 421,
     TIME_STR = 422,
     CLK = 423,
     HEX = 424,
     OCT = 425,
     BIN = 426,
     HEXSTR = 427,
     OCTSTR = 428,
     BINSTR = 429,
     UBOUND = 430,
     LBOUND = 431,
     LABEL = 432,
     MAT = 433,
     MATPRINT = 434,
     MATINPUT = 435,
     MATREAD = 436,
     MATGET = 437,
     MATPUT = 438,
     MATZER = 439,
     MATNUL = 440,
     MATCON = 441,
     MATIDN = 442,
     MATTRN = 443,
     MATINV = 444,
     MATDET = 445,
     MATADD = 446,
     MATSUB = 447,
     MATMUL = 448,
     MATSCA = 449,
     MATFIL = 450,
     NUM = 451,
     DATE_STR = 452,
     IMAGE = 453,
     ENTER = 454,
     FILES = 455,
     ASSIGN = 456,
     READ_FILE = 457,
     ELSE = 458,
     PRINT_AT = 459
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
#define HOME 321
#define TEXT_MODE 322
#define INVERSE 323
#define NORMAL 324
#define FLASH 325
#define HTAB 326
#define VTAB 327
#define SPEED 328
#define CMD 329
#define OPTION 330
#define BASE 331
#define PEEK 332
#define POKE 333
#define INP 334
#define NULLS 335
#define POP 336
#define RANDOMIZE 337
#define SYS 338
#define VARLIST 339
#define PAUSE 340
#define WIDTH 341
#define PRESERVE 342
#define SLEEP 343
#define RESTORE 344
#define ABS 345
#define SGN 346
#define CLOG 347
#define EXP 348
#define LOG 349
#define SQR 350
#define PI 351
#define RND 352
#define INT 353
#define FIX 354
#define FRAC 355
#define ROUND 356
#define CINT 357
#define CSNG 358
#define CDBL 359
#define MOD 360
#define MOD_INT 361
#define DIV 362
#define MAX 363
#define MIN 364
#define COS 365
#define SIN 366
#define ATN 367
#define ACS 368
#define ASN 369
#define TAN 370
#define COSH 371
#define SINH 372
#define TANH 373
#define ASC 374
#define LEFT 375
#define MID 376
#define RIGHT 377
#define LEN 378
#define STR 379
#define VAL 380
#define CHR 381
#define SEG 382
#define SUBSTR 383
#define INSTR 384
#define INKEY 385
#define AND 386
#define OR 387
#define NOT 388
#define XOR 389
#define EQV 390
#define IMP 391
#define CMP_LE 392
#define CMP_GE 393
#define CMP_NE 394
#define HASH 395
#define STMT_SEP 396
#define ADR 397
#define FRE 398
#define SPC 399
#define TAB 400
#define POS 401
#define USR 402
#define LIN 403
#define TRAP 404
#define RESUME 405
#define ERROR 406
#define RAISE 407
#define BREAK 408
#define ERR 409
#define EL 410
#define ER 411
#define DEFSTR 412
#define DEFINT 413
#define DEFSNG 414
#define DEFDBL 415
#define CHANGE 416
#define CONVERT 417
#define UCASE 418
#define LCASE 419
#define STRNG 420
#define TIME 421
#define TIME_STR 422
#define CLK 423
#define HEX 424
#define OCT 425
#define BIN 426
#define HEXSTR 427
#define OCTSTR 428
#define BINSTR 429
#define UBOUND 430
#define LBOUND 431
#define LABEL 432
#define MAT 433
#define MATPRINT 434
#define MATINPUT 435
#define MATREAD 436
#define MATGET 437
#define MATPUT 438
#define MATZER 439
#define MATNUL 440
#define MATCON 441
#define MATIDN 442
#define MATTRN 443
#define MATINV 444
#define MATDET 445
#define MATADD 446
#define MATSUB 447
#define MATMUL 448
#define MATSCA 449
#define MATFIL 450
#define NUM 451
#define DATE_STR 452
#define IMAGE 453
#define ENTER 454
#define FILES 455
#define ASSIGN 456
#define READ_FILE 457
#define ELSE 458
#define PRINT_AT 459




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
#line 467 "src/parse.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

