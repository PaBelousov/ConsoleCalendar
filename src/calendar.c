/*
 * КОНСОЛЬНЫЙ КАЛЕНДАРЬ С ВОЗМОЖНОСТЬЮ ДОБАВЛЕНИЯ СОБЫТИЙ
 *
 * Описание: Программа для управления личным календарем.
 * Позволяет просматривать календарь на любой месяц,
 * добавлять события, просматривать их и сохранять в файл.
 *
 * Автор: Белоусов Павел
 * Дата создания: 2024-05-22
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_DESC_LENGTH 256
#define MAX_FILENAME 256

/* Структура для одного события */
typedef struct {
    int day;                            // День месяца
    char description[MAX_DESC_LENGTH];  // Описание события
} Event;

/* Список всех событий */
typedef struct {
    Event events[MAX_EVENTS];
    int count;
} EventList;

EventList eventList;  // Глобальный список событий

/* Очистка экрана консоли */
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

/* Пауза до нажатия Enter */
void pause() {
    printf("\nНажмите Enter для продолжения...");
    while (getchar() != '\n');
    getchar();
}

/* Проверка високосного года */
int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

/* Количество дней в месяце */
int getDaysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year))
        return 29;
    return days[month - 1];
}

/* День недели по формуле Зеллера (0 - воскресенье, 1 - понедельник, ...) */
int getDayOfWeek(int day, int month, int year) {
    if (month < 3) {
        month += 12;
        year--;
    }
    int k = year % 100;
    int j = year / 100;
    int h = (day + (13 * (month + 1)) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
    return ((h + 6) % 7);  // 0 - воскресенье, 1 - понедельник, ..., 6 - суббота
}

/* Название месяца на русском */
const char* getMonthName(int month) {
    const char* months[] = {
        "Январь", "Февраль", "Март", "Апрель",
        "Май", "Июнь", "Июль", "Август",
        "Сентябрь", "Октябрь", "Ноябрь", "Декабрь"
    };
    if (month >= 1 && month <= 12)
        return months[month - 1];
    return "???";
}

/* Вывод календаря на экран */
void displayCalendar(int month, int year) {
    clearScreen();

    int startDay = getDayOfWeek(1, month, year);
    int daysInMonth = getDaysInMonth(month, year);

    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    int curDay = now->tm_mday;
    int curMonth = now->tm_mon + 1;
    int curYear = now->tm_year + 1900;

    printf("\n     %s %d\n", getMonthName(month), year);
    printf(" Пн Вт Ср Чт Пт Сб Вс\n");

    int offset = (startDay == 0) ? 6 : startDay - 1;
    for (int i = 0; i < offset; i++)
        printf("   ");

    for (int day = 1; day <= daysInMonth; day++) {
        int hasEvent = 0;
        for (int i = 0; i < eventList.count; i++) {
            if (eventList.events[i].day == day) {
                hasEvent = 1;
                break;
            }
        }

        if (day == curDay && month == curMonth && year == curYear)
            printf("[%2d]", day);
        else if (hasEvent)
            printf("!%2d!", day);
        else
            printf(" %2d ", day);

        if ((offset + day) % 7 == 0)
            printf("\n");
    }
    printf("\n\n[..] - сегодня, !..! - есть событие\n");
}

/* Инициализация списка событий */
void initEvents() {
    eventList.count = 0;
    for (int i = 0; i < MAX_EVENTS; i++) {
        eventList.events[i].day = 0;
        eventList.events[i].description[0] = '\0';
    }
}

/* Добавление нового события */
void addEvent(int day) {
    if (eventList.count >= MAX_EVENTS) {
        printf("Слишком много событий!\n");
        pause();
        return;
    }

    Event newEvent;
    newEvent.day = day;

    while (getchar() != '\n');  // очистка буфера
    printf("Введите описание события: ");
    fgets(newEvent.description, MAX_DESC_LENGTH, stdin);
    newEvent.description[strcspn(newEvent.description, "\n")] = '\0';

    if (strlen(newEvent.description) == 0) {
        printf("Пустое описание не допускается.\n");
        pause();
        return;
    }

    eventList.events[eventList.count] = newEvent;
    eventList.count++;
    printf("Событие добавлено на %d число.\n", day);
    pause();
}

/* Показать события на конкретный день */
void displayEventsForDay(int day) {
    clearScreen();
    printf("\n=== События на %d число ===\n", day);
    int found = 0;
    for (int i = 0; i < eventList.count; i++) {
        if (eventList.events[i].day == day) {
            printf("%d. %s\n", found + 1, eventList.events[i].description);
            found++;
        }
    }
    if (found == 0)
        printf("Событий нет.\n");
    pause();
}

/* Показать все события (с сортировкой по дням) */
void displayAllEvents() {
    clearScreen();
    printf("\n=== Все события ===\n\n");
    if (eventList.count == 0) {
        printf("Список событий пуст.\n");
        pause();
        return;
    }

    // Сортировка пузырьком по дням
    for (int i = 0; i < eventList.count - 1; i++) {
        for (int j = 0; j < eventList.count - i - 1; j++) {
            if (eventList.events[j].day > eventList.events[j + 1].day) {
                Event temp = eventList.events[j];
                eventList.events[j] = eventList.events[j + 1];
                eventList.events[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < eventList.count; i++) {
        printf("День %2d: %s\n", eventList.events[i].day,
               eventList.events[i].description);
    }
    pause();
}

/* Сохранение событий в файл */
void saveToFile() {
    char filename[MAX_FILENAME];
    while (getchar() != '\n');
    printf("Имя файла для сохранения: ");
    fgets(filename, MAX_FILENAME, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    if (strstr(filename, ".txt") == NULL)
        strcat(filename, ".txt");

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Не удалось создать файл!\n");
        pause();
        return;
    }

    fprintf(file, "=== Календарь событий ===\n\n");
    fprintf(file, "Всего событий: %d\n\n", eventList.count);
    for (int i = 0; i < eventList.count; i++) {
        fprintf(file, "День %2d: %s\n", eventList.events[i].day,
                eventList.events[i].description);
    }

    fclose(file);
    printf("События сохранены в '%s'.\n", filename);
    pause();
}

/* Загрузка событий из файла */
void loadFromFile() {
    char filename[MAX_FILENAME];
    while (getchar() != '\n');
    printf("Имя файла для загрузки: ");
    fgets(filename, MAX_FILENAME, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    if (strstr(filename, ".txt") == NULL)
        strcat(filename, ".txt");

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Файл не найден!\n");
        pause();
        return;
    }

    initEvents();
    char line[MAX_DESC_LENGTH + 50];
    int loaded = 0;

    // Пропускаем заголовок
    for (int i = 0; i < 3; i++)
        fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file) && loaded < MAX_EVENTS) {
        if (strlen(line) <= 1) continue;
        int day;
        char desc[MAX_DESC_LENGTH];
        if (sscanf(line, "День %d: %[^\n]", &day, desc) == 2) {
            eventList.events[loaded].day = day;
            strcpy(eventList.events[loaded].description, desc);
            loaded++;
        }
    }

    eventList.count = loaded;
    fclose(file);
    printf("Загружено %d событий из '%s'.\n", loaded, filename);
    pause();
}

/* Главное меню */
void displayMainMenu(int month, int year) {
    printf("\n=== ГЛАВНОЕ МЕНЮ ===\n");
    printf("Текущий месяц: %s %d\n", getMonthName(month), year);
    printf("1. Показать календарь\n");
    printf("2. Добавить событие\n");
    printf("3. События на день\n");
    printf("4. Все события\n");
    printf("5. Сохранить в файл\n");
    printf("6. Загрузить из файла\n");
    printf("7. Следующий месяц\n");
    printf("8. Предыдущий месяц\n");
    printf("9. Перейти к месяцу\n");
    printf("0. Выход\n");
    printf("Ваш выбор: ");
}

int main() {
    initEvents();

    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    int month = now->tm_mon + 1;
    int year = now->tm_year + 1900;

    int choice, day;

    do {
        displayCalendar(month, year);
        displayMainMenu(month, year);
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                break;
            case 2:
                printf("Введите день (1-%d): ", getDaysInMonth(month, year));
                scanf("%d", &day);
                if (day >= 1 && day <= getDaysInMonth(month, year))
                    addEvent(day);
                else {
                    printf("Неверный день!\n");
                    pause();
                }
                break;
            case 3:
                printf("Введите день (1-%d): ", getDaysInMonth(month, year));
                scanf("%d", &day);
                if (day >= 1 && day <= getDaysInMonth(month, year))
                    displayEventsForDay(day);
                else {
                    printf("Неверный день!\n");
                    pause();
                }
                break;
            case 4:
                displayAllEvents();
                break;
            case 5:
                saveToFile();
                break;
            case 6:
                loadFromFile();
                break;
            case 7:
                month++;
                if (month > 12) { month = 1; year++; }
                break;
            case 8:
                month--;
                if (month < 1) { month = 12; year--; }
                break;
            case 9:
                printf("Месяц (1-12): ");
                scanf("%d", &month);
                printf("Год: ");
                scanf("%d", &year);
                if (month < 1 || month > 12) {
                    printf("Неверный месяц!\n");
                    month = now->tm_mon + 1;
                    year = now->tm_year + 1900;
                    pause();
                }
                break;
            case 0:
                printf("До свидания!\n");
                break;
            default:
                printf("Неверный выбор.\n");
                pause();
        }
    } while (choice != 0);

    return 0;
}