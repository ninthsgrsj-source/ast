#include <stdio.h>

void save_int(char *p, int n){
    p[0] = n;
    p[1] = n >> 8;
    p[2] = n >> 16;
    p[3] = n >> 24;
}

int sym_lookup(char *s){
    int t = 0;
    int current_symbol =0;

    while(t <= table_pos - 1)
        i = 0;

        while (s[i]==table[t] & s[i]!=0)
        {
            i = i + 1;
            t = t + 1;
        }
    
        if (s[i]== table[t])
        {
            current_symbol = t;
        } 
        
        while (table[t] != 0)
        {
            t = t+1;
        }

        t = t + 6

    return current_symbol;
}

int sym_declare(char *s, int type, int value){
    int t = table_pos;
    i = 0;

    while (s[i] != 0 ){
        if (table_size <= t + 10){
            int x = t + 10 << 1;
            table = my_realloc(table, table_size, x);
            table_size = x;
        }

        table[t] = s[i];
        i = i + 1;
        t = t + 1;
    }

    table[t] = 0;
    table[t + 1] = type;

    save_int((table + t) + 2, value);

    table_pos = t + 6;
}

void emit(int n, char *s){
    i = 0;

    if (code_size <= (codepos + n)){
        codepos + n << 1;
        int x;
        code = my_realloc(code, code_size, x);
        code_size = x;
    }
    
    while(i <= n-1){
        code[codepos] = s[i];
        codepos = codepos + 1;
        i = i + 1;
    }
}