#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ENTRIES 100
#define MAX_KEY_VALUE 64
#define MAX_VALUE_VALUE 256
#define MAX_LINE_LENGTH 512

typedef struct {
    char key[MAX_KEY_VALUE];
    char value[MAX_VALUE_VALUE];
} entry;

int string_length(const char *s);
bool is_string_equal(const char *s1,const char *s2);
int set_entry(entry entries[], int *count, const char *key, const char *value);
int find_entry(const entry entries[], int count, const char *key);
int delete_entry(entry entries[], int *count, const char *key);
int is_empty(entry entries[], int *count);
char *string_copy(char *dst, char *src);


int main(void) {
    char line[MAX_LINE_LENGTH], command[MAX_LINE_LENGTH], key[MAX_LINE_LENGTH], value[MAX_LINE_LENGTH];
    entry entries[MAX_ENTRIES];

    printf("actions: \n");
    printf("- SET <key> <value> \n");
    printf("- GET <key> \n");
    printf("- DEL <key> \n");
    printf("- COUNT \n");
    printf("- EXIT \n");
    printf("- MAN <key > \n");
    printf("$ ");

    char *state = fgets(line, sizeof(line), stdin);
    if(state == NULL) {
        printf("bye\n");
        return 0;
    }

    int arg_count = sscanf(line, "%s %s %s", command, key, value);
    printf("command: %s key:  %s value: %s argc: %d\n", command, key, value, arg_count);

    // sirayla command, key, value ve arguement count sayiliyor

    if(is_string_equal(command, "SET")) {
        if(arg_count < 3) {
            printf("invalid usage, use MAN SET to learn the usage.\n");
        }
    } else if(is_string_equal(command, "GET")) {
        printf("test get\n");
    } else if(is_string_equal(command, "DEL")) {
        printf("test del\n");
    } else if(is_string_equal(command, "COUNT")) {
        printf("test count\n");
    } else if(is_string_equal(command, "EXIT")) {
        printf("bye\n");
        return 0;
    } else if(is_string_equal(command, "MAN")) {
        printf("test man\n");
    }

  

    return 0;
}

int string_length(const char *s) {
    for (int i = 0; i < MAX_LINE_LENGTH; i++) {
        if (s[i] == '\0') {
            return i;
        }
    }
    return -1;
}

bool is_string_equal(const char *s1,const char *s2) {
    int s1_size = string_length(s1);
    int s2_size = string_length(s2);

    if(s1_size == s2_size) {
        for(int i = 0; i <= s1_size; i++) {
            if(s1[i] == s2[i]) {
                continue;
            } else {
                return false;
            }
        }
        return true;
    }

    return false;
}

char *string_copy(char *dst, char *src) {
    for(int i = 0; i < string_length(src) + 1; i++) {
        dst[i] = src[i];
    }

    return dst;
}

// latest index'i nasi buluruz?
// entries[i] null olana kadar gidicen yani
int set_entry(entry entries[], int *count, const char *key, const char *value) {
    if(*count == MAX_ENTRIES) {
        printf("db is full!\n");
        return -1;
    } else {
        string_copy(entries[*count].key, key);
        string_copy(entries[*count].value, value);
        return 0;
    }
}
