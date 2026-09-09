#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

uint64
parse_hex(char *s)
{
    uint64 value = 0;

    if(s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
        s += 2;

    while(*s){
        char c = *s;
        uint64 digit;

        if(c >= '0' && c <= '9')
            digit = c - '0';
        else if(c >= 'a' && c <= 'f')
            digit = c - 'a' + 10;
        else if(c >= 'A' && c <= 'F')
            digit = c - 'A' + 10;
        else
            break;

        value = value * 16 + digit;
        s++;
    }

    return value;
}

int
main(int argc, char *argv[])
{
    if(argc != 2){
        fprintf(2, "usage: uvmlookup <virtual_address>\n");
        exit(1);
    }

    uint64 va = parse_hex(argv[1]);

    printf("=== OUC uvmlookup ===\n");
    printf("query VA     : 0x%lx\n", va);

    vmlookup(va);

    exit(0);
}