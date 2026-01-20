#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include <errno.h>
#include <unistd.h>

#define SHIFT_ARGS(argc, argv) ((assert(argc > 0)), (argc)--, *(argv)++)
#define FILE_MODE "r"

// Global variables
char *PATTERN;
char *FILE_PATH;
char BUFFER[BUFSIZ];
char test_buffer[BUFSIZ];
char *progname;

// 1 -> false, 0 -> true
int ignore_case = 1;

FILE *efopen(char *path);
int MAIN_GREP();
int contains_the_pattern(char *line, char *pattern);
void string_to_lower(char *str);

// TODO: manage the no_file_path issue --> Now we are just throwing the error of No_File
// TODO: Highlight the greped string pattern -- NOT_URGENT
int main(int argc, char **argv) {
    progname = SHIFT_ARGS(argc, argv); // skipping the name in the argument
    /* printf("PATTERN: %s\n", PATTERN); // printing NULL */
    /* printf("FILE_PATH: %s\n", FILE_PATH); // printing NULL */

    // Parsing the arguments
    while (argc > 0) {
        // Only get the known args skip the unkwn ones
        if (argv[0][0] == '-' && argv[0][1] == 'i') {
            ignore_case = 0;
            SHIFT_ARGS(argc, argv); // skip the opt
        } else if (PATTERN == NULL) {
            PATTERN = SHIFT_ARGS(argc, argv);
            continue;
        } else if (FILE_PATH == NULL) {
            FILE_PATH = SHIFT_ARGS(argc, argv);
            continue;
        } else {
            SHIFT_ARGS(argc, argv);
        }
    }
    // todo: if the FILE_PATH is NULL just grep recursively into all files
    int exit_status = MAIN_GREP(); 
    exit(exit_status);
}

FILE *efopen(char *path) {
    // now open a file to read in from the stdin 
    if (path == NULL) return NULL; // i think i could do this 
    
    FILE *fptr = fopen(path, FILE_MODE);
    if (fptr == NULL) {
        fprintf(stderr, "%s: %s\n", progname, strerror(errno));
        exit(EXIT_FAILURE);
    }
    return fptr;
}

// so this is how exactly the grep works
// return 1 if no pattern found, return 2 if error occured, return 0 if we found more than matched
int MAIN_GREP() {
    int lines_matched = 0;
    if (PATTERN == NULL) {
        fprintf(stderr, "USAGE: %s PATTERN FILE\n", progname);
        exit(EXIT_FAILURE);
    }
    
    FILE *fptr = efopen(FILE_PATH);
    if (fptr == NULL) {
        fptr = tmpfile();
        while (read(0, BUFFER, BUFSIZ) > 0) {
            fwrite(BUFFER, BUFSIZ, BUFSIZ, fptr);
        }
    }
    
    rewind(fptr); // rewinding the file offset
    while (fgets(BUFFER, BUFSIZ, fptr)) {
        if (contains_the_pattern(BUFFER, PATTERN) == 0) {
            fprintf(stdout, "%s", BUFFER); // so we are priting directly no intermediate buffer
            lines_matched += 1;
        }
    }
   
    if (lines_matched > 0) return 0;
    return 1; // did not matched anything
}

int contains_the_pattern(char *curr_line, char *pattern) { 
    /* Hello this is the pattern matchin example -- GREP "ern" */
    /* --------------------->||| */
    // TODO: Optimize this by finding the length first and then doing this
    int pattern_n = strlen(pattern);
    char curr_string_to_match_og[pattern_n]; // +1 because the strcpy copies the +1
    while (*curr_line != '\0') {
        snprintf(curr_string_to_match_og, pattern_n + 1, "%s", curr_line++);
        int og_string_cmp = strcmp(curr_string_to_match_og, pattern);
        if (ignore_case == 0 && og_string_cmp != 0) {
            char curr_string_to_match_inlower[pattern_n];
            strcpy(curr_string_to_match_inlower, curr_string_to_match_og);
            string_to_lower(curr_string_to_match_inlower);
            if (strcmp(curr_string_to_match_inlower, pattern) == 0) return 0;
        } else if (og_string_cmp == 0) return 0;
    }
    return 1; // if did not find the pattern;
}


void string_to_lower(char *str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}
