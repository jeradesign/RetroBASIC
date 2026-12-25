/* Format specification handling for RetroBASIC
 Copyright (C) 2024 Maury Markowitz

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
 * @file format.c
 * @author Maury Markowitz
 * @date 5 April 2024
 * @brief Implementation of BASIC format specification parsing and application
 *
 * This file implements the core formatting engine for RetroBASIC, supporting PRINT USING
 * and USING$ functions across multiple BASIC dialects. It includes:
 *
 * - Dialect detection (HP, MS-BASIC-80, QBasic) based on format characteristics
 * - Parsing of format strings into structured format_spec_t arrays
 * - Application of format specifications to numeric and string values
 * - Dynamic buffer management for output string generation
 * - Support for all standard BASIC format codes and modifiers
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "format.h"

/**
 * @defgroup FormatHelpers Format Parsing Helper Functions
 * @{
 */

/* Helper functions for parsing */
static int parse_integer(const char *str, int *pos);
static int parse_repetition_factor(const char *str, int *pos);
static format_spec_t parse_spec_from_char(char c, const char *str, int *pos, format_dialect_t dialect);
static int is_format_terminator(char c);

/* HP format parsing helpers */
static format_string_t* parse_hp_format(const char *format_str);
/**
 * @brief Parse HP numeric specification: [rep]D[.D][E][S]
 * Examples: "D", "5D", "5D.2D", "S4D", "5D.2DE"
 * @param str Format string
 * @param pos Current position (updated on return)
 * @return Parsed format_spec_t (SPEC_TYPE_INTEGER, FIXED, or FLOAT)
 */
static format_spec_t parse_hp_numeric_spec(const char *str, int *pos);
/**
 * @brief Parse HP string specification: [rep]A or [rep]X
 * Examples: "A", "5A", "10X"
 * @param str Format string
 * @param pos Current position (updated on return)
 * @return Parsed format_spec_t (SPEC_TYPE_STRING or SPACING)
 */
static format_spec_t parse_hp_string_spec(const char *str, int *pos);

/* MS-BASIC-80 format parsing helpers */
/**
 * @brief Parse MS-BASIC-80 format string (placeholder - TODO)
 * @param format_str Format string
 * @return Parsed format_string_t structure
 */
static format_string_t* parse_msbasic80_format(const char *format_str);
static int is_ms_using_format(const char *format_str);
static char* ms_using_apply(const char *text, const format_value_t *values, int num_values);

/* QBasic format parsing helpers */
/**
 * @brief Parse QBasic format string (placeholder - TODO)
 * @param format_str Format string
 * @return Parsed format_string_t structure
 */
static format_string_t* parse_qbasic_format(const char *format_str);

/* Value formatting helpers */
/**
 * @brief Format a string value according to string format specification
 * @param spec Format specification (SPEC_TYPE_STRING)
 * @param value String value to format
 * @return Malloc'd formatted string (caller must free)
 */
static char* format_string_value(const format_spec_t *spec, const char *value);
/**
 * @brief Format an integer value according to integer format specification
 * @param spec Format specification (SPEC_TYPE_INTEGER)
 * @param value Numeric value to format as integer
 * @return Malloc'd formatted string (caller must free)
 */
static char* format_integer_value(const format_spec_t *spec, double value);
/**
 * @brief Format a fixed-point value according to fixed format specification
 * @param spec Format specification (SPEC_TYPE_FIXED)
 * @param value Numeric value to format with fixed decimals
 * @return Malloc'd formatted string (caller must free)
 */
static char* format_fixed_value(const format_spec_t *spec, double value);
/**
 * @brief Format a floating-point value according to float format specification
 * @param spec Format specification (SPEC_TYPE_FLOAT)
 * @param value Numeric value to format as exponential
 * @return Malloc'd formatted string (caller must free)
 */
static char* format_float_value(const format_spec_t *spec, double value);

/** @} */

/* Utility macros */
#define ALLOC_SPECS(n) ((format_spec_t*)malloc(sizeof(format_spec_t) * (n)))
#define REALLOC_SPECS(p, n) ((format_spec_t*)realloc((p), sizeof(format_spec_t) * (n)))

/* ============================================================================
 * Public API Functions
 * ========================================================================== */

/**
 * Detect BASIC dialect from format string characteristics.
 *
 * Examines the format string for dialect-specific markers:
 * - HP: D, A, S modifiers for numeric/string specs
 * - QBasic: !, &, ^, **, $$, *** operators or backslash strings
 * - MS-BASIC-80: Default if no specific markers found
 *
 * @param format_str The format string to analyze
 * @return Detected format_dialect_t value
 */
format_dialect_t format_detect_dialect(const char *format_str)
{
    if (!format_str || *format_str == '\0')
        return DIALECT_MSBASIC80;
    
    /* Look for HP-specific indicators */
    for (int i = 0; format_str[i] != '\0'; i++) {
        /* HP uses S for sign positioning (not + or -) */
        if (format_str[i] == 'S' && (i == 0 || !isdigit(format_str[i-1])))
            return DIALECT_HP;
        
        /* HP uses D for digit placeholder (not #) */
        if (format_str[i] == 'D' && (i == 0 || isdigit(format_str[i-1]) || format_str[i-1] == ','))
            return DIALECT_HP;
        
        /* HP uses A for character (not provided in MS/QBasic) */
        if (format_str[i] == 'A')
            return DIALECT_HP;

        /* HP replicates a group with n(...) */
        if (format_str[i] == '(' && i > 0 && isdigit(format_str[i-1]))
            return DIALECT_HP;
        
        /* QBasic-specific: ^ for exponential (not E or D) */
        if (format_str[i] == '^')
            return DIALECT_QBASIC;
        
        /* QBasic-specific: ! for first char, & for variable string */
        if (format_str[i] == '!' || format_str[i] == '&')
            return DIALECT_QBASIC;
        
        /* QBasic-specific: ** or $$ decorators */
        if (format_str[i] == '*' && i + 1 < strlen(format_str) && format_str[i+1] == '*')
            return DIALECT_QBASIC;
        
        if (format_str[i] == '$' && i + 1 < strlen(format_str) && format_str[i+1] == '$')
            return DIALECT_QBASIC;
        
        /* Backslash string format is QBasic */
        if (format_str[i] == '\\')
            return DIALECT_QBASIC;
        
        /* Plus/minus at start: check if it's HP carriage control (followed by comma)
         * or MS-BASIC-80 sign indicator (followed by # or 0) */
        if (i == 0 && (format_str[i] == '+' || format_str[i] == '-')) {
            if (i + 1 < strlen(format_str)) {
                char next_char = format_str[i + 1];
                /* If followed by comma, it's HP carriage control */
                if (next_char == ',')
                    return DIALECT_HP;
                /* If followed by digit placeholder or dollar, it's MS-BASIC-80 */
                if (next_char == '#' || next_char == '0' || next_char == '$' || isdigit(next_char))
                    return DIALECT_MSBASIC80;
                /* Otherwise ambiguous, but default to MS-BASIC-80 */
            }
        }
    }
    
    /* Default to MS-BASIC-80 */
    return DIALECT_MSBASIC80;
}

/**
 * Parse a format string into a format_string_t structure.
 *
 * Automatically detects the BASIC dialect from the format string characteristics
 * and dispatches to the appropriate dialect-specific parser. The returned structure
 * contains an array of format_spec_t entries that can be applied to values.
 *
 * @param format_str The format string to parse (e.g., "5D.2D" for HP)
 * @param dialect_hint DIALECT_HP to parse as an HP IMAGE; any other value lets the
 *                     format string decide
 * @return Allocated format_string_t structure on success, NULL on parse error
 */
format_string_t* format_parse(const char *format_str, format_dialect_t dialect_hint)
{
    if (!format_str) {
        fprintf(stderr, "format_parse: NULL format string\n");
        return NULL;
    }
    
    /* Microsoft-style images (#, !, &, \\ fields mixed with literal text);
     * an HP IMAGE line is never one, though it may start with # */
    if (dialect_hint != DIALECT_HP && is_ms_using_format(format_str)) {
        format_string_t *fmt = (format_string_t*)calloc(1, sizeof(format_string_t));
        if (!fmt) return NULL;
        fmt->dialect = DIALECT_MSBASIC80;
        fmt->ms_text = strdup(format_str);
        if (!fmt->ms_text) {
            free(fmt);
            return NULL;
        }
        return fmt;
    }
    
    /* An HP hint (the format came from an IMAGE line) is kept; otherwise the
     * dialect is detected from the format string */
    format_dialect_t dialect = dialect_hint == DIALECT_HP ? DIALECT_HP : format_detect_dialect(format_str);
    
    switch (dialect) {
        case DIALECT_HP:
            return parse_hp_format(format_str);
        case DIALECT_MSBASIC80:
            return parse_msbasic80_format(format_str);
        case DIALECT_QBASIC:
            return parse_qbasic_format(format_str);
        default:
            return parse_msbasic80_format(format_str);
    }
}

/**
 * Create a single format_value_t from a numeric value.
 *
 * Convenience function for building format_value_t arrays to pass to
 * format_apply_values(). Sets the type field to 0 (numeric) and stores
 * the double precision floating point value.
 *
 * @param num The numeric value to store (double precision)
 * @return format_value_t with numeric type and value set
 */
format_value_t format_value_numeric(double num)
{
    format_value_t v;
    v.type = 0;  /* numeric */
    v.value.numeric = num;
    return v;
}

/**
 * Create a single format_value_t from a string value.
 *
 * Convenience function for building format_value_t arrays to pass to
 * format_apply_values(). Sets the type field to 1 (string) and stores
 * a pointer to the string value. The string is referenced, not copied.
 *
 * @param str The string value to reference (pointer not copied)
 * @return format_value_t with string type and value set
 */
format_value_t format_value_string(const char *str)
{
    format_value_t v;
    v.type = 1;  /* string */
    v.value.string = (char*)str;
    return v;
}

/**
 * Free a parsed format string structure and all allocated memory.
 *
 * Safely deallocates a format_string_t and all nested allocations, including
 * the specs array, literal strings within specs, and group tracking arrays.
 * Safe to call with NULL pointer.
 *
 * @param fmt Format string structure to free
 */
void format_free(format_string_t *fmt)
{
    if (!fmt) return;
    
    if (fmt->specs) {
        for (int i = 0; i < fmt->num_specs; i++) {
            if (fmt->specs[i].type == SPEC_TYPE_LITERAL && fmt->specs[i].detail.literal.text) {
                free(fmt->specs[i].detail.literal.text);
            }
        }
        free(fmt->specs);
    }
    
    if (fmt->group_starts) free(fmt->group_starts);
    if (fmt->group_sizes) free(fmt->group_sizes);
    if (fmt->ms_text) free(fmt->ms_text);
    
    free(fmt);
}

/**
 * Apply format specifications to a list of values, producing formatted output.
 *
 * Iterates through format specifications in the parsed format string and applies
 * each specification to the corresponding value. Handles format cycling (if more
 * values than specs, wraps back to the beginning of the spec list). Manages
 * dynamic buffer allocation and reallocation as output grows.
 *
 * The returned string is malloc'd and must be freed by the caller.
 *
 * @param fmt   Parsed format string structure
 * @param values Array of format_value_t values to format
 * @param num_values Number of values in the array
 * @return Malloc'd output string containing formatted result (caller must free),
 *         or NULL on error (invalid parameters or memory allocation failure)
 */
char* format_apply_values(const format_string_t *fmt,
                         const format_value_t *values,
                         int num_values)
{
    /* an image of literals alone needs no values */
    if (!fmt || num_values < 0 || (num_values > 0 && !values)) {
        return NULL;
    }
    
    if (fmt->ms_text)
        return ms_using_apply(fmt->ms_text, values, num_values);
    
    /* Allocate output buffer - will be reallocated as needed */
    size_t output_size = 1024;
    char *output = (char*)malloc(output_size);
    if (!output) return NULL;
    
    size_t output_pos = 0;
    int spec_idx = 0;
    int value_idx = 0;
    
    /* Process all specs, cycling through values as needed */
    while (spec_idx < fmt->num_specs) {
        format_spec_t *spec = &fmt->specs[spec_idx];
        char *formatted = NULL;
        size_t formatted_len = 0;

        /* the output ends at the first field left without a value */
        if (num_values > 0 && value_idx >= num_values &&
            (spec->type == SPEC_TYPE_STRING || spec->type == SPEC_TYPE_INTEGER ||
             spec->type == SPEC_TYPE_FIXED || spec->type == SPEC_TYPE_FLOAT))
            break;
        
        
        switch (spec->type) {
            case SPEC_TYPE_LITERAL:
                formatted = spec->detail.literal.text;
                formatted_len = spec->detail.literal.length;
                break;
            
            case SPEC_TYPE_STRING:
                if (value_idx < num_values && values[value_idx].type == 1) {
                    formatted = format_string_value(spec, values[value_idx].value.string);
                    formatted_len = formatted ? strlen(formatted) : 0;
                    value_idx++;
                }
                break;
            
            case SPEC_TYPE_INTEGER:
            case SPEC_TYPE_FIXED:
            case SPEC_TYPE_FLOAT:
                if (value_idx < num_values && values[value_idx].type == 0) {
                    if (spec->type == SPEC_TYPE_INTEGER) {
                        formatted = format_integer_value(spec, values[value_idx].value.numeric);
                    } else if (spec->type == SPEC_TYPE_FIXED) {
                        formatted = format_fixed_value(spec, values[value_idx].value.numeric);
                    } else {
                        formatted = format_float_value(spec, values[value_idx].value.numeric);
                    }
                    formatted_len = formatted ? strlen(formatted) : 0;
                    value_idx++;
                }
                break;
            
            case SPEC_TYPE_SPACING:
                /* Add spacing to output */
                for (int i = 0; i < spec->detail.spacing.count; i++) {
                    formatted_len++;
                }
                break;
            
            case SPEC_TYPE_SEPARATOR:
                /* Commas are typically not output in formatted specs */
                break;
        }
        
        /* Append to output buffer */
        if (formatted_len > 0) {
            /* Resize buffer if needed */
            while (output_pos + formatted_len >= output_size) {
                output_size *= 2;
                char *new_output = (char*)realloc(output, output_size);
                if (!new_output) {
                    free(output);
                    return NULL;
                }
                output = new_output;
            }
            
            if (spec->type == SPEC_TYPE_SPACING) {
                /* Add spaces */
                for (int i = 0; i < spec->detail.spacing.count; i++) {
                    output[output_pos++] = ' ';
                }
            } else if (formatted) {
                memcpy(&output[output_pos], formatted, formatted_len);
                output_pos += formatted_len;
            }
        }
        
        /* Free formatted string if it wasn't a literal or spacing */
        if (formatted && spec->type != SPEC_TYPE_LITERAL && spec->type != SPEC_TYPE_SPACING) {
            free(formatted);
        }
        
        spec_idx++;
        
        /* Cycle back to beginning if we've consumed all specs but have more values */
        if (spec_idx >= fmt->num_specs && value_idx < num_values) {
            spec_idx = 0;
        }
    }
    
    /* Null-terminate output */
    if (output_pos >= output_size) {
        output_size++;
        char *new_output = (char*)realloc(output, output_size);
        if (!new_output) {
            free(output);
            return NULL;
        }
        output = new_output;
    }
    output[output_pos] = '\0';
    
    return output;
}

/* ============================================================================
 * FORMAT PARSING IMPLEMENTATIONS
 * ========================================================================== */

/**
 * Parse HP TimeShare BASIC IMAGE format string.
 *
 * Supports the complete HP IMAGE format specification including:
 * - Carriage control modifiers: +, (suppress LF), -, (suppress CR), #, (suppress both)
 * - Numeric specs: [S]nD[.mD][E][S] for integer, fixed, and floating formats
 * - String specs: nA for character fields, nX for spacing
 * - Literals: quoted strings in double quotes
 * - Separators: commas for format grouping
 * - Line breaks: forward slash (/) for CR/LF
 *
 * @param format_str The HP IMAGE format string to parse
 * @return Allocated format_string_t structure, or NULL on parse error
 */
static format_string_t* parse_hp_format_body(const char *format_str);

/**
 * Expand HP replicated groups: n(...) becomes n copies of its contents,
 * separated by commas, so "3(4X,DD)" reads as "4X,DD,4X,DD,4X,DD".
 * Nested groups are expanded from the inside out. Quoted literals are
 * left alone.
 *
 * @param str The HP IMAGE format string
 * @return Malloc'd expanded string (caller must free), or NULL if out of memory
 */
static char* expand_hp_groups(const char *str)
{
    char *s = strdup(str);
    if (!s) return NULL;

    for (;;) {
        /* find an innermost "(" outside quotes */
        int in_quote = 0, open = -1, close = -1;
        for (int i = 0; s[i]; i++) {
            if (s[i] == '"') in_quote = !in_quote;
            else if (!in_quote && s[i] == '(') open = i;
            else if (!in_quote && s[i] == ')' && open >= 0) { close = i; break; }
        }
        if (open < 0 || close < 0) return s;

        /* its replicator is the run of digits just before it, 1 if none */
        int start = open, count = 0, scale = 1;
        while (start > 0 && isdigit((unsigned char)s[start - 1])) {
            start--;
            count += (s[start] - '0') * scale;
            scale *= 10;
        }
        if (start == open) count = 1;

        size_t body_len = close - open - 1;
        size_t new_len = strlen(s) - (close + 1 - start) + (count > 0 ? count * (body_len + 1) - 1 : 0);
        char *t = (char*)malloc(new_len + 1);
        if (!t) { free(s); return NULL; }
        size_t p = 0;
        memcpy(t, s, start); p = start;
        for (int k = 0; k < count; k++) {
            if (k > 0) t[p++] = ',';
            memcpy(t + p, s + open + 1, body_len); p += body_len;
        }
        strcpy(t + p, s + close + 1);
        free(s);
        s = t;
    }
}

static format_string_t* parse_hp_format(const char *format_str)
{
    if (!format_str) return NULL;
    char *expanded = expand_hp_groups(format_str);
    if (!expanded) return NULL;
    format_string_t *fmt = parse_hp_format_body(expanded);
    free(expanded);
    return fmt;
}

static format_string_t* parse_hp_format_body(const char *format_str)
{
    if (!format_str) return NULL;
    
    format_string_t *fmt = (format_string_t*)calloc(1, sizeof(format_string_t));
    if (!fmt) return NULL;
    
    fmt->specs = ALLOC_SPECS(100);
    fmt->num_specs = 0;
    fmt->capacity = 100;
    fmt->dialect = DIALECT_HP;
    fmt->suppress_cr = 0;
    fmt->suppress_lf = 0;
    fmt->suppress_both = 0;
    fmt->group_starts = NULL;
    fmt->group_sizes = NULL;
    fmt->num_groups = 0;
    
    int pos = 0;
    
    /* Check for carriage control modifiers at beginning */
    if (format_str[0] == '+' && format_str[1] == ',') {
        fmt->suppress_lf = 1;
        pos = 2;
    } else if (format_str[0] == '-' && format_str[1] == ',') {
        fmt->suppress_cr = 1;
        pos = 2;
    } else if (format_str[0] == '#' && format_str[1] == ',') {
        fmt->suppress_both = 1;
        pos = 2;
    }
    
    /* Parse format specifications */
    while (format_str[pos] != '\0') {
        char c = format_str[pos];
        
        if (isspace(c)) {
            pos++;
            continue;
        }
        
        if (c == ',') {
            /* Format separator */
            format_spec_t sep;
            sep.type = SPEC_TYPE_SEPARATOR;
            
            if (fmt->num_specs >= fmt->capacity) {
                fmt->capacity *= 2;
                format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                if (!new_specs) {
                    format_free(fmt);
                    return NULL;
                }
                fmt->specs = new_specs;
            }
            fmt->specs[fmt->num_specs++] = sep;
            pos++;
            continue;
        }
        
        if (c == '/') {
            /* Line break: HP starts a new line here */
            format_spec_t br;
            br.type = SPEC_TYPE_LITERAL;
            br.detail.literal.text = (char*)malloc(2);
            if (!br.detail.literal.text) {
                format_free(fmt);
                return NULL;
            }
            strcpy(br.detail.literal.text, "\n");
            br.detail.literal.length = 1;
            
            if (fmt->num_specs >= fmt->capacity) {
                fmt->capacity *= 2;
                format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                if (!new_specs) {
                    format_free(fmt);
                    return NULL;
                }
                fmt->specs = new_specs;
            }
            fmt->specs[fmt->num_specs++] = br;
            pos++;
            continue;
        }
        
        if (c == '"') {
            /* Quoted literal string */
            pos++;
            int lit_start = pos;
            while (format_str[pos] != '"' && format_str[pos] != '\0') {
                pos++;
            }
            
            format_spec_t lit;
            lit.type = SPEC_TYPE_LITERAL;
            lit.detail.literal.length = pos - lit_start;
            lit.detail.literal.text = (char*)malloc(lit.detail.literal.length + 1);
            if (!lit.detail.literal.text) {
                format_free(fmt);
                return NULL;
            }
            strncpy(lit.detail.literal.text, &format_str[lit_start], lit.detail.literal.length);
            lit.detail.literal.text[lit.detail.literal.length] = '\0';
            
            if (fmt->num_specs >= fmt->capacity) {
                fmt->capacity *= 2;
                format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                if (!new_specs) {
                    format_free(fmt);
                    return NULL;
                }
                fmt->specs = new_specs;
            }
            fmt->specs[fmt->num_specs++] = lit;
            
            if (format_str[pos] == '"') pos++;
            continue;
        }
        
        /* Check for numeric spec with repetition factor or other numeric-starting spec */
        if (isdigit(c) || c == 'D' || c == 'S' || c == '.' || c == 'A' || c == 'X') {
            /* a count before A or X belongs to a string or blank spec ("4X") */
            int after_count = pos;
            while (isdigit((unsigned char)format_str[after_count])) after_count++;
            if (isdigit(c) && (format_str[after_count] == 'A' || format_str[after_count] == 'X'))
                c = format_str[after_count];
            /* Try to parse as numeric first (handles leading digits like "5D") */
            if (isdigit(c) || c == 'D' || c == 'S' || c == '.') {
                int spec_start = pos;
                format_spec_t spec = parse_hp_numeric_spec(format_str, &pos);
                if (spec.type == 0) {
                    /* not a numeric spec after all: skip it rather than loop */
                    if (pos == spec_start) pos++;
                    continue;
                }
                if (fmt->num_specs >= fmt->capacity) {
                    fmt->capacity *= 2;
                    format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                    if (!new_specs) {
                        format_free(fmt);
                        return NULL;
                    }
                    fmt->specs = new_specs;
                }
                fmt->specs[fmt->num_specs++] = spec;
            } else if (c == 'A' || c == 'X') {
                format_spec_t spec = parse_hp_string_spec(format_str, &pos);
                if (fmt->num_specs >= fmt->capacity) {
                    fmt->capacity *= 2;
                    format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                    if (!new_specs) {
                        format_free(fmt);
                        return NULL;
                    }
                    fmt->specs = new_specs;
                }
                fmt->specs[fmt->num_specs++] = spec;
            }
        } else {
            pos++;
        }
    }
    
    return fmt;
}

/**
 * Parse HP numeric specification: [S]nD[.mD][E][S]
 *
 * Parses HP numeric format specifications where:
 * - S (optional, leading): Sign modifier (floating left)
 * - n (optional): Repetition factor (field width for D's)
 * - D (required): Digit placeholder character
 * - .mD (optional): Decimal point with repetition factor m and D's
 * - E (optional): Exponential notation indicator
 * - S (optional, trailing): Sign modifier (fixed right)
 *
 * Examples: "D", "5D", "5D.2D", "S4D", "5D.2DE"
 *
 * Creates format_spec_t of type: SPEC_TYPE_INTEGER, FIXED, or FLOAT
 *
 * @param str The format string
 * @param pos Pointer to current position (updated on return)
 * @return Populated format_spec_t with appropriate type and detail fields
 */
static format_spec_t parse_hp_numeric_spec(const char *str, int *pos)
{
    format_spec_t spec;
    memset(&spec, 0, sizeof(spec));
    
    int rep_factor = 1;  /* Repetition factor (e.g., 5 in "5D") */
    int before_decimal = 0;
    int after_decimal = 0;
    int has_sign = 0;
    int has_e = 0;
    sign_placement_t sign_pos = SIGN_NONE;
    
    /* Check for leading S (sign before digits) */
    if (str[*pos] == 'S') {
        has_sign = 1;
        sign_pos = SIGN_FLOATING_LEFT;
        (*pos)++;
    }
    
    /* Count the digit positions: each D is one, nD is n. An X between D's
       (HP's blank inside a number, as in DDXDDDXDDD) puts a blank there. */
    unsigned long long blank_mask = 0;
    for (;;) {
        int p = *pos, n = 0;
        while (isdigit((unsigned char)str[p])) n = n * 10 + (str[p++] - '0');
        if (str[p] == 'D') {
            before_decimal += (p > *pos) ? n : 1;
            *pos = p + 1;
            continue;
        }
        if (str[p] == 'X' && before_decimal > 0) {
            /* only a blank inside the number: a D must follow the X's */
            int q = p;
            while (str[q] == 'X') q++;
            int r = q;
            while (isdigit((unsigned char)str[r])) r++;
            if (str[r] == 'D') {
                if (before_decimal < 64) blank_mask |= 1ULL << before_decimal;
                *pos = q;
                continue;
            }
        }
        break;
    }

    /* Now we MUST have seen D's */
    if (before_decimal == 0) {
        /* No D found, this isn't a valid numeric spec. Return empty spec */
        spec.type = 0;  /* Empty/error spec */
        return spec;
    }
    (void)rep_factor;

    /* Check for decimal point */
    if (str[*pos] == '.') {
        (*pos)++;
        
        /* Parse repetition factor after decimal (if any) */
        int after_rep = 1;
        if (isdigit(str[*pos])) {
            after_rep = 0;
            while (isdigit(str[*pos])) {
                after_rep = after_rep * 10 + (str[*pos] - '0');
                (*pos)++;
            }
        }
        
        /* Count the D's after the decimal point: each D is one, nD is n */
        if (str[*pos] == 'D') {
            after_decimal = after_rep;
            (*pos)++;
            for (;;) {
                int p = *pos, n = 0;
                while (isdigit((unsigned char)str[p])) n = n * 10 + (str[p++] - '0');
                if (str[p] != 'D') break;
                after_decimal += (p > *pos) ? n : 1;
                *pos = p + 1;
            }
        }
    }
    
    /* Check for trailing S (sign after digits) */
    if (str[*pos] == 'S' && !has_sign) {
        has_sign = 1;
        sign_pos = SIGN_FIXED_RIGHT;
        (*pos)++;
    }
    
    /* Check for exponential E */
    if (str[*pos] == 'E') {
        has_e = 1;
        (*pos)++;
    }
    
    /* HP's S takes a position of its own, ahead of the digits, so S5D
       is six wide and prints 5400 as " +5400" */
    if (has_sign && before_decimal > 0) {
        before_decimal++;
        blank_mask <<= 1;
    }

    /* Determine spec type based on what we found */
    if (has_e) {
        spec.type = SPEC_TYPE_FLOAT;
        spec.detail.floating.before_decimal = before_decimal;
        spec.detail.floating.after_decimal = after_decimal;
        spec.detail.floating.exponent_width = 4;
        spec.detail.floating.has_sign = has_sign;
        spec.detail.floating.sign_pos = sign_pos;
        spec.detail.floating.variant = INT_NORMAL;
    } else if (after_decimal > 0) {
        spec.type = SPEC_TYPE_FIXED;
        spec.detail.fixed.before_decimal = before_decimal;
        spec.detail.fixed.after_decimal = after_decimal;
        spec.detail.fixed.has_sign = has_sign;
        spec.detail.fixed.sign_pos = sign_pos;
        spec.detail.fixed.variant = INT_NORMAL;
        spec.detail.fixed.has_comma = 0;
        spec.detail.fixed.percent_overflow = 0;
    } else if (before_decimal > 0) {
        spec.type = SPEC_TYPE_INTEGER;
        spec.detail.integer.width = before_decimal;
        spec.detail.integer.has_sign = has_sign;
        spec.detail.integer.sign_pos = sign_pos;
        spec.detail.integer.variant = blank_mask ? INT_HP_GROUPED : INT_NORMAL;
        spec.detail.integer.has_comma = 0;
        spec.detail.integer.percent_overflow = 0;
        spec.detail.integer.blank_mask = blank_mask;
    }
    
    return spec;
}

/**
 * Parse HP string specification: [n]A or [n]X
 *
 * Parses HP string format specifications where:
 * - [n] (optional): Repetition factor (number of characters)
 * - A: Character field (outputs string left-justified, padded with spaces)
 * - X: Spacing/blank field (outputs n spaces)
 *
 * Examples: "A", "5A", "10X"
 *
 * Creates format_spec_t of type: SPEC_TYPE_STRING (for A) or SPEC_TYPE_SPACING (for X)
 *
 * @param str The format string
 * @param pos Pointer to current position (updated on return)
 * @return Populated format_spec_t with STRING or SPACING type
 */
static format_spec_t parse_hp_string_spec(const char *str, int *pos)
{
    format_spec_t spec;
    memset(&spec, 0, sizeof(spec));
    spec.type = SPEC_TYPE_STRING;
    
    int count = 0;
    char spec_char = str[*pos];
    
    /* Parse repetition factor */
    while (isdigit(str[*pos])) {
        count = count * 10 + (str[*pos] - '0');
        (*pos)++;
    }
    
    if (count == 0) count = 1;
    
    if (str[*pos] == 'A') {
        spec.detail.string.variant = STR_FIXED_WIDTH;
        spec.detail.string.width = count;
        (*pos)++;
    } else if (str[*pos] == 'X') {
        spec.type = SPEC_TYPE_SPACING;
        spec.detail.spacing.variant = SPACE_BLANKS;
        spec.detail.spacing.count = count;
        (*pos)++;
    }
    
    return spec;
}

/**
 * Parse MS-BASIC-80 format string.
 *
 * Parses MS-BASIC-80 format specifications including:
 * - #: Digit placeholder
 * - 0: Force leading zeros
 * - .: Decimal point position
 * - ,: Thousands separator
 * - +: Force sign display (before)
 * - -: Force trailing sign
 * - $: Currency symbol
 * - **: Asterisk fill
 * - **$: Asterisk fill with currency
 * - E/e: Exponential notation
 * - !: First character only (string)
 * - &: Variable-width string
 * - \...\: Literal text
 * - %: Percent sign
 * - _: Literal next character
 *
 * @param format_str The MS-BASIC-80 format string
 * @return Parsed format_string_t structure
 */
static format_string_t* parse_msbasic80_format(const char *format_str)
{
    if (!format_str) return NULL;
    
    format_string_t *fmt = (format_string_t*)calloc(1, sizeof(format_string_t));
    if (!fmt) return NULL;
    
    fmt->specs = ALLOC_SPECS(100);
    fmt->num_specs = 0;
    fmt->capacity = 100;
    fmt->dialect = DIALECT_MSBASIC80;
    fmt->suppress_cr = 0;
    fmt->suppress_lf = 0;
    fmt->suppress_both = 0;
    fmt->group_starts = NULL;
    fmt->group_sizes = NULL;
    fmt->num_groups = 0;
    
    int pos = 0;
    
    while (format_str[pos] != '\0') {
        char c = format_str[pos];
        
        /* Skip whitespace */
        if (isspace(c)) {
            pos++;
            continue;
        }
        
        /* Handle backslash-delimited literal strings */
        if (c == '\\') {
            pos++;
            int lit_start = pos;
            while (format_str[pos] != '\\' && format_str[pos] != '\0') {
                pos++;
            }
            
            format_spec_t lit;
            lit.type = SPEC_TYPE_LITERAL;
            lit.detail.literal.length = pos - lit_start;
            lit.detail.literal.text = (char*)malloc(lit.detail.literal.length + 1);
            if (!lit.detail.literal.text) {
                format_free(fmt);
                return NULL;
            }
            strncpy(lit.detail.literal.text, &format_str[lit_start], lit.detail.literal.length);
            lit.detail.literal.text[lit.detail.literal.length] = '\0';
            
            if (fmt->num_specs >= fmt->capacity) {
                fmt->capacity *= 2;
                format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                if (!new_specs) {
                    format_free(fmt);
                    return NULL;
                }
                fmt->specs = new_specs;
            }
            fmt->specs[fmt->num_specs++] = lit;
            
            if (format_str[pos] == '\\') pos++;
            continue;
        }
        
        /* Handle underscore literal (next character is output literally) */
        if (c == '_') {
            pos++;
            if (format_str[pos] != '\0') {
                format_spec_t lit;
                lit.type = SPEC_TYPE_LITERAL;
                lit.detail.literal.length = 1;
                lit.detail.literal.text = (char*)malloc(2);
                if (!lit.detail.literal.text) {
                    format_free(fmt);
                    return NULL;
                }
                lit.detail.literal.text[0] = format_str[pos];
                lit.detail.literal.text[1] = '\0';
                
                if (fmt->num_specs >= fmt->capacity) {
                    fmt->capacity *= 2;
                    format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                    if (!new_specs) {
                        format_free(fmt);
                        return NULL;
                    }
                    fmt->specs = new_specs;
                }
                fmt->specs[fmt->num_specs++] = lit;
                pos++;
            }
            continue;
        }
        
        /* Handle string format codes: !, & */
        if (c == '!' || c == '&') {
            format_spec_t str_spec;
            str_spec.type = SPEC_TYPE_STRING;
            str_spec.detail.string.variant = (c == '!') ? STR_FIRST_CHAR : STR_VARIABLE;
            str_spec.detail.string.width = (c == '!') ? 1 : 0;
            
            if (fmt->num_specs >= fmt->capacity) {
                fmt->capacity *= 2;
                format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                if (!new_specs) {
                    format_free(fmt);
                    return NULL;
                }
                fmt->specs = new_specs;
            }
            fmt->specs[fmt->num_specs++] = str_spec;
            pos++;
            continue;
        }
        
        /* Handle numeric format codes: #, 0, +, -, $, *, E, ., , */
        if (c == '#' || c == '0' || c == '+' || c == '-' || c == '$' || c == '*' || 
            c == 'E' || c == 'e' || c == '.' || c == ',' || c == '%') {
            
            format_spec_t num_spec;
            memset(&num_spec, 0, sizeof(num_spec));
            
            int before_decimal = 0;
            int after_decimal = 0;
            int has_decimal = 0;
            int has_exponent = 0;
            int has_sign = 0;
            int sign_is_trailing = 0;
            int has_currency = 0;
            int has_asterisk_fill = 0;
            int has_comma = 0;
            int has_percent = 0;
            
            /* Track position at start of numeric spec */
            int spec_start = pos;
            
            /* Parse numeric format pieces */
            while (format_str[pos] != '\0') {
                char ch = format_str[pos];
                
                /* Dollar sign */
                if (ch == '$') {
                    has_currency = 1;
                    pos++;
                    continue;
                }
                
                /* Asterisk fill (** or **$) */
                if (ch == '*') {
                    if (format_str[pos + 1] == '*') {
                        has_asterisk_fill = 1;
                        pos += 2;
                        if (format_str[pos] == '$') {
                            has_currency = 1;
                            pos++;
                        }
                        continue;
                    } else {
                        break;  /* Single * not part of MS format */
                    }
                }
                
                /* Plus sign (leading sign) */
                if (ch == '+' && before_decimal == 0 && after_decimal == 0) {
                    has_sign = 1;
                    sign_is_trailing = 0;
                    pos++;
                    continue;
                }
                
                /* Minus sign (trailing sign) */
                if (ch == '-' && before_decimal == 0 && after_decimal == 0) {
                    has_sign = 1;
                    sign_is_trailing = 1;
                    pos++;
                    continue;
                }
                
                /* Percent sign (at end) */
                if (ch == '%') {
                    has_percent = 1;
                    pos++;
                    continue;
                }
                
                /* Digit placeholders before decimal */
                if ((ch == '#' || ch == '0') && !has_decimal) {
                    before_decimal++;
                    pos++;
                    continue;
                }
                
                /* Decimal point */
                if (ch == '.') {
                    has_decimal = 1;
                    pos++;
                    continue;
                }
                
                /* Digit placeholders after decimal */
                if ((ch == '#' || ch == '0') && has_decimal) {
                    after_decimal++;
                    pos++;
                    continue;
                }
                
                /* Thousands separator */
                if (ch == ',' && !has_decimal) {
                    has_comma = 1;
                    pos++;
                    continue;
                }
                
                /* Exponential notation */
                if ((ch == 'E' || ch == 'e') && (before_decimal > 0 || after_decimal > 0)) {
                    has_exponent = 1;
                    pos++;
                    
                    /* Look for exponent width specifier (usually +## or -##) */
                    int exp_width = 0;
                    if (format_str[pos] == '+' || format_str[pos] == '-') {
                        pos++;  /* Skip the sign */
                        while (format_str[pos] == '#' || format_str[pos] == '0') {
                            exp_width++;
                            pos++;
                        }
                    }
                    if (exp_width == 0) exp_width = 2;  /* Default */
                    
                    continue;
                }
                
                /* Not a numeric format character, break out */
                break;
            }
            
            /* Ensure we parsed at least something numeric */
            if (before_decimal == 0 && after_decimal == 0 && pos == spec_start) {
                /* This might be a literal character - create a literal spec for it */
                format_spec_t lit;
                lit.type = SPEC_TYPE_LITERAL;
                lit.detail.literal.length = 1;
                lit.detail.literal.text = (char*)malloc(2);
                if (!lit.detail.literal.text) {
                    format_free(fmt);
                    return NULL;
                }
                lit.detail.literal.text[0] = c;
                lit.detail.literal.text[1] = '\0';
                
                if (fmt->num_specs >= fmt->capacity) {
                    fmt->capacity *= 2;
                    format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                    if (!new_specs) {
                        format_free(fmt);
                        return NULL;
                    }
                    fmt->specs = new_specs;
                }
                fmt->specs[fmt->num_specs++] = lit;
                pos++;
                continue;
            }
            
            /* Create the appropriate spec type */
            if (has_exponent) {
                num_spec.type = SPEC_TYPE_FLOAT;
                num_spec.detail.floating.before_decimal = (before_decimal > 0) ? before_decimal : 1;
                num_spec.detail.floating.after_decimal = after_decimal;
                num_spec.detail.floating.exponent_width = 4;  /* Usually E+## */
                num_spec.detail.floating.has_sign = has_sign;
                num_spec.detail.floating.sign_pos = sign_is_trailing ? SIGN_TRAILING : SIGN_FLOATING_LEFT;
                num_spec.detail.floating.variant = has_asterisk_fill ? INT_ASTERISK : 
                                                    (has_currency && has_asterisk_fill) ? INT_ASTERISK_DOLLAR :
                                                    has_currency ? INT_DOLLAR : INT_NORMAL;
                num_spec.detail.floating.spaces_after_e = 0;
            } else if (has_decimal) {
                num_spec.type = SPEC_TYPE_FIXED;
                num_spec.detail.fixed.before_decimal = (before_decimal > 0) ? before_decimal : 1;
                num_spec.detail.fixed.after_decimal = after_decimal;
                num_spec.detail.fixed.has_sign = has_sign;
                num_spec.detail.fixed.sign_pos = sign_is_trailing ? SIGN_TRAILING : SIGN_FLOATING_LEFT;
                num_spec.detail.fixed.has_comma = has_comma;
                num_spec.detail.fixed.percent_overflow = has_percent;
                num_spec.detail.fixed.variant = has_asterisk_fill ? INT_ASTERISK : 
                                                 (has_currency && has_asterisk_fill) ? INT_ASTERISK_DOLLAR :
                                                 has_currency ? INT_DOLLAR : INT_NORMAL;
            } else if (before_decimal > 0) {
                num_spec.type = SPEC_TYPE_INTEGER;
                num_spec.detail.integer.width = before_decimal;
                num_spec.detail.integer.has_sign = has_sign;
                num_spec.detail.integer.sign_pos = sign_is_trailing ? SIGN_TRAILING : SIGN_FLOATING_LEFT;
                num_spec.detail.integer.has_comma = has_comma;
                num_spec.detail.integer.percent_overflow = has_percent;
                num_spec.detail.integer.variant = has_asterisk_fill ? INT_ASTERISK : 
                                                   (has_currency && has_asterisk_fill) ? INT_ASTERISK_DOLLAR :
                                                   has_currency ? INT_DOLLAR : INT_NORMAL;
            } else {
                pos++;
                continue;  /* Skip unrecognized */
            }
            
            if (num_spec.type > 0) {
                if (fmt->num_specs >= fmt->capacity) {
                    fmt->capacity *= 2;
                    format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                    if (!new_specs) {
                        format_free(fmt);
                        return NULL;
                    }
                    fmt->specs = new_specs;
                }
                fmt->specs[fmt->num_specs++] = num_spec;
            }
            continue;
        }
        
        /* Unknown character - could be literal text */
        /* For now, treat single unknown characters as output literals */
        if (!isspace(c)) {
            format_spec_t lit;
            lit.type = SPEC_TYPE_LITERAL;
            lit.detail.literal.length = 1;
            lit.detail.literal.text = (char*)malloc(2);
            if (!lit.detail.literal.text) {
                format_free(fmt);
                return NULL;
            }
            lit.detail.literal.text[0] = c;
            lit.detail.literal.text[1] = '\0';
            
            if (fmt->num_specs >= fmt->capacity) {
                fmt->capacity *= 2;
                format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                if (!new_specs) {
                    format_free(fmt);
                    return NULL;
                }
                fmt->specs = new_specs;
            }
            fmt->specs[fmt->num_specs++] = lit;
        }
        pos++;
    }
    
    return fmt;
}

/**
 * Parse QBasic format string.
 *
 * This is a placeholder function for QBasic format support.
 * QBasic format specifications include:
 * - !: First character only (string)
 * - \...\: Fixed-width string field
 * - &: Variable-width string field
 * - #: Digit placeholder
 * - **: Asterisk fill
 * - $$: Dollar prefix currency
 * - ****$: Asterisk fill with dollar
 * - ^^^^: Exponential format (4 carets)
 * - _: Underscore (literal output)
 * - %: Percent separator
 *
 * TODO: Implement full QBasic parsing
 *
 * @param format_str The QBasic format string
 * @return Empty format_string_t structure (not yet implemented)
 */
/**
 * Parse QBasic format string.
 *
 * Parses QBasic format specifications including:
 * - !: First character only (string)
 * - \...\: Fixed-width string field
 * - &: Variable-width string field
 * - #: Digit placeholder
 * - **: Asterisk fill
 * - $$: Dollar prefix currency
 * - ****$: Asterisk fill with dollar
 * - ^^^^: Exponential format (4 carets)
 * - _: Underscore (escape next character)
 * - %: Percent separator
 *
 * @param format_str The QBasic format string
 * @return Parsed format_string_t structure
 */
static format_string_t* parse_qbasic_format(const char *format_str)
{
    if (!format_str) return NULL;
    
    format_string_t *fmt = (format_string_t*)calloc(1, sizeof(format_string_t));
    if (!fmt) return NULL;
    
    fmt->specs = ALLOC_SPECS(100);
    fmt->num_specs = 0;
    fmt->capacity = 100;
    fmt->dialect = DIALECT_QBASIC;
    fmt->suppress_cr = 0;
    fmt->suppress_lf = 0;
    fmt->suppress_both = 0;
    fmt->group_starts = NULL;
    fmt->group_sizes = NULL;
    fmt->num_groups = 0;
    
    int pos = 0;
    
    while (format_str[pos] != '\0') {
        char c = format_str[pos];
        
        /* Skip whitespace */
        if (isspace(c)) {
            pos++;
            continue;
        }
        
        /* Handle backslash-delimited literal strings */
        if (c == '\\') {
            pos++;
            int lit_start = pos;
            while (format_str[pos] != '\\' && format_str[pos] != '\0') {
                pos++;
            }
            
            format_spec_t lit;
            lit.type = SPEC_TYPE_LITERAL;
            lit.detail.literal.length = pos - lit_start;
            lit.detail.literal.text = (char*)malloc(lit.detail.literal.length + 1);
            if (!lit.detail.literal.text) {
                format_free(fmt);
                return NULL;
            }
            strncpy(lit.detail.literal.text, &format_str[lit_start], lit.detail.literal.length);
            lit.detail.literal.text[lit.detail.literal.length] = '\0';
            
            if (fmt->num_specs >= fmt->capacity) {
                fmt->capacity *= 2;
                format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                if (!new_specs) {
                    format_free(fmt);
                    return NULL;
                }
                fmt->specs = new_specs;
            }
            fmt->specs[fmt->num_specs++] = lit;
            
            if (format_str[pos] == '\\') pos++;
            continue;
        }
        
        /* Handle underscore literal (next character is output literally) */
        if (c == '_') {
            pos++;
            if (format_str[pos] != '\0') {
                format_spec_t lit;
                lit.type = SPEC_TYPE_LITERAL;
                lit.detail.literal.length = 1;
                lit.detail.literal.text = (char*)malloc(2);
                if (!lit.detail.literal.text) {
                    format_free(fmt);
                    return NULL;
                }
                lit.detail.literal.text[0] = format_str[pos];
                lit.detail.literal.text[1] = '\0';
                
                if (fmt->num_specs >= fmt->capacity) {
                    fmt->capacity *= 2;
                    format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                    if (!new_specs) {
                        format_free(fmt);
                        return NULL;
                    }
                    fmt->specs = new_specs;
                }
                fmt->specs[fmt->num_specs++] = lit;
                pos++;
            }
            continue;
        }
        
        /* Handle string format codes: !, & */
        if (c == '!' || c == '&') {
            format_spec_t str_spec;
            str_spec.type = SPEC_TYPE_STRING;
            str_spec.detail.string.variant = (c == '!') ? STR_FIRST_CHAR : STR_VARIABLE;
            str_spec.detail.string.width = (c == '!') ? 1 : 0;
            
            if (fmt->num_specs >= fmt->capacity) {
                fmt->capacity *= 2;
                format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                if (!new_specs) {
                    format_free(fmt);
                    return NULL;
                }
                fmt->specs = new_specs;
            }
            fmt->specs[fmt->num_specs++] = str_spec;
            pos++;
            continue;
        }
        
        /* Handle numeric format codes: #, 0, +, -, $, *, E, ^, ., , */
        if (c == '#' || c == '0' || c == '+' || c == '-' || c == '$' || c == '*' || 
            c == 'E' || c == 'e' || c == '^' || c == '.' || c == ',' || c == '%') {
            
            format_spec_t num_spec;
            memset(&num_spec, 0, sizeof(num_spec));
            
            int before_decimal = 0;
            int after_decimal = 0;
            int has_decimal = 0;
            int has_exponent = 0;
            int has_sign = 0;
            int sign_is_trailing = 0;
            int has_currency = 0;
            int has_asterisk_fill = 0;
            int has_comma = 0;
            int has_percent = 0;
            
            int spec_start = pos;
            
            /* Parse numeric format pieces */
            while (format_str[pos] != '\0') {
                char ch = format_str[pos];
                
                /* Dollar sign (or $$) */
                if (ch == '$') {
                    has_currency = 1;
                    pos++;
                    if (format_str[pos] == '$') {
                        pos++;  /* Skip the second $ */
                    }
                    continue;
                }
                
                /* Asterisk fill (** or ****$) */
                if (ch == '*') {
                    if (format_str[pos + 1] == '*') {
                        has_asterisk_fill = 1;
                        pos += 2;
                        /* Check for ****$ pattern */
                        if (format_str[pos] == '*' && format_str[pos + 1] == '*' && format_str[pos + 2] == '$') {
                            has_currency = 1;
                            pos += 3;
                        }
                        continue;
                    } else {
                        break;  /* Single * not part of QBasic format */
                    }
                }
                
                /* Plus sign (leading sign) */
                if (ch == '+' && before_decimal == 0 && after_decimal == 0) {
                    has_sign = 1;
                    sign_is_trailing = 0;
                    pos++;
                    continue;
                }
                
                /* Minus sign (trailing sign) */
                if (ch == '-' && before_decimal == 0 && after_decimal == 0) {
                    has_sign = 1;
                    sign_is_trailing = 1;
                    pos++;
                    continue;
                }
                
                /* Percent sign */
                if (ch == '%') {
                    has_percent = 1;
                    pos++;
                    continue;
                }
                
                /* Digit placeholders before decimal */
                if ((ch == '#' || ch == '0') && !has_decimal) {
                    before_decimal++;
                    pos++;
                    continue;
                }
                
                /* Decimal point */
                if (ch == '.') {
                    has_decimal = 1;
                    pos++;
                    continue;
                }
                
                /* Digit placeholders after decimal */
                if ((ch == '#' || ch == '0') && has_decimal) {
                    after_decimal++;
                    pos++;
                    continue;
                }
                
                /* Thousands separator */
                if (ch == ',' && !has_decimal) {
                    has_comma = 1;
                    pos++;
                    continue;
                }
                
                /* Exponential notation: E or ^^^^ */
                if ((ch == 'E' || ch == 'e') && (before_decimal > 0 || after_decimal > 0)) {
                    has_exponent = 1;
                    pos++;
                    
                    /* Look for exponent width specifier (usually +## or -##) */
                    int exp_width = 0;
                    if (format_str[pos] == '+' || format_str[pos] == '-') {
                        pos++;
                        while (format_str[pos] == '#' || format_str[pos] == '0') {
                            exp_width++;
                            pos++;
                        }
                    }
                    if (exp_width == 0) exp_width = 2;
                    
                    continue;
                }
                
                /* QBasic-specific: ^^^^ for exponential */
                if (ch == '^' && (before_decimal > 0 || after_decimal > 0)) {
                    has_exponent = 1;
                    /* Count the carets (typically 4) */
                    int caret_count = 0;
                    while (format_str[pos] == '^') {
                        caret_count++;
                        pos++;
                    }
                    continue;
                }
                
                /* Not a numeric format character, break out */
                break;
            }
            
            /* Ensure we parsed at least something numeric */
            if (before_decimal == 0 && after_decimal == 0 && pos == spec_start) {
                /* This might be a literal character - create a literal spec for it */
                format_spec_t lit;
                lit.type = SPEC_TYPE_LITERAL;
                lit.detail.literal.length = 1;
                lit.detail.literal.text = (char*)malloc(2);
                if (!lit.detail.literal.text) {
                    format_free(fmt);
                    return NULL;
                }
                lit.detail.literal.text[0] = c;
                lit.detail.literal.text[1] = '\0';
                
                if (fmt->num_specs >= fmt->capacity) {
                    fmt->capacity *= 2;
                    format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                    if (!new_specs) {
                        format_free(fmt);
                        return NULL;
                    }
                    fmt->specs = new_specs;
                }
                fmt->specs[fmt->num_specs++] = lit;
                pos++;
                continue;
            }
            
            /* Create the appropriate spec type */
            if (has_exponent) {
                num_spec.type = SPEC_TYPE_FLOAT;
                num_spec.detail.floating.before_decimal = (before_decimal > 0) ? before_decimal : 1;
                num_spec.detail.floating.after_decimal = after_decimal;
                num_spec.detail.floating.exponent_width = 4;
                num_spec.detail.floating.has_sign = has_sign;
                num_spec.detail.floating.sign_pos = sign_is_trailing ? SIGN_TRAILING : SIGN_FLOATING_LEFT;
                num_spec.detail.floating.variant = has_asterisk_fill ? INT_ASTERISK : 
                                                    (has_currency && has_asterisk_fill) ? INT_ASTERISK_DOLLAR :
                                                    has_currency ? INT_DOLLAR : INT_NORMAL;
                num_spec.detail.floating.spaces_after_e = 0;
            } else if (has_decimal) {
                num_spec.type = SPEC_TYPE_FIXED;
                num_spec.detail.fixed.before_decimal = (before_decimal > 0) ? before_decimal : 1;
                num_spec.detail.fixed.after_decimal = after_decimal;
                num_spec.detail.fixed.has_sign = has_sign;
                num_spec.detail.fixed.sign_pos = sign_is_trailing ? SIGN_TRAILING : SIGN_FLOATING_LEFT;
                num_spec.detail.fixed.has_comma = has_comma;
                num_spec.detail.fixed.percent_overflow = has_percent;
                num_spec.detail.fixed.variant = has_asterisk_fill ? INT_ASTERISK : 
                                                 (has_currency && has_asterisk_fill) ? INT_ASTERISK_DOLLAR :
                                                 has_currency ? INT_DOLLAR : INT_NORMAL;
            } else if (before_decimal > 0) {
                num_spec.type = SPEC_TYPE_INTEGER;
                num_spec.detail.integer.width = before_decimal;
                num_spec.detail.integer.has_sign = has_sign;
                num_spec.detail.integer.sign_pos = sign_is_trailing ? SIGN_TRAILING : SIGN_FLOATING_LEFT;
                num_spec.detail.integer.has_comma = has_comma;
                num_spec.detail.integer.percent_overflow = has_percent;
                num_spec.detail.integer.variant = has_asterisk_fill ? INT_ASTERISK : 
                                                   (has_currency && has_asterisk_fill) ? INT_ASTERISK_DOLLAR :
                                                   has_currency ? INT_DOLLAR : INT_NORMAL;
            } else {
                pos++;
                continue;
            }
            
            if (num_spec.type > 0) {
                if (fmt->num_specs >= fmt->capacity) {
                    fmt->capacity *= 2;
                    format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                    if (!new_specs) {
                        format_free(fmt);
                        return NULL;
                    }
                    fmt->specs = new_specs;
                }
                fmt->specs[fmt->num_specs++] = num_spec;
            }
            continue;
        }
        
        /* Unknown character - treat as literal */
        if (!isspace(c)) {
            format_spec_t lit;
            lit.type = SPEC_TYPE_LITERAL;
            lit.detail.literal.length = 1;
            lit.detail.literal.text = (char*)malloc(2);
            if (!lit.detail.literal.text) {
                format_free(fmt);
                return NULL;
            }
            lit.detail.literal.text[0] = c;
            lit.detail.literal.text[1] = '\0';
            
            if (fmt->num_specs >= fmt->capacity) {
                fmt->capacity *= 2;
                format_spec_t *new_specs = REALLOC_SPECS(fmt->specs, fmt->capacity);
                if (!new_specs) {
                    format_free(fmt);
                    return NULL;
                }
                fmt->specs = new_specs;
            }
            fmt->specs[fmt->num_specs++] = lit;
        }
        pos++;
    }
    
    return fmt;
}

/* ============================================================================
 * VALUE FORMATTING FUNCTIONS
 * ========================================================================== */

/**
 * Format a string value according to format specification.
 *
 * Formats a string value using the SPEC_TYPE_STRING specification,
 * implementing the HP nA format: outputs the string left-justified in a
 * field of specified width, padded with spaces on the right.
 *
 * Allocates and returns a malloc'd string that must be freed by the caller.
 *
 * @param spec Format specification (must have type SPEC_TYPE_STRING)
 * @param value String value to format
 * @return Malloc'd formatted string (caller must free), or NULL on error
 */
static char* format_string_value(const format_spec_t *spec, const char *value)
{
    if (!spec || !value) return NULL;
    
    char *result = NULL;
    int len = strlen(value);
    
    if (spec->detail.string.variant == STR_FIXED_WIDTH) {
        /* Fixed-width string: pad with spaces on the right */
        int width = spec->detail.string.width;
        result = (char*)malloc(width + 1);
        if (!result) return NULL;
        
        if (len >= width) {
            strncpy(result, value, width);
            result[width] = '\0';
        } else {
            /* Left-justify: copy string then pad with spaces */
            strncpy(result, value, len);
            for (int i = len; i < width; i++) {
                result[i] = ' ';
            }
            result[width] = '\0';
        }
    } else if (spec->detail.string.variant == STR_FIRST_CHAR) {
        /* First character only (QBasic !) */
        result = (char*)malloc(2);
        if (!result) return NULL;
        result[0] = (len > 0) ? value[0] : ' ';
        result[1] = '\0';
    } else if (spec->detail.string.variant == STR_VARIABLE) {
        /* Variable-width string (QBasic &): output as-is */
        result = (char*)malloc(len + 1);
        if (!result) return NULL;
        strcpy(result, value);
    }
    
    return result;
}

/**
 * Format an integer value according to format specification.
 *
 * Formats a numeric value as an integer using the SPEC_TYPE_INTEGER specification,
 * with support for field width and optional sign display. Uses snprintf with
 * appropriate format string based on width and sign requirements.
 *
 * Allocates and returns a malloc'd string that must be freed by the caller.
 *
 * @param spec Format specification (must have type SPEC_TYPE_INTEGER)
 * @param value Numeric value to convert and format
 * @return Malloc'd formatted string (caller must free), or NULL on error
 */
static char* format_integer_value(const format_spec_t *spec, double value)
{
    if (!spec) return NULL;
    
    char *result = (char*)malloc(128);
    if (!result) return NULL;
    
    long int_val = (long)value;
    int width = spec->detail.integer.width;
    
    if (spec->detail.integer.has_sign) {
        snprintf(result, 128, "%+*ld", width, int_val);
    } else {
        snprintf(result, 128, "%*ld", width, int_val);
    }

    /* HP: put the blanks of DDXDDD between the digit positions */
    if (spec->detail.integer.variant == INT_HP_GROUPED && (int)strlen(result) == width) {
        char grouped[128];
        int g = 0;
        for (int k = 0; k < width && g < 126; k++) {
            if (k < 64 && (spec->detail.integer.blank_mask >> k) & 1ULL)
                grouped[g++] = ' ';
            grouped[g++] = result[k];
        }
        grouped[g] = '\0';
        strcpy(result, grouped);
    }
    
    return result;
}

/**
 * Format a fixed-point value according to format specification.
 *
 * Formats a numeric value with fixed decimal places using the SPEC_TYPE_FIXED
 * specification (e.g., HP nD.mD format). Displays the specified number of digits
 * before and after the decimal point, with optional sign display.
 *
 * Allocates and returns a malloc'd string that must be freed by the caller.
 *
 * @param spec Format specification (must have type SPEC_TYPE_FIXED)
 * @param value Numeric value to format with fixed decimals
 * @return Malloc'd formatted string (caller must free), or NULL on error
 */
static char* format_fixed_value(const format_spec_t *spec, double value)
{
    if (!spec) return NULL;
    
    char *result = (char*)malloc(128);
    if (!result) return NULL;
    
    int before = spec->detail.fixed.before_decimal;
    int after = spec->detail.fixed.after_decimal;
    int width = before + 1 + after;  /* digits + dot + decimals */
    
    if (spec->detail.fixed.has_sign) {
        snprintf(result, 128, "%+*.*f", width, after, value);
    } else {
        snprintf(result, 128, "%*.*f", width, after, value);
    }
    
    return result;
}

/**
 * Format a floating-point value according to format specification.
 *
 * Formats a numeric value in exponential notation using the SPEC_TYPE_FLOAT
 * specification (e.g., HP nD.mDE format). Displays the value in scientific notation
 * with the specified number of significant digits and optional sign display.
 *
 * Allocates and returns a malloc'd string that must be freed by the caller.
 *
 * @param spec Format specification (must have type SPEC_TYPE_FLOAT)
 * @param value Numeric value to format in exponential notation
 * @return Malloc'd formatted string (caller must free), or NULL on error
 */
static char* format_float_value(const format_spec_t *spec, double value)
{
    if (!spec) return NULL;
    
    char *result = (char*)malloc(128);
    if (!result) return NULL;
    
    int after = spec->detail.floating.after_decimal;
    
    if (spec->detail.floating.has_sign) {
        snprintf(result, 128, "%+.*e", after, value);
    } else {
        snprintf(result, 128, "%.*e", after, value);
    }
    
    return result;
}

/* ============================================================================
 * MICROSOFT-STYLE PRINT USING
 * ========================================================================== */

/* a growable output string */
typedef struct {
    char *s;
    size_t len, cap;
} ms_buf_t;

static int ms_put(ms_buf_t *b, const char *text, size_t n)
{
    if (b->len + n + 1 > b->cap) {
        size_t cap = b->cap ? b->cap : 64;
        while (b->len + n + 1 > cap) cap *= 2;
        char *s = (char*)realloc(b->s, cap);
        if (!s) return 0;
        b->s = s;
        b->cap = cap;
    }
    memcpy(b->s + b->len, text, n);
    b->len += n;
    b->s[b->len] = '\0';
    return 1;
}

/**
 * Is this a Microsoft-style image? Those mix literal text with #, !, & and \ fields.
 * HP images are lists that may start with carriage control (#, + or - and a comma,
 * where Microsoft's "#,###" has another #) and keep their literals in quotes.
 */
static int is_ms_using_format(const char *f)
{
    if (strchr(f, '"')) return 0;
    if ((f[0] == '#' || f[0] == '+' || f[0] == '-') && f[1] == ',' && f[2] != '#') return 0;
    return strpbrk(f, "#!&\\") != NULL;
}

typedef struct {
    int kind;                 /* 0 none, 1 number, 2 first character, 3 fixed string, 4 whole string */
    int length;               /* characters of the image, which is also the output width */
    int lead_sign;            /* + before the field */
    char trail_sign;          /* + or - after the field, or 0 */
    int dollar, stars, comma;
    int before, after, point, exponent;
} ms_field_t;

/* find the field, if any, that starts at f[i] */
static ms_field_t ms_field_at(const char *f, int i)
{
    ms_field_t fd;
    memset(&fd, 0, sizeof(fd));
    
    if (f[i] == '!') {
        fd.kind = 2;
        fd.length = 1;
        return fd;
    }
    if (f[i] == '&') {
        fd.kind = 4;
        fd.length = 1;
        return fd;
    }
    if (f[i] == '\\') {
        int k = i + 1;
        while (f[k] == ' ') k++;
        if (f[k] == '\\') {
            fd.kind = 3;
            fd.length = k - i + 1;
        }
        return fd;
    }
    
    int j = i;
    if (f[j] == '+') {
        fd.lead_sign = 1;
        j++;
    }
    if (f[j] == '*' && f[j + 1] == '*') {
        fd.stars = 1;
        fd.before += 2;
        j += 2;
        if (f[j] == '$') {
            fd.dollar = 1;
            fd.before++;
            j++;
        }
    } else if (f[j] == '$' && f[j + 1] == '$') {
        fd.dollar = 1;
        fd.before += 2;
        j += 2;
    }
    for (;;) {
        if (f[j] == '#') {
            fd.before++;
            j++;
        } else if (f[j] == ',' && fd.before > 0 && (f[j + 1] == '#' || f[j + 1] == ',' || f[j + 1] == '.')) {
            fd.comma = 1;
            fd.before++;
            j++;
        } else
            break;
    }
    if (f[j] == '.' && (fd.before > 0 || f[j + 1] == '#')) {
        fd.point = 1;
        j++;
        while (f[j] == '#') {
            fd.after++;
            j++;
        }
    }
    if (fd.before == 0 && !fd.point)
        return fd;            /* a lone +, $ or * is literal text */
    if (strncmp(&f[j], "^^^^", 4) == 0) {
        fd.exponent = 1;
        j += 4;
    }
    if (!fd.lead_sign && (f[j] == '+' || f[j] == '-')) {
        fd.trail_sign = f[j];
        j++;
    }
    fd.kind = 1;
    fd.length = j - i;
    return fd;
}

/* round to the given decimal places, halves away from zero as Microsoft's BASICs do */
static double ms_round(double a, int places)
{
    double p = pow(10.0, places);
    if (places > 15 || a * p >= 9e15) return a;
    return round(a * p) / p;
}

static void ms_put_number(ms_buf_t *b, const ms_field_t *fd, double v)
{
    int neg = v < 0;
    double a = fabs(v);
    char core[400], total[420];
    
    if (fd->exponent) {
        /* the first digit position holds the sign unless the field has its own */
        int ints = fd->before - fd->dollar - ((fd->lead_sign || fd->trail_sign) ? 0 : 1);
        if (ints < 0) ints = 0;
        int e = 0;
        double m = 0;
        if (a != 0) {
            e = (int)floor(log10(a)) - (ints > 0 ? ints - 1 : -1);
            m = ms_round(a / pow(10.0, e), fd->after);
            if (m >= pow(10.0, ints > 0 ? ints : 0)) {
                e++;
                m = ms_round(a / pow(10.0, e), fd->after);
            }
        }
        char mant[340];
        snprintf(mant, sizeof(mant), "%.*f", fd->after, m);
        if (ints == 0 && mant[0] == '0') memmove(mant, mant + 1, strlen(mant));
        if (!fd->point) {
            char *dot = strchr(mant, '.');
            if (dot) *dot = '\0';
        }
        snprintf(core, sizeof(core), "%sE%c%02d", mant, e < 0 ? '-' : '+', abs(e));
    } else {
        char digits[340];
        snprintf(digits, sizeof(digits), "%.*f", fd->point ? fd->after : 0, ms_round(a, fd->point ? fd->after : 0));
        char *dot = strchr(digits, '.');
        size_t ilen = dot ? (size_t)(dot - digits) : strlen(digits);
        size_t k = 0;
        for (size_t d = 0; d < ilen; d++) {
            if (fd->comma && d > 0 && (ilen - d) % 3 == 0) core[k++] = ',';
            core[k++] = digits[d];
        }
        core[k] = '\0';
        if (dot) strcat(core, dot);
        else if (fd->point) strcat(core, ".");
    }
    
    for (int pass = 0; pass < 2; pass++) {
        const char *lead = "";
        const char *trail = "";
        if (fd->lead_sign) lead = neg ? "-" : "+";
        else if (fd->trail_sign) trail = neg ? "-" : (fd->trail_sign == '+' ? "+" : " ");
        else if (neg) lead = "-";
        snprintf(total, sizeof(total), "%s%s%s", lead, fd->dollar ? "$" : "", core);
        int pad = fd->length - (int)strlen(total) - (int)strlen(trail);
        /* a leading zero goes when there is no room for it */
        if (pad < 0 && pass == 0 && core[0] == '0' && core[1] == '.') {
            memmove(core, core + 1, strlen(core));
            continue;
        }
        if (pad < 0)
            ms_put(b, "%", 1);
        for (int p = 0; p < pad; p++)
            ms_put(b, fd->stars ? "*" : " ", 1);
        ms_put(b, total, strlen(total));
        ms_put(b, trail, strlen(trail));
        return;
    }
}

static void ms_put_string(ms_buf_t *b, const ms_field_t *fd, const char *s)
{
    size_t n = s ? strlen(s) : 0;
    if (fd->kind == 4) {
        ms_put(b, s ? s : "", n);
        return;
    }
    size_t width = fd->kind == 2 ? 1 : (size_t)fd->length;
    for (size_t k = 0; k < width; k++)
        ms_put(b, k < n ? &s[k] : " ", 1);
}

/**
 * Format values with a Microsoft-style image. Characters that are not part of a
 * field are printed as they are, and _ prints the next character literally. The
 * image is used again from the start while values remain, and output stops at the
 * first field after the last value.
 */
static char* ms_using_apply(const char *f, const format_value_t *values, int num_values)
{
    ms_buf_t b = {NULL, 0, 0};
    if (!ms_put(&b, "", 0)) return NULL;
    int vi = 0, any_field = 0;
    
    for (int i = 0;;) {
        if (f[i] == '\0') {
            if (vi >= num_values || !any_field) break;
            i = 0;
            continue;
        }
        if (f[i] == '_' && f[i + 1] != '\0') {
            ms_put(&b, &f[i + 1], 1);
            i += 2;
            continue;
        }
        ms_field_t fd = ms_field_at(f, i);
        if (fd.kind == 0) {
            ms_put(&b, &f[i], 1);
            i++;
            continue;
        }
        any_field = 1;
        if (vi >= num_values) break;
        const format_value_t *v = &values[vi++];
        if (fd.kind == 1) {
            if (v->type == 0) ms_put_number(&b, &fd, v->value.numeric);
        } else {
            if (v->type == 1) ms_put_string(&b, &fd, v->value.string);
        }
        i += fd.length;
    }
    return b.s;
}
