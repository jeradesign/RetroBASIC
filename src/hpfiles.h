/* HP Time-Shared BASIC files for RetroBASIC
 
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

#ifndef HPFILES_H
#define HPFILES_H

#include <stdbool.h>

/**
 * @file hpfiles.h
 * @brief HP Time-Shared BASIC data files: FILES, ASSIGN, READ # and PRINT #.
 *
 * An HP file is a series of records of 256 words. A number takes 2 words
 * and a string 1 word plus one for every 2 characters; an item that does
 * not fit in what is left of a record starts the next one. READ #n,r and
 * PRINT #n,r move to the start of record r.
 *
 * Here a file is a text file with one item to a line: a string is
 * written with a leading double quote, a number as it is. The records
 * are worked out from the sizes of the items, so they need not be stored.
 * The file must already exist (HP made files with the OPEN command); an
 * empty file is an empty HP file. Each PRINT # writes the file out again.
 */

#define HP_MAX_FILES 16

/** ASSIGN name to file number n (1 to 16). Returns HP's return code: 0 if
    the file can be read and written, 1 if it can only be read, 3 if it
    does not exist. */
int hpfile_assign(int n, const char *name);

/** true if file number n has been ASSIGNed */
bool hpfile_is_assigned(int n);

/** move file n to the start of record r. Returns false if r is out of range */
bool hpfile_seek_record(int n, int r);

/** read the next item of file n. Returns false at the end of the file */
bool hpfile_read(int n, bool *is_string, double *number, char **string);

/** write an item to file n at its current place, which becomes the end of
    the file. Returns false if the file cannot be written */
bool hpfile_write(int n, bool is_string, double number, const char *string);

/** forget all ASSIGNments, as when a program is run again */
void hpfile_close_all(void);

#endif /* HPFILES_H */
