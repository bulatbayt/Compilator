
#include "utils.h"
#include "tree.h"

char* Read_File (const char* filename)
{
    FILE* file = fopen (filename, "rb");
    if (file == NULL)
        return NULL;

    fseek (file, 0, SEEK_END);
    long size = ftell (file);
    fseek (file, 0, SEEK_SET);

    if (size < 0)
    {
        fclose (file);
        return NULL;
    }

    char* buffer = (char*) calloc ((size_t) size + 1, sizeof (char));
    if (buffer == NULL)
    {
        fclose (file);
        return NULL;
    }

    size_t got = fread (buffer, sizeof (char), (size_t) size, file);
    buffer[got] = '\0';

    fclose (file);
    return buffer;
}

int                   ReadFromFile            (const char* name_file, char** buffer)
{
    FILE* data_info = fopen(name_file, "r");

    if (data_info == NULL)
    {
        return -1; 
    }

    int file_dis = fileno(data_info);
    struct stat stat_file;
    fstat(file_dis, &stat_file);
    size_t size_file = stat_file.st_size;

    *buffer = (char*) calloc(size_file + 1, sizeof(char)); 
    fread(*buffer, sizeof(char), size_file, data_info); 
    
    fclose(data_info);

    return (int)size_file;
}

void                  SkipSpace               (char **ptr)
{
    while (isspace((unsigned char)**ptr))
        (*ptr)++;
}

