#include "name_table.h"



int NameTable_Ctor(struct NameTable* new_table, size_t capacity)
{
    new_table->size = 0;
    new_table->capacity = 0;
    new_table->data = NULL;

    if (capacity == 0)
        return 1;

    new_table->data = calloc(capacity, sizeof(struct Name));

    if (new_table->data == NULL)
        return 1;

    new_table->capacity = capacity;

    return 0;
}

int NameTable_Dtor(struct NameTable* new_table)
{
    for (size_t i = 0; i < new_table->capacity; i++)
    {
        if (new_table->data[i].name != NULL)
            free (new_table->data[i].name);
    }
    new_table->size = 0;
    new_table->capacity = 0;

    free (new_table->data);
    new_table->data = NULL;
}

unsigned int Crc32           (const char* s)
{
    unsigned int crc = 0xFFFFFFFF;
    
    while (*s != '\0')
    {
        crc ^= (unsigned char)*s;
        for (int i = 0; i < 8; i++)
        {
            if (crc & 1)
            {
                crc = (crc >> 1) ^ 0xEDB88320;
            }
            else
            {
                crc = crc >> 1;
            }
        }
        s++;
    }
    return crc ^ 0xFFFFFFFF;
}

int NameTable_Find(const struct NameTable* table, const char* name)
{
    if (table->capacity == 0)
        return -1;

    size_t index = Crc32(name) % table->capacity;

    for (size_t i = 0; i < table->capacity; i++)
    {
        if (table->data[index].name == NULL)
            return -1;
        
        if (strcmp (name, table->data[index].name) == 0)
            return table->data[index].address;

        index = (index + 1) % table->capacity;
    }


    return -1;
}

int NameTable_Insert(struct NameTable* table, const char* name)
{
    if (table->capacity == 0)
        return -1;

    int address = NameTable_Find(table, name);

    if (address != -1)
        return address;

    if ((double)(table->size + 1) / table->capacity > 0.7)
    {
        if (NameTable_Resize(table) != 0)
            return -1;
    }

    size_t index = Crc32(name) % table->capacity;

    for (size_t i = 0; i < table->capacity; i++)
    {
        if (table->data[index].name == NULL)
        {
            table->data[index].name = calloc(strlen(name) + 1,
                                             sizeof(char));

            if (table->data[index].name == NULL)
                return -1;

            strcpy(table->data[index].name, name);

            table->data[index].address = table->size;
            table->size++;

            return table->data[index].address;
        }

        index = (index + 1) % table->capacity;
    }

    return -1;
}


int NameTable_Resize(struct NameTable* table)
{
    if (table->capacity == 0 ||
        table->capacity > SIZE_MAX / 2)
        return 1;

    size_t new_capacity = table->capacity * 2;

    struct NameTable new_table = {0};

    int res = NameTable_Ctor(&new_table, new_capacity);

    if (res != 0)
        return 1;

    for (size_t i = 0; i < table->capacity; i++)
    {
        if (table->data[i].name != NULL)
        {
            size_t index = Crc32(table->data[i].name)
                           % new_capacity;

            for (size_t j = 0; j < new_capacity; j++)
            {
                if (new_table.data[index].name != NULL)
                {
                    index = (index + 1) % new_capacity;
                }
                else
                {
                    new_table.data[index] = table->data[i];
                    new_table.size++;
                    break;
                }
            }
        }
    }

    free(table->data);

    table->data = new_table.data;
    table->capacity = new_table.capacity;
    table->size = new_table.size;

    return 0;
}