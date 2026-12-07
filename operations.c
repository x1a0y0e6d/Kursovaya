// Полянский Владимир, бТИИ-251
// База данных "Веб-сервисы"
// Этот файл содержит функции обработки данных:
// поиск, сортировка, работа с файлами, тестовое заполнение,
// вспомогательные преобразования enum в строку.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "webservice.h"

// Одиночный поиск по категории
int searchByCategory(Database* db, int* found_count) {
    if (db->count == 0) return 0;

    int cat;
    printf("Введите категорию (0-Облачный, 1-Соцсеть, 2-Поисковик, 3-Стриминг, 4-Образование): ");
    if (scanf("%d", &cat) != 1 || cat < 0 || cat > 4) {
        while (getchar() != '\n');
        *found_count = 0;
        return 1;
    }
    while (getchar() != '\n');

    printf("\n=== РЕЗУЛЬТАТЫ ПОИСКА ПО КАТЕГОРИИ %s ===\n", categoryToString((ServiceCategory)cat));
    *found_count = 0;
    for (int i = 0; i < db->count; i++) {
        if (db->items[i].category == (ServiceCategory)cat) {
            printf("\n--- %s ---\n", db->items[i].name);
            printf("Домен: %s\n", db->items[i].domain);
            printf("Телефон: %s\n", db->items[i].phone);
            printf("Email: %s\n", db->items[i].email);
            printf("Поддержка: %s\n", supportToString(db->items[i].support));
            printf("Рейтинг: %.1f\n", db->items[i].rating);
            printf("API: %d\n", db->items[i].api_count);
            (*found_count)++;
        }
    }
    return 1;
}

// Комбинированный поиск: уровень поддержки + рейтинг >= заданного
int searchBySupportAndRating(Database* db, int* found_count) {
    if (db->count == 0) return 0;

    int supp;
    float min_rating;
    printf("Введите уровень поддержки (0-Низкий, 1-Средний, 2-Высокий, 3-Круглосуточный): ");
    if (scanf("%d", &supp) != 1 || supp < 0 || supp > 3) {
        while (getchar() != '\n');
        *found_count = 0;
        return 1;
    }
    printf("Введите минимальный рейтинг (0.0-5.0): ");
    if (scanf("%f", &min_rating) != 1) {
        while (getchar() != '\n');
        *found_count = 0;
        return 1;
    }
    while (getchar() != '\n');

    printf("\n=== ПОИСК: Поддержка %s, рейтинг >= %.1f ===\n",
        supportToString((SupportLevel)supp), min_rating);
    *found_count = 0;
    for (int i = 0; i < db->count; i++) {
        if (db->items[i].support == (SupportLevel)supp && db->items[i].rating >= min_rating) {
            printf("\n--- %s ---\n", db->items[i].name);
            printf("Домен: %s\n", db->items[i].domain);
            printf("Категория: %s\n", categoryToString(db->items[i].category));
            printf("Рейтинг: %.1f\n", db->items[i].rating);
            printf("API: %d\n", db->items[i].api_count);
            (*found_count)++;
        }
    }
    return 1;
}

// Функция сравнения для qsort: домен -> категория -> рейтинг (убывание)
int compare(const void* a, const void* b) {
    const WebService* sa = (const WebService*)a;
    const WebService* sb = (const WebService*)b;
    int cmp = strcmp(sa->domain, sb->domain);
    if (cmp != 0) return cmp;
    if (sa->category != sb->category) return sa->category - sb->category;
    if (sa->rating > sb->rating) return -1;
    if (sa->rating < sb->rating) return 1;
    return 0;
}

// Сортировка
int sortServices(Database* db) {
    if (db->count == 0) return 0;
    qsort(db->items, db->count, sizeof(WebService), compare);
    return 1;
}

// Сохранение в файл
int saveToFile(Database* db, const char* fname) {
    if (db->count == 0) return 0;

    FILE* f = fopen(fname, "wt");
    if (!f) return -1;

    fprintf(f, "%d\n", db->count);
    for (int i = 0; i < db->count; i++) {
        fprintf(f, "%s\n%s\n%s\n%s\n%d\n%d\n%.1f\n%d\n",
            db->items[i].name,
            db->items[i].domain,
            db->items[i].phone,
            db->items[i].email,
            db->items[i].category,
            db->items[i].support,
            db->items[i].rating,
            db->items[i].api_count);
    }
    fclose(f);
    return 1;
}

// Загрузка из файла
int loadFromFile(Database* db, const char* fname, int* loaded) {
    FILE* f = fopen(fname, "rt");
    if (!f) return -1;

    int count;
    if (fscanf(f, "%d\n", &count) != 1) {
        fclose(f);
        return -2;
    }
    if (count > MAX_SERVICES) {
        fclose(f);
        return -3;
    }

    db->count = count;
    *loaded = 0;
    for (int i = 0; i < db->count; i++) {
        if (!fgets(db->items[i].name, sizeof(db->items[i].name), f)) break;
        db->items[i].name[strcspn(db->items[i].name, "\n")] = '\0';
        if (!fgets(db->items[i].domain, sizeof(db->items[i].domain), f)) break;
        db->items[i].domain[strcspn(db->items[i].domain, "\n")] = '\0';
        if (!fgets(db->items[i].phone, sizeof(db->items[i].phone), f)) break;
        db->items[i].phone[strcspn(db->items[i].phone, "\n")] = '\0';
        if (!fgets(db->items[i].email, sizeof(db->items[i].email), f)) break;
        db->items[i].email[strcspn(db->items[i].email, "\n")] = '\0';
        if (fscanf(f, "%d\n", (int*)&db->items[i].category) != 1) break;
        if (fscanf(f, "%d\n", (int*)&db->items[i].support) != 1) break;
        if (fscanf(f, "%f\n", &db->items[i].rating) != 1) break;
        if (fscanf(f, "%d\n", &db->items[i].api_count) != 1) break;
        (*loaded)++;
    }
    fclose(f);
    return 1;
}

// Тестовое заполнение (ровно 5 записей)
int testFill(Database* db, int* filled) {
    srand((unsigned)time(NULL));
    const char* names[] = { "Яндекс", "Google", "VK", "Okko", "Кинопоиск" };
    const char* domains[] = { "yandex.ru", "google.com", "vk.com", "okko.tv", "kinopoisk.ru" };
    const char* phones[] = { "88001000101", "88005553535", "84951234567", "88002000600", "84957891234" };
    const char* emails[] = { "support@ya.ru", "help@google.com", "support@vk.com", "info@okko.tv", "support@kinopoisk.ru" };

    int count = 5;
    if (count > MAX_SERVICES) count = MAX_SERVICES;
    db->count = count;

    for (int i = 0; i < db->count; i++) {
        strcpy(db->items[i].name, names[i]);
        strcpy(db->items[i].domain, domains[i]);
        strcpy(db->items[i].phone, phones[i]);
        strcpy(db->items[i].email, emails[i]);
        db->items[i].category = (ServiceCategory)(rand() % 5);
        db->items[i].support = (SupportLevel)(rand() % 4);
        db->items[i].rating = (float)(rand() % 50) / 10.0f;
        db->items[i].api_count = rand() % 100;
    }
    *filled = db->count;
    return 1;
}

// Преобразование категории в строку
const char* categoryToString(ServiceCategory c) {
    switch (c) {
    case CLOUD:     return "Облачный сервис";
    case SOCIAL:    return "Социальная сеть";
    case SEARCH:    return "Поисковик";
    case STREAMING: return "Стриминг";
    case EDUCATION: return "Образование";
    default:        return "Неизвестно";
    }
}

// Преобразование уровня поддержки в строку
const char* supportToString(SupportLevel s) {
    switch (s) {
    case LOW:             return "Низкий";
    case MEDIUM:          return "Средний";
    case HIGH:            return "Высокий";
    case ROUND_THE_CLOCK: return "Круглосуточный";
    default:              return "Неизвестно";
    }
}