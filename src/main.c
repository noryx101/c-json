#include <stdio.h>
#include "../include/json.h"

int main()
{
    const char* text =
        "{\"name\":\"c-json\",\"tags\":[\"c\",\"parser\"],\"version\":1}";

    const char* p = text;

    json_value* root = json_parse(&p);

    printf("Parsed JSON successfully\n\n");

    json_print_root(root);

    return 0;
}