// Полянский Владимир, бТИИ-251
// База данных "Веб-сервисы"

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "webservice.h"

int main() {
    system("chcp 1251 > nul");
    printf("\n============================================\n");
    printf("  ПРОГРАММА 'БАЗА ДАННЫХ ВЕБ-СЕРВИСОВ'\n");
    printf("============================================\n\n");

    Database db;
    db.count = 0;

    char fname[20] = "webservices.txt";
    int choice, result;

    do {
        menu();
        printf("Ваш выбор: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        }
        else {
            while (getchar() != '\n');
        }

        switch (choice) {
        case 1:
            result = showAll(&db);
            if (result == 0) printf("\nНет записей для отображения.\n");
            break;

        case 2:
            result = addRecord(&db);
            if (result == -1)      printf("Достигнут максимум записей (%d)!\n", MAX_SERVICES);
            else if (result == 1)  printf("Сервис успешно добавлен!\n");
            else                   printf("Ошибка ввода данных!\n");
            break;

        case 3:
            result = editRecord(&db);
            if (result == 0)       printf("Нет записей для редактирования.\n");
            else if (result == -1) printf("Неверный номер записи!\n");
            else if (result == 1)  printf("Запись обновлена!\n");
            break;

        case 4: {
            int found_count = 0;
            result = searchByCategory(&db, &found_count);
            if (result == 0)           printf("Нет записей для поиска.\n");
            else if (found_count == 0) printf("Сервисы данной категории не найдены.\n");
            else                       printf("\nНайдено записей: %d\n", found_count);
            break;
        }

        case 5: {
            int found_count = 0;
            result = searchBySupportAndRating(&db, &found_count);
            if (result == 0)           printf("Нет записей для поиска.\n");
            else if (found_count == 0) printf("Подходящих сервисов не найдено.\n");
            else                       printf("\nНайдено записей: %d\n", found_count);
            break;
        }

        case 6:
            result = sortServices(&db);
            if (result == 0) printf("Нет записей для сортировки.\n");
            else             printf("Сортировка выполнена!\n");
            break;

        case 7:
            result = saveToFile(&db, fname);
            if (result == 0)       printf("Нет данных для сохранения.\n");
            else if (result == -1) printf("Ошибка открытия файла для записи!\n");
            else                   printf("Данные сохранены в файл '%s'\n", fname);
            break;

        case 8: {
            int loaded = 0;
            result = loadFromFile(&db, fname, &loaded);
            if (result == -1)      printf("Файл '%s' не найден.\n", fname);
            else if (result == -2) printf("Ошибка чтения файла!\n");
            else if (result == -3) printf("Файл содержит слишком много записей, увеличьте MAX_SERVICES.\n");
            else                   printf("Загружено %d записей из файла '%s'\n", loaded, fname);
            break;
        }

        case 9: {
            int filled = 0;
            result = testFill(&db, &filled);
            if (result == 1) printf("База данных заполнена %d тестовыми записями.\n", filled);
            break;
        }

        case 0:
            printf("До свидания!\n");
            break;

        default:
            printf("Неверный ввод! Попробуйте снова.\n");
        }
    } while (choice != 0);

    return 0;
}