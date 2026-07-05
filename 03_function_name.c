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

    printf("===== Function Return Type =====\n\n");

    for(int i = 0; i < ext_size; i++)
    {
        json_value node = json_get(ext, i);

        char *nodetype = json_get_string(node, "_nodetype");

        if(strcmp(nodetype, "FuncDef") == 0)
        {
            json_value decl = json_get(node, "decl");

            char *func_name = json_get_string(decl, "name");

            json_value funcdecl = json_get(decl, "type");
            json_value type = json_get(funcdecl, "type");

            int pointer = 0;

            if(strcmp(json_get_string(type, "_nodetype"), "PtrDecl") == 0)
            {
                pointer = 1;
                type = json_get(type, "type");
            }

            json_value typedecl = type;
            json_value identifiertype = json_get(typedecl, "type");
            json_value names = json_get(identifiertype, "names");

            char *return_type = json_get_string(names, 0);

            if(pointer)
                printf("%s : %s *\n", func_name, return_type);
            else
                printf("%s : %s\n", func_name, return_type);
        }
    }

    json_free(json);
    free(buffer);

    return 0;
}