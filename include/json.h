#ifndef JSON_H
#define JSON_H

#include "vec.h"

typedef enum {
    JSON_NULL,
    JSON_NUMBER,
    JSON_STRING,
    JSON_ARRAY,
    JSON_OBJECT
} json_type;

typedef struct json_value json_value;

typedef struct {
    char* key;
    json_value* value;
} json_pair;

struct json_value {
    json_type type;

    union {
        double number;
        char* string;

        struct {
            json_value** items;
        } array;

        struct {
            json_pair** pairs;
        } object;
    };
};

json_value* json_parse(const char** p);
void json_print_root(json_value* v);

#endif