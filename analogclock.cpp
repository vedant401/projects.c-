#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <time.h>
#include <dos.h>

#define S_N_C RED
#define M_N_C LIGHTRED
#define H_N_C CYAN

int cx, cy;
int radius = 100;

void draw_face(int radius);
void get_time(int &h, int &m, int &s);
void second_needle(int s);
void minute_needle(int m, int s);
void hour_needle(int h, int m, int s);

int main()
{
    int gdriver = DETECT, gmode;
    initgraph(&gdriver, &gmode, "d:\\tc\\bgi");

    cx = getmaxx() / 2;
    cy = getmaxy() / 2;

    int hour, minute, second;

    while (!kbhit())
    {
        cleardevice();              // prevent trails
        draw_face(radius);

        get_time(hour, minute, second);

        second_needle(second);
        minute_needle(minute, second);
        hour_needle(hour, minute, second);

        delay(1000);                // update every second
    }

    getch();
    closegraph();
    return 0;
}

/* ================= FUNCTIONS ================= */

void draw_face(int radius)
{
    int i;

    setcolor(WHITE);
    circle(cx, cy, radius + 24);
    circle(cx, cy, radius + 23);

    setcolor(BROWN);
    for (i = 0; i < 8; i++)
        circle(cx, cy, radius + 14 + i);

    setcolor(WHITE);
    circle(cx, cy, radius + 12);
    circle(cx, cy, radius + 10);

    circle(cx, cy, 3);

    /* Hour markers */
    for (i = 0; i < 360; i += 30)
    {
        int x = cx + radius * cos(i * M_PI / 180);
        int y = cy + radius * sin(i * M_PI / 180);
        circle(x, y, 3);
    }

    /* Minute dots */
    for (i = 0; i < 360; i += 6)
        putpixel(cx + radius * cos(i * M_PI / 180),
                 cy + radius * sin(i * M_PI / 180), DARKGRAY);
}

void get_time(int &h, int &m, int &s)
{
    time_t rawtime;
    struct tm *t;

    time(&rawtime);
    t = localtime(&rawtime);   // FIXED: local time

    h = t->tm_hour % 12;       // normalize hour
    m = t->tm_min;
    s = t->tm_sec;
}

void second_needle(int s)
{
    float angle = -90 + s * 6;
    int len = radius - 10;

    setcolor(S_N_C);
    line(cx, cy,
         cx + len * cos(angle * M_PI / 180),
         cy + len * sin(angle * M_PI / 180));
}

void minute_needle(int m, int s)
{
    float angle = -90 + m * 6 + s * 0.1;
    int len = radius - 20;

    setcolor(M_N_C);
    line(cx, cy,
         cx + len * cos(angle * M_PI / 180),
         cy + len * sin(angle * M_PI / 180));
}

void hour_needle(int h, int m, int s)
{
    float angle = -90 + h * 30 + m * 0.5;
    int len = radius / 2;

    setcolor(H_N_C);
    line(cx, cy,
         cx + len * cos(angle * M_PI / 180),
         cy + len * sin(angle * M_PI / 180));
}
