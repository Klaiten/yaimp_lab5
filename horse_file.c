#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "horse_file.h"

// создание нового узла списка
struct horse* create_node(struct horse data) {
    struct horse *new_node = (struct horse*)malloc(sizeof(struct horse));
    if (new_node == NULL) {
        printf("Ошибка выделения памяти!\n");
        return NULL;
    }
    *new_node = data;
    new_node->next = NULL;
    return new_node;
}

// чтение записей
struct horse* load_from_file(const char *path) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) return NULL;

    struct horse *head = NULL;
    struct horse *tail = NULL;
    struct horse temp;

    while (fscanf(fp, "%d %s %d %d %d %d",
                  &temp.id, temp.name, &temp.age,
                  &temp.female, &temp.win_cnt, &temp.racing_cnt) == 6) {
        struct horse *new_node = create_node(temp);
        if (new_node == NULL) break;

        if (head == NULL) {
            head = new_node;
            tail = new_node;
        } else {
            tail->next = new_node;
            tail = new_node;
        }
    }

    fclose(fp);
    return head;
}

// запись списка в файл
void save_to_file(const char *path, struct horse *head) {
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        printf("Ошибка открытия файла для записи!\n");
        return;
    }

    struct horse *curr = head;
    while (curr != NULL) {
        fprintf(fp, "%d %s %d %d %d %d\n",
                curr->id, curr->name, curr->age,
                curr->female, curr->win_cnt, curr->racing_cnt);
        curr = curr->next;
    }

    fclose(fp);
}

// вывод БД
void print_all(struct horse *head) {
    if (head == NULL) {
        printf("База данных пуста.\n");
        return;
    }

    printf("\nID\tКличка\t\tВозраст\tПол\tПобеды\tСкачки\n");
    struct horse *curr = head;
    while (curr != NULL) {
        printf("%d\t%s\t\t%d\t%d\t%d\t%d\n",
               curr->id, curr->name, curr->age,
               curr->female, curr->win_cnt, curr->racing_cnt);
        curr = curr->next;
    }
}

// поиск по выбранному полю
void search_horses(struct horse *head) {
    if (head == NULL) {
        printf("База данных пуста.\n");
        return;
    }

    int field;
    printf("Искать по: 1 - ID, 2 - Кличке, 3 - Возрасту: ");
    if (scanf("%d", &field) != 1) {
        while (getchar() != '\n');
        printf("Ошибка ввода.\n");
        return;
    }

    int target_int = 0;
    char target_name[32] = "";

    if (field == SEARCH_BY_ID) {
        printf("Введите ID: ");
        scanf("%d", &target_int);
    } else if (field == SEARCH_BY_NAME) {
        printf("Введите кличку: ");
        scanf("%s", target_name);
    } else if (field == SEARCH_BY_AGE) {
        printf("Введите возраст: ");
        scanf("%d", &target_int);
    } else {
        printf("Неверный критерий поиска.\n");
        return;
    }

    int found = 0;
    struct horse *curr = head;
    while (curr != NULL) {
        int match = 0;
        if (field == SEARCH_BY_ID && curr->id == target_int) match = 1;
        if (field == SEARCH_BY_NAME && strcmp(curr->name, target_name) == 0) match = 1;
        if (field == SEARCH_BY_AGE && curr->age == target_int) match = 1;

        if (match) {
            printf("Найдено: ID=%d | %s | Возраст: %d | Пол: %d | Побед: %d/%d\n",
                   curr->id, curr->name, curr->age,
                   curr->female, curr->win_cnt, curr->racing_cnt);
            found = 1;
        }
        curr = curr->next;
    }

    if (!found) {
        printf("Записи не найдены.\n");
    }
}

// добавление новой лошади в конец списка
struct horse* add_horse(struct horse *head) {
    struct horse new_h;
    input_horse(&new_h);

    struct horse *new_node = create_node(new_h);
    if (new_node == NULL) {
        return head;
    }

    if (head == NULL) {
        printf("Запись успешно добавлена!\n");
        return new_node;
    }

    struct horse *curr = head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = new_node;

    printf("Запись успешно добавлена!\n");
    return head;
}

// Удаление записи по ID
struct horse* delete_horse(struct horse *head) {
    if (head == NULL) {
        printf("База данных пуста.\n");
        return NULL;
    }

    int del_id;
    printf("Введите ID лошади для удаления: ");
    if (scanf("%d", &del_id) != 1) {
        while (getchar() != '\n');
        printf("Ошибка ввода.\n");
        return head;
    }

    struct horse *curr = head;
    struct horse *prev = NULL;

    while (curr != NULL) {
        if (curr->id == del_id) {
            if (prev == NULL) {
                // удаляем первый элемент (голову списка)
                head = curr->next;
            } else {
                // Перепривязываем указатель предыдущего элемента
                prev->next = curr->next;
            }
            free(curr);
            printf("Запись удалена.\n");
            return head;
        }
        prev = curr;
        curr = curr->next;
    }

    printf("Лошадь с ID %d не найдена.\n", del_id);
    return head;
}

// Редактирование записи по ID
void edit_horse(struct horse *head) {
    if (head == NULL) {
        printf("База данных пуста.\n");
        return;
    }

    int edit_id;
    printf("Введите ID лошади для редактирования: ");
    if (scanf("%d", &edit_id) != 1) {
        while (getchar() != '\n');
        printf("Ошибка ввода.\n");
        return;
    }

    struct horse *curr = head;
    while (curr != NULL) {
        if (curr->id == edit_id) {
            printf("Введите новые данные для лошади (ID %d):\n", edit_id);
            struct horse *saved_next = curr->next;
            input_horse(curr);
            curr->next = saved_next;
            printf("Запись обновлена!\n");
            return;
        }
        curr = curr->next;
    }

    printf("Лошадь с ID %d не найдена.\n", edit_id);
}

// освобождение всей памяти списка
void free_list(struct horse *head) {
    struct horse *curr = head;
    while (curr != NULL) {
        struct horse *temp = curr;
        curr = curr->next;
        free(temp);
    }
}

