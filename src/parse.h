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
     WIDTH = 332,
     PRESERVE = 333,
     SLEEP = 334,
     RESTORE = 335,
     ABS = 336,
     SGN = 337,
     CLOG = 338,
     EXP = 339,
     LOG = 340,
     SQR = 341,
     PI = 342,
     RND = 343,
     INT = 344,
     FIX = 345,
     FRAC = 346,
     ROUND = 347,
     CINT = 348,
     CSNG = 349,
     CDBL = 350,
     MOD = 351,
     MOD_INT = 352,
     DIV = 353,
     MAX = 354,
     MIN = 355,
     COS = 356,
     SIN = 357,
     ATN = 358,
     ACS = 359,
     ASN = 360,
     TAN = 361,
     COSH = 362,
     SINH = 363,
     TANH = 364,
     ASC = 365,
     LEFT = 366,
     MID = 367,
     RIGHT = 368,
     LEN = 369,
     STR = 370,
     VAL = 371,
     CHR = 372,
     SEG = 373,
     SUBSTR = 374,
     INSTR = 375,
     INKEY = 376,
     AND = 377,
     OR = 378,
     NOT = 379,
     XOR = 380,
     EQV = 381,
     IMP = 382,
     CMP_LE = 383,
     CMP_GE = 384,
     CMP_NE = 385,
     HASH = 386,
     STMT_SEP = 387,
     ADR = 388,
     FRE = 389,
     SPC = 390,
     TAB = 391,
     POS = 392,
     USR = 393,
     LIN = 394,
     TRAP = 395,
     RESUME = 396,
     ERROR = 397,
     RAISE = 398,
     BREAK = 399,
     ERR = 400,
     EL = 401,
     ER = 402,
     DEFSTR = 403,
     DEFINT = 404,
     DEFSNG = 405,
     DEFDBL = 406,
     CHANGE = 407,
     CONVERT = 408,
     UCASE = 409,
     LCASE = 410,
     STRNG = 411,
     TIME = 412,
     TIME_STR = 413,
     CLK = 414,
     HEX = 415,
     OCT = 416,
     BIN = 417,
     HEXSTR = 418,
     OCTSTR = 419,
     BINSTR = 420,
     UBOUND = 421,
     LBOUND = 422,
     LABEL = 423,
     MAT = 424,
     MATPRINT = 425,
     MATINPUT = 426,
     MATREAD = 427,
     MATGET = 428,
     MATPUT = 429,
     MATZER = 430,
     MATNUL = 431,
     MATCON = 432,
     MATIDN = 433,
     MATTRN = 434,
     MATINV = 435,
     MATDET = 436,
     MATADD = 437,
     MATSUB = 438,
     MATMUL = 439,
     MATSCA = 440,
     MATFIL = 441,
     NUM = 442,
     DATE_STR = 443,
     IMAGE = 444,
     ENTER = 445,
     FILES = 446,
     ASSIGN = 447,
     READ_FILE = 448,
     ELSE = 449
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
#define WIDTH 332
#define PRESERVE 333
#define SLEEP 334
#define RESTORE 335
#define ABS 336
#define SGN 337
#define CLOG 338
#define EXP 339
#define LOG 340
#define SQR 341
#define PI 342
#define RND 343
#define INT 344
#define FIX 345
#define FRAC 346
#define ROUND 347
#define CINT 348
#define CSNG 349
#define CDBL 350
#define MOD 351
#define MOD_INT 352
#define DIV 353
#define MAX 354
#define MIN 355
#define COS 356
#define SIN 357
#define ATN 358
#define ACS 359
#define ASN 360
#define TAN 361
#define COSH 362
#define SINH 363
#define TANH 364
#define ASC 365
#define LEFT 366
#define MID 367
#define RIGHT 368
#define LEN 369
#define STR 370
#define VAL 371
#define CHR 372
#define SEG 373
#define SUBSTR 374
#define INSTR 375
#define INKEY 376
#define AND 377
#define OR 378
#define NOT 379
#define XOR 380
#define EQV 381
#define IMP 382
#define CMP_LE 383
#define CMP_GE 384
#define CMP_NE 385
#define HASH 386
#define STMT_SEP 387
#define ADR 388
#define FRE 389
#define SPC 390
#define TAB 391
#define POS 392
#define USR 393
#define LIN 394
#define TRAP 395
#define RESUME 396
#define ERROR 397
#define RAISE 398
#define BREAK 399
#define ERR 400
#define EL 401
#define ER 402
#define DEFSTR 403
#define DEFINT 404
#define DEFSNG 405
#define DEFDBL 406
#define CHANGE 407
#define CONVERT 408
#define UCASE 409
#define LCASE 410
#define STRNG 411
#define TIME 412
#define TIME_STR 413
#define CLK 414
#define HEX 415
#define OCT 416
#define BIN 417
#define HEXSTR 418
#define OCTSTR 419
#define BINSTR 420
#define UBOUND 421
#define LBOUND 422
#define LABEL 423
#define MAT 424
#define MATPRINT 425
#define MATINPUT 426
#define MATREAD 427
#define MATGET 428
#define MATPUT 429
#define MATZER 430
#define MATNUL 431
#define MATCON 432
#define MATIDN 433
#define MATTRN 434
#define MATINV 435
#define MATDET 436
#define MATADD 437
#define MATSUB 438
#define MATMUL 439
#define MATSCA 440
#define MATFIL 441
#define NUM 442
#define DATE_STR 443
#define IMAGE 444
#define ENTER 445
#define FILES 446
#define ASSIGN 447
#define READ_FILE 448
#define ELSE 449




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
#line 447 "src/parse.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

