#define HORSE_FILE_H

#include <stdio.h>

struct horse {
    int id;
    char name[32];
    int age;
    int female;
    int win_cnt;
    int racing_cnt;
    struct horse *next;
};

enum SearchField {
    SEARCH_BY_ID = 1,
    SEARCH_BY_NAME = 2,
    SEARCH_BY_AGE = 3,
    SEARCH_BY_FEMALE = 4
};


void menu();
struct horse* load_from_file(const char *path);
void input_horse(struct horse *h);
void save_to_file(const char *path, struct horse *head);
void print_all(struct horse *head);
void search_horses(struct horse *head);
struct horse* add_horse(struct horse *head);
struct horse* delete_horse(struct horse *head);
void edit_horse(struct horse *head);
void free_list(struct horse *head);
