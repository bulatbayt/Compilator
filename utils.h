#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <assert.h>
#include <limits.h>
#include <sys/stat.h>
#include <math.h>
#include <string.h>

#ifndef UTILS_H
#define UTILS_H



char*                 Read_File   (const char* filename);
int                   ReadFromFile            (const char* name_file, char** buffer);
void                  SkipSpace               (char **ptr);


#endif