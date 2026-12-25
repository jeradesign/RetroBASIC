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
     FNEND = 280,
     EXIT = 281,
     FOR = 282,
     GET = 283,
     GOSUB = 284,
     GOTO = 285,
     IF = 286,
     INPUT = 287,
     INPUT_LINE = 288,
     LET = 289,
     LIST = 290,
     LIST_FILE = 291,
     LOAD = 292,
     CHAIN = 293,
     SAVE = 294,
     NEXT = 295,
     NEW = 296,
     OF = 297,
     ON = 298,
     PRINT = 299,
     PUT = 300,
     READ = 301,
     RETURN = 302,
     RUN = 303,
     CONT = 304,
     STEP = 305,
     STOP = 306,
     THEN = 307,
     TO = 308,
     USING = 309,
     WAIT = 310,
     OPEN = 311,
     CLOSE = 312,
     STATUS = 313,
     PRINT_FILE = 314,
     INPUT_FILE = 315,
     GET_FILE = 316,
     PUT_FILE = 317,
     _EOF = 318,
     CALL = 319,
     BEEP = 320,
     CLS = 321,
     HOME = 322,
     TEXT_MODE = 323,
     INVERSE = 324,
     NORMAL = 325,
     FLASH = 326,
     HTAB = 327,
     VTAB = 328,
     SPEED = 329,
     CMD = 330,
     OPTION = 331,
     BASE = 332,
     PEEK = 333,
     POKE = 334,
     INP = 335,
     NULLS = 336,
     POP = 337,
     RANDOMIZE = 338,
     SYS = 339,
     VARLIST = 340,
     PAUSE = 341,
     WIDTH = 342,
     PRESERVE = 343,
     SLEEP = 344,
     RESTORE = 345,
     ABS = 346,
     SGN = 347,
     CLOG = 348,
     EXP = 349,
     LOG = 350,
     SQR = 351,
     PI = 352,
     RND = 353,
     INT = 354,
     FIX = 355,
     FRAC = 356,
     ROUND = 357,
     CINT = 358,
     CSNG = 359,
     CDBL = 360,
     MOD = 361,
     MOD_INT = 362,
     DIV = 363,
     MAX = 364,
     MIN = 365,
     COS = 366,
     SIN = 367,
     ATN = 368,
     ACS = 369,
     ASN = 370,
     TAN = 371,
     COSH = 372,
     SINH = 373,
     TANH = 374,
     ASC = 375,
     LEFT = 376,
     MID = 377,
     RIGHT = 378,
     LEN = 379,
     STR = 380,
     VAL = 381,
     CHR = 382,
     SEG = 383,
     SUBSTR = 384,
     INSTR = 385,
     INKEY = 386,
     AND = 387,
     OR = 388,
     NOT = 389,
     XOR = 390,
     EQV = 391,
     IMP = 392,
     CMP_LE = 393,
     CMP_GE = 394,
     CMP_NE = 395,
     HASH = 396,
     STMT_SEP = 397,
     ADR = 398,
     FRE = 399,
     SPC = 400,
     TAB = 401,
     POS = 402,
     USR = 403,
     LIN = 404,
     TRAP = 405,
     RESUME = 406,
     ERROR = 407,
     RAISE = 408,
     BREAK = 409,
     ERR = 410,
     EL = 411,
     ER = 412,
     DEFSTR = 413,
     DEFINT = 414,
     DEFSNG = 415,
     DEFDBL = 416,
     CHANGE = 417,
     CONVERT = 418,
     UCASE = 419,
     LCASE = 420,
     STRNG = 421,
     TIME = 422,
     TIME_STR = 423,
     CLK = 424,
     TIM = 425,
     HEX = 426,
     OCT = 427,
     BIN = 428,
     HEXSTR = 429,
     OCTSTR = 430,
     BINSTR = 431,
     UBOUND = 432,
     LBOUND = 433,
     LABEL = 434,
     MAT = 435,
     MATPRINT = 436,
     MATINPUT = 437,
     MATREAD = 438,
     MATGET = 439,
     MATPUT = 440,
     MATZER = 441,
     MATNUL = 442,
     MATCON = 443,
     MATIDN = 444,
     MATTRN = 445,
     MATINV = 446,
     MATDET = 447,
     MATADD = 448,
     MATSUB = 449,
     MATMUL = 450,
     MATSCA = 451,
     MATFIL = 452,
     NUM = 453,
     DATE_STR = 454,
     IMAGE = 455,
     ENTER = 456,
     FILES = 457,
     ASSIGN = 458,
     READ_FILE = 459,
     ELSE = 460,
     PRINT_AT = 461,
     COT = 462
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
#define FNEND 280
#define EXIT 281
#define FOR 282
#define GET 283
#define GOSUB 284
#define GOTO 285
#define IF 286
#define INPUT 287
#define INPUT_LINE 288
#define LET 289
#define LIST 290
#define LIST_FILE 291
#define LOAD 292
#define CHAIN 293
#define SAVE 294
#define NEXT 295
#define NEW 296
#define OF 297
#define ON 298
#define PRINT 299
#define PUT 300
#define READ 301
#define RETURN 302
#define RUN 303
#define CONT 304
#define STEP 305
#define STOP 306
#define THEN 307
#define TO 308
#define USING 309
#define WAIT 310
#define OPEN 311
#define CLOSE 312
#define STATUS 313
#define PRINT_FILE 314
#define INPUT_FILE 315
#define GET_FILE 316
#define PUT_FILE 317
#define _EOF 318
#define CALL 319
#define BEEP 320
#define CLS 321
#define HOME 322
#define TEXT_MODE 323
#define INVERSE 324
#define NORMAL 325
#define FLASH 326
#define HTAB 327
#define VTAB 328
#define SPEED 329
#define CMD 330
#define OPTION 331
#define BASE 332
#define PEEK 333
#define POKE 334
#define INP 335
#define NULLS 336
#define POP 337
#define RANDOMIZE 338
#define SYS 339
#define VARLIST 340
#define PAUSE 341
#define WIDTH 342
#define PRESERVE 343
#define SLEEP 344
#define RESTORE 345
#define ABS 346
#define SGN 347
#define CLOG 348
#define EXP 349
#define LOG 350
#define SQR 351
#define PI 352
#define RND 353
#define INT 354
#define FIX 355
#define FRAC 356
#define ROUND 357
#define CINT 358
#define CSNG 359
#define CDBL 360
#define MOD 361
#define MOD_INT 362
#define DIV 363
#define MAX 364
#define MIN 365
#define COS 366
#define SIN 367
#define ATN 368
#define ACS 369
#define ASN 370
#define TAN 371
#define COSH 372
#define SINH 373
#define TANH 374
#define ASC 375
#define LEFT 376
#define MID 377
#define RIGHT 378
#define LEN 379
#define STR 380
#define VAL 381
#define CHR 382
#define SEG 383
#define SUBSTR 384
#define INSTR 385
#define INKEY 386
#define AND 387
#define OR 388
#define NOT 389
#define XOR 390
#define EQV 391
#define IMP 392
#define CMP_LE 393
#define CMP_GE 394
#define CMP_NE 395
#define HASH 396
#define STMT_SEP 397
#define ADR 398
#define FRE 399
#define SPC 400
#define TAB 401
#define POS 402
#define USR 403
#define LIN 404
#define TRAP 405
#define RESUME 406
#define ERROR 407
#define RAISE 408
#define BREAK 409
#define ERR 410
#define EL 411
#define ER 412
#define DEFSTR 413
#define DEFINT 414
#define DEFSNG 415
#define DEFDBL 416
#define CHANGE 417
#define CONVERT 418
#define UCASE 419
#define LCASE 420
#define STRNG 421
#define TIME 422
#define TIME_STR 423
#define CLK 424
#define TIM 425
#define HEX 426
#define OCT 427
#define BIN 428
#define HEXSTR 429
#define OCTSTR 430
#define BINSTR 431
#define UBOUND 432
#define LBOUND 433
#define LABEL 434
#define MAT 435
#define MATPRINT 436
#define MATINPUT 437
#define MATREAD 438
#define MATGET 439
#define MATPUT 440
#define MATZER 441
#define MATNUL 442
#define MATCON 443
#define MATIDN 444
#define MATTRN 445
#define MATINV 446
#define MATDET 447
#define MATADD 448
#define MATSUB 449
#define MATMUL 450
#define MATSCA 451
#define MATFIL 452
#define NUM 453
#define DATE_STR 454
#define IMAGE 455
#define ENTER 456
#define FILES 457
#define ASSIGN 458
#define READ_FILE 459
#define ELSE 460
#define PRINT_AT 461
#define COT 462




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 168 "src/parse.y"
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
#line 473 "src/parse.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

