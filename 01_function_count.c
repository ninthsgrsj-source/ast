#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "json_c.c"

int main(void)
{
    FILE *fp;
    int c;

    fp = fopen("ast.json", "r");

    if(fp == NULL){
        printf("fail\n");
        return 0;
    }
    else{
        printf("success\n");
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    rewind(fp);

    char *buffer = (char *)malloc(file_size + 1);

    if(buffer == NULL){
        printf("Memory allocation failure\n");
        fclose(fp);
        return 0;
    }

    int count = 0;

    while((c = fgetc(fp)) != EOF){
        buffer[count++] = c;
    }

    buffer[count] = '\0';

    fclose(fp);

    json_value json = json_create(buffer);

    json_value ext = json_get(json, "ext");

    int ext_size = json_len(ext);
    int func_count = 0;

    for(int i = 0; i < ext_size; i++)
    {
        json_value node = json_get(ext, i);

        char *type = json_get_string(node, "_nodetype");

        if(strcmp(type, "FuncDef")==0)
        {
            func_count++;
        }
    }

    printf("Number of functions : %d\n", func_count);

    json_free(json);
    free(buffer);

    return 0;
}