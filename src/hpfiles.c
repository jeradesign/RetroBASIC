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

#include "hpfiles.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define HP_RECORD_WORDS 256

typedef struct {
  bool is_string;
  double number;
  char *string;
} hp_item_t;

typedef struct {
  bool assigned;
  bool writable;
  char *name;
  hp_item_t *items;
  int count;
  int capacity;
  int position;       // index of the next item to read or write
} hp_file_t;

static hp_file_t files[HP_MAX_FILES + 1];

static int item_words(const hp_item_t *item)
{
  if (item->is_string)
    return 1 + ((int)strlen(item->string) + 1) / 2;
  return 2;
}

/* the record (from 1) that each item falls in */
static int record_of(const hp_file_t *f, int index)
{
  int record = 1, used = 0;
  for (int i = 0; i <= index && i < f->count; i++) {
    int words = item_words(&f->items[i]);
    if (used + words > HP_RECORD_WORDS) {
      record++;
      used = 0;
    }
    used += words;
  }
  return record;
}

static void forget_items(hp_file_t *f, int from)
{
  for (int i = from; i < f->count; i++)
    if (f->items[i].is_string)
      free(f->items[i].string);
  f->count = from;
}

static void add_item(hp_file_t *f, bool is_string, double number, const char *string)
{
  if (f->count == f->capacity) {
    f->capacity = f->capacity ? f->capacity * 2 : 64;
    f->items = realloc(f->items, sizeof(hp_item_t) * f->capacity);
  }
  hp_item_t *item = &f->items[f->count++];
  item->is_string = is_string;
  item->number = number;
  item->string = is_string ? strdup(string ? string : "") : NULL;
}

static void close_file(hp_file_t *f)
{
  forget_items(f, 0);
  free(f->items);
  free(f->name);
  memset(f, 0, sizeof(*f));
}

int hpfile_assign(int n, const char *name)
{
  if (n < 1 || n > HP_MAX_FILES)
    return 3;
  hp_file_t *f = &files[n];
  close_file(f);

  // HP file names are up to six characters; trailing blanks are not part of them
  char *filename = strdup(name ? name : "");
  size_t len = strlen(filename);
  while (len > 0 && filename[len - 1] == ' ')
    filename[--len] = '\0';

  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    free(filename);
    return 3;
  }
  f->assigned = true;
  f->name = filename;
  f->writable = access(filename, W_OK) == 0;

  char line[4096];
  while (fgets(line, sizeof(line), fp)) {
    size_t l = strlen(line);
    while (l > 0 && (line[l - 1] == '\n' || line[l - 1] == '\r'))
      line[--l] = '\0';
    if (line[0] == '"')
      add_item(f, true, 0, line + 1);
    else if (l > 0)
      add_item(f, false, strtod(line, NULL), NULL);
  }
  fclose(fp);
  return f->writable ? 0 : 1;
}

bool hpfile_is_assigned(int n)
{
  return n >= 1 && n <= HP_MAX_FILES && files[n].assigned;
}

bool hpfile_seek_record(int n, int r)
{
  if (!hpfile_is_assigned(n) || r < 1)
    return false;
  hp_file_t *f = &files[n];
  int last = f->count ? record_of(f, f->count - 1) : 1;
  if (r > last + 1)
    return false;
  int i = 0;
  while (i < f->count && record_of(f, i) < r)
    i++;
  f->position = i;
  return true;
}

bool hpfile_read(int n, bool *is_string, double *number, char **string)
{
  if (!hpfile_is_assigned(n))
    return false;
  hp_file_t *f = &files[n];
  if (f->position >= f->count)
    return false;
  hp_item_t *item = &f->items[f->position++];
  *is_string = item->is_string;
  *number = item->number;
  *string = item->is_string ? strdup(item->string) : NULL;
  return true;
}

bool hpfile_write(int n, bool is_string, double number, const char *string)
{
  if (!hpfile_is_assigned(n) || !files[n].writable)
    return false;
  hp_file_t *f = &files[n];
  forget_items(f, f->position);
  add_item(f, is_string, number, string);
  f->position = f->count;

  FILE *fp = fopen(f->name, "w");
  if (fp == NULL)
    return false;
  for (int i = 0; i < f->count; i++) {
    if (f->items[i].is_string)
      fprintf(fp, "\"%s\n", f->items[i].string);
    else
      fprintf(fp, "%.9g\n", f->items[i].number);
  }
  fclose(fp);
  return true;
}

void hpfile_close_all(void)
{
  for (int n = 1; n <= HP_MAX_FILES; n++)
    close_file(&files[n]);
}
