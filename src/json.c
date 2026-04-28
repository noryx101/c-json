#include "../include/json.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ---------------- utils ----------------

static void skip_ws(const char** p)
{
    while (**p == ' ' || **p == '\n' || **p == '\t' || **p == '\r')
        (*p)++;
}

// ---------------- forward ----------------

json_value* json_parse(const char** p);

// ---------------- string ----------------

static char* parse_string(const char** p)
{
    (*p)++; // "

    const char* start = *p;

    while (**p && **p != '"')
        (*p)++;

    size_t len = *p - start;

    char* s = malloc(len + 1);
    memcpy(s, start, len);
    s[len] = 0;

    if (**p == '"')
        (*p)++;

    return s;
}

// ---------------- number ----------------

static double parse_number(const char** p)
{
    char* end;
    double v = strtod(*p, &end);
    *p = end;
    return v;
}

// ---------------- array ----------------

static json_value* parse_array(const char** p)
{
    json_value* v = malloc(sizeof(json_value));
    v->type = JSON_ARRAY;
    v->array.items = vector_create();

    (*p)++; // [

    while (**p && **p != ']')
    {
        skip_ws(p);

        if (**p == ',') { (*p)++; continue; }

        vector_add(&v->array.items, json_parse(p));
    }

    if (**p == ']') (*p)++;

    return v;
}

// ---------------- object ----------------

static json_value* parse_object(const char** p)
{
    json_value* v = malloc(sizeof(json_value));
    v->type = JSON_OBJECT;
    v->object.pairs = vector_create();

    (*p)++; // {

    while (**p && **p != '}')
    {
        skip_ws(p);

        if (**p == ',') { (*p)++; continue; }

        json_pair* pair = malloc(sizeof(json_pair));

        pair->key = parse_string(p);

        skip_ws(p);

        if (**p == ':') (*p)++;

        pair->value = json_parse(p);

        vector_add(&v->object.pairs, pair);
    }

    if (**p == '}') (*p)++;

    return v;
}

// ---------------- main parser ----------------

json_value* json_parse(const char** p)
{
    skip_ws(p);

    if (**p == '{') return parse_object(p);
    if (**p == '[') return parse_array(p);

    if (**p == '"')
    {
        json_value* v = malloc(sizeof(json_value));
        v->type = JSON_STRING;
        v->string = parse_string(p);
        return v;
    }

    if (isdigit(**p) || **p == '-')
    {
        json_value* v = malloc(sizeof(json_value));
        v->type = JSON_NUMBER;
        v->number = parse_number(p);
        return v;
    }

    return NULL;
}

// ---------------- printer ----------------

static void indent(int n)
{
    for (int i = 0; i < n; i++)
        printf("  ");
}

static void print_val(json_value* v, int level)
{
    if (!v) return;

    switch (v->type)
    {
        case JSON_STRING:
            printf("\"%s\"", v->string);
            break;

        case JSON_NUMBER:
            printf("%g", v->number);
            break;

        case JSON_ARRAY:
            printf("[\n");
            for (size_t i = 0; i < vector_size(v->array.items); i++)
            {
                indent(level + 1);
                print_val(v->array.items[i], level + 1);
                if (i + 1 < vector_size(v->array.items)) printf(",");
                printf("\n");
            }
            indent(level);
            printf("]");
            break;

        case JSON_OBJECT:
            printf("{\n");
            for (size_t i = 0; i < vector_size(v->object.pairs); i++)
            {
                json_pair* p = v->object.pairs[i];

                indent(level + 1);
                printf("\"%s\": ", p->key);
                print_val(p->value, level + 1);

                if (i + 1 < vector_size(v->object.pairs)) printf(",");
                printf("\n");
            }
            indent(level);
            printf("}");
            break;

        default:
            printf("null");
    }
}

void json_print_root(json_value* v)
{
    print_val(v, 0);
    printf("\n");
}