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

    printf("===== Function Parameter =====\n\n");

    for(int i = 0; i < ext_size; i++)
    {
        json_value node = json_get(ext, i);

        char *nodetype = json_get_string(node, "_nodetype");

        if(strcmp(nodetype, "FuncDef") == 0)
        {
            json_value decl = json_get(node, "decl");

            char *func_name = json_get_string(decl, "name");

            printf("Function : %s\n", func_name);

            json_value funcdecl = json_get(decl, "type");
            json_value args = json_get(funcdecl, "args");

            if(json_get_type(args) == JSON_NULL)
            {
                continue;
            }

            json_value params = json_get(args, "params");
            int param_size = json_len(params);

            for(int j = 0; j < param_size; j++)
            {
                json_value param = json_get(params, j);
                char *param_name = json_get_string(param, "name");

                json_value type = json_get(param, "type");

                int pointer = 0;

                while(strcmp(json_get_string(type, "_nodetype"), "IdentifierType") != 0)
                {
                    if(strcmp(json_get_string(type, "_nodetype"), "PtrDecl") == 0)
                    {
                        pointer = 1;
                    }

                    type = json_get(type, "type");
                }

                json_value names = json_get(type, "names");

                char *param_type = json_get_string(names, 0);

                if(pointer)
                    printf("%s * %s\n", param_type, param_name);
                else
                    printf("%s %s\n", param_type, param_name);
            }

            printf("\n");
        }
    }

    json_free(json);
    free(buffer);

    return 0;
}