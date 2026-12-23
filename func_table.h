#ifndef FUNC_TABLE_H
#define FUNC_TABLE_H

#include <stddef.h>

struct Function
{
    char* name;
    int label;
    size_t param_count;
};

struct FuncTable
{
    struct Function* data;
    size_t size;
    size_t capacity;
};

enum FuncTableResult
{
    FUNC_TABLE_OK = 0,
    FUNC_TABLE_ERROR = -1,
    FUNC_TABLE_DUPLICATE = -2
};

int FuncTable_Ctor(struct FuncTable* table, size_t capacity);
void FuncTable_Dtor(struct FuncTable* table);
const struct Function* FuncTable_Find(const struct FuncTable* table, const char* name);
int FuncTable_Insert(struct FuncTable* table, const char* name, int label, size_t param_count);
int FuncTable_Resize(struct FuncTable* table);

#endif
