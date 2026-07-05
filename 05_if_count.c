#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "json_c.c"

int count_if(json_value v)
{
    int count = 0;

    if(v.type == JSON_OBJECT)
    {
        json_object *obj = (json_object *)(v.value);

        for(int i = 0; i <= obj->last_index; i++)
        {
            if(strcmp(obj->keys[i], "_nodetype") == 0
               && obj->values[i].type == JSON_STRING
               && strcmp((char *)(obj->values[i].value), "If") == 0)
            {
                count++;
            }
        }

        for(int i = 0; i <= obj->last_index; i++)
        {
            count += count_if(obj->values[i]);
        }
    }
    else if(v.type == JSON_ARRAY)
    {
        json_array *arr = (json_array *)(v.value);

        for(int i = 0; i <= arr->last_index; i++)
        {
            count += count_if(arr->values[i]);
        }
    }
    return count;
}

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

    printf("===== Function If-Condition Count =====\n\n");

    for(int i = 0; i < ext_size; i++)
    {
        json_value node = json_get(ext, i);

        char *nodetype = json_get_string(node, "_nodetype");

        if(strcmp(nodetype, "FuncDef") == 0)
        {
            json_value decl = json_get(node, "decl");

            char *func_name = json_get_string(decl, "name");

            json_value body = json_get(node, "body");

            int if_count = count_if(body);

            printf("%s : %d\n", func_name, if_count);
        }
    }

    json_free(json);
    free(buffer);

    return 0;
}
