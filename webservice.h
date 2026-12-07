// Полянский Владимир, бТИИ-251
// База данных "Веб-сервисы"

#ifndef WEBSERVICE_H
#define WEBSERVICE_H

// Максимальный размер базы данных
#define MAX_SERVICES 100

// Перечисление категорий сервиса
typedef enum {
    CLOUD,
    SOCIAL,
    SEARCH,
    STREAMING,
    EDUCATION
} ServiceCategory;

// Перечисление уровня поддержки
typedef enum {
    LOW,
    MEDIUM,
    HIGH,
    ROUND_THE_CLOCK
} SupportLevel;

// Структура веб-сервиса
typedef struct {
    char name[50];
    char domain[50];
    char phone[20];
    char email[50];
    ServiceCategory category;
    SupportLevel support;
    float rating;
    int api_count;
} WebService;

// База данных: массив + счётчик
typedef struct {
    WebService items[MAX_SERVICES];
    int count;
} Database;

// Прототипы функций

// interface.c
void menu();
int  showAll(Database* db);
int  addRecord(Database* db);
int  editRecord(Database* db);

// operations.c
int  searchByCategory(Database* db, int* found_count);
int  searchBySupportAndRating(Database* db, int* found_count);
int  sortServices(Database* db);
int  saveToFile(Database* db, const char* fname);
int  loadFromFile(Database* db, const char* fname, int* loaded);
int  testFill(Database* db, int* filled);
int  compare(const void* a, const void* b);
const char* categoryToString(ServiceCategory c);
const char* supportToString(SupportLevel s);

#endif