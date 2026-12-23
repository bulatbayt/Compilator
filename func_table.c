#include "func_table.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

unsigned int Crc32(const char* s);

static size_t FindSlot(const struct FuncTable* table, const char* name)
{
    size_t index = Crc32(name) % table->capacity;

    for (size_t i = 0; i < table->capacity; i++)
    {
        const char* current = table->data[index].name;

        if (current == NULL || strcmp(current, name) == 0)
            return index;

        index = (index + 1) % table->capacity;
    }

    return SIZE_MAX;
}

int FuncTable_Ctor(struct FuncTable* table, size_t capacity)
{
    if (table == NULL)
        return FUNC_TABLE_ERROR;

    *table = (struct FuncTable){0};

    if (capacity == 0 || capacity > SIZE_MAX / sizeof(*table->data))
        return FUNC_TABLE_ERROR;

    table->data = calloc(capacity, sizeof(*table->data));
    if (table->data == NULL)
        return FUNC_TABLE_ERROR;

    table->capacity = capacity;
    return FUNC_TABLE_OK;
}

void FuncTable_Dtor(struct FuncTable* table)
{
    if (table == NULL)
        return;

    for (size_t i = 0; i < table->capacity; i++)
        free(table->data[i].name);

    free(table->data);
    *table = (struct FuncTable){0};
}

const struct Function* FuncTable_Find(const struct FuncTable* table, const char* name)
{
    if (table == NULL || table->data == NULL || table->capacity == 0 || name == NULL)
        return NULL;

    size_t index = FindSlot(table, name);
    if (index == SIZE_MAX || table->data[index].name == NULL)
        return NULL;

    return &table->data[index];
}

int FuncTable_Resize(struct FuncTable* table)
{
    if (table == NULL || table->data == NULL || table->capacity > SIZE_MAX / 2)
        return FUNC_TABLE_ERROR;

    struct FuncTable expanded;
    if (FuncTable_Ctor(&expanded, table->capacity * 2) != FUNC_TABLE_OK)
        return FUNC_TABLE_ERROR;

    for (size_t i = 0; i < table->capacity; i++)
    {
        if (table->data[i].name == NULL)
            continue;

        size_t index = FindSlot(&expanded, table->data[i].name);
        if (index == SIZE_MAX)
        {
            free(expanded.data);
            return FUNC_TABLE_ERROR;
        }

        expanded.data[index] = table->data[i];
        expanded.size++;
    }

    free(table->data);
    *table = expanded;
    return FUNC_TABLE_OK;
}

int FuncTable_Insert(struct FuncTable* table, const char* name, int label, size_t param_count)
{
    if (table == NULL || table->data == NULL || table->capacity == 0 ||
        name == NULL || *name == '\0' || label < 0)
        return FUNC_TABLE_ERROR;

    size_t index = FindSlot(table, name);
    if (index != SIZE_MAX && table->data[index].name != NULL)
        return FUNC_TABLE_DUPLICATE;

    if ((double)(table->size + 1) / table->capacity > 0.7)
    {
        if (FuncTable_Resize(table) != FUNC_TABLE_OK)
            return FUNC_TABLE_ERROR;

        index = FindSlot(table, name);
    }

    if (index == SIZE_MAX)
        return FUNC_TABLE_ERROR;

    char* copy = malloc(strlen(name) + 1);
    if (copy == NULL)
        return FUNC_TABLE_ERROR;

    strcpy(copy, name);
    table->data[index] = (struct Function){copy, label, param_count};
    table->size++;

    return FUNC_TABLE_OK;
}
