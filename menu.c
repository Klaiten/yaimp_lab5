#include <stdio.h>
#include <stdlib.h>
#include "horse_file.h"

void input_horse(struct horse *h) {
    while (1) {
        printf("Введите ID: ");
        if (scanf("%d", &h->id) != 1) {
            printf("Ошибка ввода. Введите число.\n");
            while (getchar() != '\n');
            continue;
        }

        printf("Введите кличку (без пробелов): ");
        scanf("%s", h->name);

        printf("Введите возраст: ");
        if (scanf("%d", &h->age) != 1) {
            printf("Ошибка ввода. Введите число.\n");
            while (getchar() != '\n');
            continue;
        }

        printf("Введите пол (1 - F / 0 - M): ");
        if ((scanf("%d", &h->female) != 1) || (h->female != 0 && h->female != 1)) {
            printf("Ошибка ввода. Введите 0 или 1.\n");
            while (getchar() != '\n');
            continue;
        }

        printf("Введите количество побед: ");
        if (scanf("%d", &h->win_cnt) != 1) {
            printf("Ошибка ввода. Введите число.\n");
            while (getchar() != '\n');
            continue;
        }

        printf("Введите количество скачек: ");
        if (scanf("%d", &h->racing_cnt) != 1) {
            printf("Ошибка ввода. Введите число.\n");
            while (getchar() != '\n');
            continue;
        }

        break;
    }
}

void menu(void) {
    const char *db_path = "database.txt";
    //int count = 0;
    struct horse *horses = load_from_file(db_path);

    while (1) {
        printf("\n=== МЕНЮ ИППОДРОМА ===\n");
        printf("1. Вывести все записи\n");
        printf("2. Добавить запись\n");
        printf("3. Удалить запись\n");
        printf("4. Редактировать запись\n");
        printf("5. Поиск записи\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");

        int choice;
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода. Пожалуйста, введите число.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                print_all(horses);
                break;
            case 2:
                horses = add_horse(horses);
                save_to_file(db_path, horses);
                break;
            case 3:
                horses = delete_horse(horses);
                save_to_file(db_path, horses);
                break;
            case 4:
                edit_horse(horses);
                save_to_file(db_path, horses);
                break;
            case 5:
                search_horses(horses);
                break;
            case 0:
                save_to_file(db_path, horses);
                free(horses); // Освобождаем динамическую память
                printf("Данные сохранены. Выход из программы.\n");
                return;
            default:
                printf("Неверный выбор. Введите число от 0 до 5.\n");
        }
    }
}
