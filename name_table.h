#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define START_SIZE 8

struct Name 
{
    char* name;
    int address;
};

struct NameTable 
{
    struct Name* data;
    size_t size;
    size_t capacity;
};

int NameTable_Ctor       (struct NameTable* new_table, size_t capacity);
int NameTable_Dtor       (struct NameTable* new_table);

uint32_t Crc32           (const char* s);

int NameTable_Find   (const struct NameTable* table, const char* name);
int NameTable_Insert (struct NameTable* table, const char* name);
int NameTable_Resize (struct NameTable* table);