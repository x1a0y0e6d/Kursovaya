// Полянский Владимир, бТИИ-251
// База данных "Веб-сервисы"
// Этот файл содержит функции взаимодействия с пользователем:
// меню, вывод записей, добавление и редактирование.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "webservice.h"

// Меню
void menu() {
    printf("\n==================== МЕНЮ ====================\n");
    printf("1. Показать все сервисы\n");
    printf("2. Добавить сервис\n");
    printf("3. Редактировать сервис\n");
    printf("4. Поиск по категории\n");
    printf("5. Комбинированный поиск (уровень поддержки + рейтинг)\n");
    printf("6. Сортировка (домен -> категория -> рейтинг ↓)\n");
    printf("7. Сохранить в файл\n");
    printf("8. Загрузить из файла\n");
    printf("9. Тестовое заполнение (5 записей)\n");
    printf("0. Выход\n");
    printf("==============================================\n");
}

// Вывод всех записей
int showAll(Database* db) {
    if (db->count == 0) return 0;

    printf("\n================== ВСЕ СЕРВИСЫ ==================\n");
    for (int i = 0; i < db->count; i++) {
        printf("\n--- Запись %d ---\n", i + 1);
        printf("Название: %s\n", db->items[i].name);
        printf("Доменное имя: %s\n", db->items[i].domain);
        printf("Телефон поддержки: %s\n", db->items[i].phone);
        printf("Email: %s\n", db->items[i].email);
        printf("Категория: %s\n", categoryToString(db->items[i].category));
        printf("Уровень поддержки: %s\n", supportToString(db->items[i].support));
        printf("Рейтинг: %.1f\n", db->items[i].rating);
        printf("Кол-во API: %d\n", db->items[i].api_count);
    }
    return db->count;
}

// Добавление записи
int addRecord(Database* db) {
    if (db->count >= MAX_SERVICES) return -1;

    WebService* s = &db->items[db->count];
    int cat, supp, ok = 1;

    printf("\n=== Добавление нового сервиса ===\n");

    printf("Название: ");
    if (!fgets(s->name, sizeof(s->name), stdin)) ok = 0;
    else s->name[strcspn(s->name, "\n")] = '\0';

    printf("Доменное имя: ");
    if (!fgets(s->domain, sizeof(s->domain), stdin)) ok = 0;
    else s->domain[strcspn(s->domain, "\n")] = '\0';

    printf("Телефон поддержки: ");
    if (!fgets(s->phone, sizeof(s->phone), stdin)) ok = 0;
    else s->phone[strcspn(s->phone, "\n")] = '\0';

    printf("Email: ");
    if (!fgets(s->email, sizeof(s->email), stdin)) ok = 0;
    else s->email[strcspn(s->email, "\n")] = '\0';

    printf("Категория (0-Облачный, 1-Соцсеть, 2-Поисковик, 3-Стриминг, 4-Образование): ");
    if (scanf("%d", &cat) != 1 || cat < 0 || cat > 4) ok = 0;
    else s->category = (ServiceCategory)cat;

    printf("Уровень поддержки (0-Низкий, 1-Средний, 2-Высокий, 3-Круглосуточный): ");
    if (scanf("%d", &supp) != 1 || supp < 0 || supp > 3) ok = 0;
    else s->support = (SupportLevel)supp;

    printf("Рейтинг (0.0 - 5.0): ");
    if (scanf("%f", &s->rating) != 1 || s->rating < 0.0f || s->rating > 5.0f) ok = 0;

    printf("Количество API: ");
    if (scanf("%d", &s->api_count) != 1 || s->api_count < 0) ok = 0;

    while (getchar() != '\n');

    if (!ok) return 0;

    db->count++;
    return 1;
}

// Редактирование записи
int editRecord(Database* db) {
    if (db->count == 0) return 0;

    int idx;
    printf("Введите номер записи (1-%d): ", db->count);
    if (scanf("%d", &idx) != 1) {
        while (getchar() != '\n');
        return -1;
    }
    while (getchar() != '\n');

    if (idx < 1 || idx > db->count) return -1;

    WebService* s = &db->items[idx - 1];
    char buffer[100];

    printf("\n=== Редактирование сервиса (оставьте пустым для пропуска) ===\n");

    printf("Название [%s]: ", s->name);
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n') { buffer[strcspn(buffer, "\n")] = '\0'; strcpy(s->name, buffer); }

    printf("Доменное имя [%s]: ", s->domain);
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n') { buffer[strcspn(buffer, "\n")] = '\0'; strcpy(s->domain, buffer); }

    printf("Телефон [%s]: ", s->phone);
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n') { buffer[strcspn(buffer, "\n")] = '\0'; strcpy(s->phone, buffer); }

    printf("Email [%s]: ", s->email);
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n') { buffer[strcspn(buffer, "\n")] = '\0'; strcpy(s->email, buffer); }

    printf("Категория [%d]: ", s->category);
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n') sscanf(buffer, "%d", (int*)&s->category);

    printf("Уровень поддержки [%d]: ", s->support);
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n') sscanf(buffer, "%d", (int*)&s->support);

    printf("Рейтинг [%.1f]: ", s->rating);
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n') sscanf(buffer, "%f", &s->rating);

    printf("Кол-во API [%d]: ", s->api_count);
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n') sscanf(buffer, "%d", &s->api_count);

    return 1;
}