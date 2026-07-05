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

    int int_count = 0;
    int void_count = 0;
    int char_count = 0;
    int float_count = 0;
    int double_count = 0;

    for(int i = 0; i < ext_size; i++)
    {
        json_value node = json_get(ext, i);

        char *nodetype = json_get_string(node, "_nodetype");

        if(strcmp(nodetype, "FuncDef") == 0)
        {
            json_value decl = json_get(node, "decl");

            json_value funcdecl = json_get(decl, "type");
            json_value type = json_get(funcdecl, "type");

            int pointer = 0;

            if(strcmp(json_get_string(type, "_nodetype"), "PtrDecl") == 0)
            {
                pointer = 1;
                type = json_get(type, "type");
            }

            json_value identifiertype = json_get(type, "type");
            json_value names = json_get(identifiertype, "names");

            char *return_type = json_get_string(names, 0);

            if(pointer)
            {
                printf("%s *\n", return_type);

                if(strcmp(return_type, "char") == 0)
                    char_count++;
            }
            else
            {
                printf("%s\n", return_type);

                if(strcmp(return_type, "int") == 0)
                    int_count++;

                else if(strcmp(return_type, "void") == 0)
                    void_count++;

                else if(strcmp(return_type, "float") == 0)
                    float_count++;

                else if(strcmp(return_type, "double") == 0)
                    double_count++;
            }
        }
    }
    printf("\n===== Return Type Count =====\n");

    printf("int    : %d\n", int_count);
    printf("void   : %d\n", void_count);
    printf("char * : %d\n", char_count);
    printf("float  : %d\n", float_count);
    printf("double : %d\n", double_count);

    json_free(json);
    free(buffer);

    return 0;
}