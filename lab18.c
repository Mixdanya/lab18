#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <locale.h>

typedef struct point
{
    float x;
    float y;
    char name;
} Point;

typedef struct kinoseans
{
    char title[64];
    char hall[32];
    int hour;
    int minute;
    float price;
} Kinoseans;

void put_point(Point z);
float dist(Point z, Point w);
Point midpoint(Point z, Point w);
int get_quadrant(Point z);
void print_boxed(const char* text);
int task1();
int task2();
int dz();

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    task1();
    task2();
    dz();
    return 0;
}

void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
    return (float)sqrt((double)(w.x - z.x) * (w.x - z.x) + (double)(w.y - z.y) * (w.y - z.y));
}

Point midpoint(Point z, Point w)
{
    Point m;
    m.name = 'M';
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    return m;
}

int get_quadrant(Point z)
{
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0;
}

int task1()
{
    Point a, b, m;
    int q;
    printf("\nЗадание 1\n");
    a.name = 'A';
    b.name = 'B';
    printf("Введите координаты точки A (x y): ");
    if (scanf("%f %f", &a.x, &a.y) != 2) return 0;
    printf("Введите координаты точки B (x y): ");
    if (scanf("%f %f", &b.x, &b.y) != 2) return 0;

    put_point(a);
    printf("\n");
    put_point(b);
    printf("\n");
    printf("Расстояние между точками: %.3f\n", dist(a, b));
    m = midpoint(a, b);
    printf("Середина отрезка: ");
    put_point(m);
    printf("\n");
    q = get_quadrant(a);
    if (q > 0) printf("Точка A находится в %d четверти.\n", q);
    else printf("Точка A лежит на координатной оси.\n");
    q = get_quadrant(b);
    if (q > 0) printf("Точка B находится в %d четверти.\n", q);
    else printf("Точка B лежит на координатной оси.\n");
    return 0;
}

void print_boxed(const char* text)
{
    int width = 80;
    int height = 10;
    int len = (int)strlen(text);
    int pad_left, pad_right, i, j;
    if (len > width - 2) len = width - 2;
    pad_left = (width - len) / 2;
    pad_right = width - len - pad_left;

    for (i = 0; i < height; i++)
    {
        if (i == height / 2)
        {
            for (j = 0; j < pad_left; j++) putchar('*');
            printf("%.*s", len, text);
            for (j = 0; j < pad_right; j++) putchar('*');
            putchar('\n');
        }
        else
        {
            for (j = 0; j < width; j++) putchar('*');
            putchar('\n');
        }
    }
}

int task2()
{
    struct tm* mytime;
    time_t t;
    char buf[128];
    const char* days[] = { "воскресенье", "понедельник", "вторник", "среда", "четверг", "пятница", "суббота" };
    const char* months[] = { "января", "февраля", "марта", "апреля", "мая", "июня", "июля", "августа", "сентября", "октября", "ноября", "декабря" };
    const char* roman[] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII" };
    int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int year, days_to_sun, hours_to_sun, mins_since_first, rem_sec_pair;
    const char* season;
    int season_day;

    printf("\nЗадание 2\n");
    t = time(NULL);
    mytime = localtime(&t);
    year = mytime->tm_year + 1900;
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        days_in_month[1] = 29;

    printf("Московское время %02d:%02d:%02d\n", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    sprintf(buf, "1. День недели: %s", days[mytime->tm_wday]);
    puts(buf);
    sprintf(buf, "2. Дата: %02d.%02d.%d", mytime->tm_mday, mytime->tm_mon + 1, year);
    puts(buf);
    sprintf(buf, "3. %d %s", mytime->tm_mday, months[mytime->tm_mon]);
    puts(buf);
    sprintf(buf, "4. сегодня %d-й день %d года", mytime->tm_yday + 1, year);
    puts(buf);

    days_to_sun = (7 - mytime->tm_wday) % 7;
    hours_to_sun = 23 - mytime->tm_hour;
    sprintf(buf, "5. до воскресенья %d дней и %d часов", days_to_sun, hours_to_sun);
    puts(buf);

    mins_since_first = (mytime->tm_hour * 60 + mytime->tm_min) - (8 * 60 + 30);
    if (mins_since_first < 0) mins_since_first = 0;
    sprintf(buf, "6. с первой пары прошло %d часов %d минут", mins_since_first / 60, mins_since_first % 60);
    puts(buf);

    sprintf(buf, "7. до Нового года осталось %d месяцев и %d дней",
        11 - mytime->tm_mon, days_in_month[mytime->tm_mon] - mytime->tm_mday);
    puts(buf);

    rem_sec_pair = (90 * 60) - ((mytime->tm_min * 60 + mytime->tm_sec) % (90 * 60));
    sprintf(buf, "8. до конца пары %d минут и %d секунд", rem_sec_pair / 60, rem_sec_pair % 60);
    puts(buf);

    sprintf(buf, "9. до конца месяца %d дней, до конца года %d месяцев",
        days_in_month[mytime->tm_mon] - mytime->tm_mday, 11 - mytime->tm_mon);
    puts(buf);

    sprintf(buf, "10. %s %d", roman[mytime->tm_mon], year);
    puts(buf);

    if (mytime->tm_mon == 11 || mytime->tm_mon <= 1)
    {
        season = "зимы";
        season_day = (mytime->tm_mon == 11) ? mytime->tm_mday : (31 + (mytime->tm_mon == 1 ? 31 : 0) + mytime->tm_mday);
    }
    else if (mytime->tm_mon <= 4)
    {
        season = "весны";
        season_day = mytime->tm_mday;
    }
    else if (mytime->tm_mon <= 7)
    {
        season = "лета";
        season_day = mytime->tm_mday;
    }
    else
    {
        season = "осени";
        season_day = mytime->tm_mday;
    }
    sprintf(buf, "11. Время года: %s, год: %02d", season, year % 100);
    puts(buf);
    sprintf(buf, "12. идет %d день %s", season_day, season);
    puts(buf);

    sprintf(buf, "Time: %02d:%02d:%02d  Date: %02d.%02d.%d",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec,
        mytime->tm_mday, mytime->tm_mon + 1, year);
    print_boxed(buf);
    return 0;
}

int dz()
{
    Kinoseans k;
    printf("\nДомашнее задание (Задание 3)\n");
    printf("Введите название фильма (без пробелов, через _): ");
    if (scanf("%63s", k.title) != 1) return 0;
    printf("Введите зал (без пробелов): ");
    if (scanf("%31s", k.hall) != 1) return 0;
    printf("Введите время сеанса (часы минуты): ");
    if (scanf("%d %d", &k.hour, &k.minute) != 2) return 0;
    printf("Введите цену билета: ");
    if (scanf("%f", &k.price) != 1) return 0;

    printf("\nИнформация о сеансе:\n");
    printf("Фильм: %s\n", k.title);
    printf("Зал: %s\n", k.hall);
    printf("Время: %02d:%02d\n", k.hour, k.minute);
    printf("Цена: %.2f руб.\n", k.price);
    return 0;
}
