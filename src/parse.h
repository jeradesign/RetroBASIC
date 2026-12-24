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
     POP = 325,
     RANDOMIZE = 326,
     SYS = 327,
     VARLIST = 328,
     PAUSE = 329,
     PRESERVE = 330,
     SLEEP = 331,
     RESTORE = 332,
     ABS = 333,
     SGN = 334,
     CLOG = 335,
     EXP = 336,
     LOG = 337,
     SQR = 338,
     PI = 339,
     RND = 340,
     INT = 341,
     FIX = 342,
     FRAC = 343,
     ROUND = 344,
     CINT = 345,
     CSNG = 346,
     CDBL = 347,
     MOD = 348,
     MOD_INT = 349,
     DIV = 350,
     MAX = 351,
     MIN = 352,
     COS = 353,
     SIN = 354,
     ATN = 355,
     ACS = 356,
     ASN = 357,
     TAN = 358,
     COSH = 359,
     SINH = 360,
     TANH = 361,
     ASC = 362,
     LEFT = 363,
     MID = 364,
     RIGHT = 365,
     LEN = 366,
     STR = 367,
     VAL = 368,
     CHR = 369,
     SEG = 370,
     SUBSTR = 371,
     INSTR = 372,
     INKEY = 373,
     AND = 374,
     OR = 375,
     NOT = 376,
     XOR = 377,
     EQV = 378,
     IMP = 379,
     CMP_LE = 380,
     CMP_GE = 381,
     CMP_NE = 382,
     HASH = 383,
     STMT_SEP = 384,
     ADR = 385,
     FRE = 386,
     SPC = 387,
     TAB = 388,
     POS = 389,
     USR = 390,
     LIN = 391,
     TRAP = 392,
     RESUME = 393,
     ERROR = 394,
     RAISE = 395,
     BREAK = 396,
     ERR = 397,
     EL = 398,
     ER = 399,
     DEFSTR = 400,
     DEFINT = 401,
     DEFSNG = 402,
     DEFDBL = 403,
     CHANGE = 404,
     CONVERT = 405,
     UCASE = 406,
     LCASE = 407,
     STRNG = 408,
     TIME = 409,
     TIME_STR = 410,
     CLK = 411,
     TIM = 412,
     HEX = 413,
     OCT = 414,
     BIN = 415,
     HEXSTR = 416,
     OCTSTR = 417,
     BINSTR = 418,
     UBOUND = 419,
     LBOUND = 420,
     LABEL = 421,
     MAT = 422,
     MATPRINT = 423,
     MATINPUT = 424,
     MATREAD = 425,
     MATGET = 426,
     MATPUT = 427,
     MATZER = 428,
     MATNUL = 429,
     MATCON = 430,
     MATIDN = 431,
     MATTRN = 432,
     MATINV = 433,
     MATDET = 434,
     MATADD = 435,
     MATSUB = 436,
     MATMUL = 437,
     MATSCA = 438,
     MATFIL = 439,
     NUM = 440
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
#define POP 325
#define RANDOMIZE 326
#define SYS 327
#define VARLIST 328
#define PAUSE 329
#define PRESERVE 330
#define SLEEP 331
#define RESTORE 332
#define ABS 333
#define SGN 334
#define CLOG 335
#define EXP 336
#define LOG 337
#define SQR 338
#define PI 339
#define RND 340
#define INT 341
#define FIX 342
#define FRAC 343
#define ROUND 344
#define CINT 345
#define CSNG 346
#define CDBL 347
#define MOD 348
#define MOD_INT 349
#define DIV 350
#define MAX 351
#define MIN 352
#define COS 353
#define SIN 354
#define ATN 355
#define ACS 356
#define ASN 357
#define TAN 358
#define COSH 359
#define SINH 360
#define TANH 361
#define ASC 362
#define LEFT 363
#define MID 364
#define RIGHT 365
#define LEN 366
#define STR 367
#define VAL 368
#define CHR 369
#define SEG 370
#define SUBSTR 371
#define INSTR 372
#define INKEY 373
#define AND 374
#define OR 375
#define NOT 376
#define XOR 377
#define EQV 378
#define IMP 379
#define CMP_LE 380
#define CMP_GE 381
#define CMP_NE 382
#define HASH 383
#define STMT_SEP 384
#define ADR 385
#define FRE 386
#define SPC 387
#define TAB 388
#define POS 389
#define USR 390
#define LIN 391
#define TRAP 392
#define RESUME 393
#define ERROR 394
#define RAISE 395
#define BREAK 396
#define ERR 397
#define EL 398
#define ER 399
#define DEFSTR 400
#define DEFINT 401
#define DEFSNG 402
#define DEFDBL 403
#define CHANGE 404
#define CONVERT 405
#define UCASE 406
#define LCASE 407
#define STRNG 408
#define TIME 409
#define TIME_STR 410
#define CLK 411
#define TIM 412
#define HEX 413
#define OCT 414
#define BIN 415
#define HEXSTR 416
#define OCTSTR 417
#define BINSTR 418
#define UBOUND 419
#define LBOUND 420
#define LABEL 421
#define MAT 422
#define MATPRINT 423
#define MATINPUT 424
#define MATREAD 425
#define MATGET 426
#define MATPUT 427
#define MATZER 428
#define MATNUL 429
#define MATCON 430
#define MATIDN 431
#define MATTRN 432
#define MATINV 433
#define MATDET 434
#define MATADD 435
#define MATSUB 436
#define MATMUL 437
#define MATSCA 438
#define MATFIL 439
#define NUM 440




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
#line 429 "src/parse.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

