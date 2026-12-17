#include <stdio.h>
#include <assert.h>
#include "name_table.h"

int main()
{
    struct NameTable table = {0};

    int res = NameTable_Ctor(&table, 8);
    assert(res == 0);

    int address_1 = 0;

    int address = NameTable_Insert(&table, "luffy");
    printf("luffy: %u\n", Crc32("luffy") % 8);
    printf("zoro: %u\n", Crc32("zoro") % 8);
    printf("nami: %u\n", Crc32("nami") % 8);
    printf("sanji: %u\n", Crc32("sanji") % 8);
    printf("robin: %u\n", Crc32("robin") % 8);

    address_1 = NameTable_Insert (&table, "zoro");

    assert (address != address_1);

    NameTable_Dtor(&table);

    printf("All tests passed!\n");

    return 0;
}