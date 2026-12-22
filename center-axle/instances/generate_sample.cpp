#include <bits/stdc++.h>
using namespace std;

int dis[101][101];

std::mt19937 gen;
double get_double_rand(double a, double b)
{
    std::uniform_real_distribution<double> dis(a, b);
    return dis(gen);
}

int get_int_rand(int a, int b)
{
    std::uniform_int_distribution<int> dis(a, b);
    return dis(gen);
}

void init_random(int seed)
{
    gen.seed(seed);
}

int main()
{
    init_random(time(NULL));
    freopen("sample11.txt", "w", stdout);
    int a, b, c, d, e, f, g, h;
    scanf("%d%d%d%d%d%d%d%d", &a, &b, &c, &d, &e, &f, &g, &h);
    a = get_int_rand(a - 1, a + 1);
    b = get_int_rand(b - 1, b + 1);
    c = get_int_rand(c - 1, c + 1);
    d = get_int_rand(d - 1, d + 1);
    e = get_int_rand(e - 1, e + 1);
    f = get_int_rand(f - 1, f + 1);
    g = get_int_rand(g - 1, g + 1);
    h = get_int_rand(h - 1, h + 1);
    int c4, c6, c8;
    scanf("%d%d%d", &c4, &c6, &c8);
    int total1 = a + b + c + d + e + f + g + h;
    int total2 = c4 + c6 + c8;
    int destination = get_int_rand(1, 10);
    printf("Commercial Vehicles:%d\n", total1);
    printf("Car carrier:%d\n", total2);
    printf("destination:%d\n", destination);

    printf("\n");
    printf("number of a:%d\n", a);
    for (int i = 1; i <= a; i++)
    {
        printf("id:%d\n", i);
        printf("weight:%d\n", get_int_rand(1000, 1400));
        printf("length:%d\n", get_int_rand(3700, 4400));
        printf("height:%d\n", get_int_rand(1300, 1500));
        printf("value:%d\n", get_int_rand(10000, 150000));
        printf("destination:%d\n", get_int_rand(1, destination));
    }
    printf("number of b:%d\n", b);
    for (int i = 1; i <= b; i++)
    {
        printf("id:%d\n", i);
        printf("weight:%d\n", get_int_rand(1300, 1800));
        printf("length:%d\n", get_int_rand(4200, 4800));
        printf("height:%d\n", get_int_rand(1400, 1550));
        printf("value:%d\n", get_int_rand(10000, 150000));
        printf("destination:%d\n", get_int_rand(1, destination));
    }
    printf("number of c:%d\n", c);
    for (int i = 1; i <= c; i++)
    {
        printf("id:%d\n", i);
        printf("weight:%d\n", get_int_rand(1800, 2200));
        printf("length:%d\n", get_int_rand(4500, 5000));
        printf("height:%d\n", get_int_rand(1600, 1800));
        printf("value:%d\n", get_int_rand(10000, 150000));
        printf("destination:%d\n", get_int_rand(1, destination));
    }
    printf("number of d:%d\n", d);
    for (int i = 1; i <= d; i++)
    {
        printf("id:%d\n", i);
        printf("weight:%d\n", get_int_rand(2200, 3000));
        printf("length:%d\n", get_int_rand(4750, 5200));
        printf("height:%d\n", get_int_rand(1750, 1900));
        printf("value:%d\n", get_int_rand(10000, 150000));
        printf("destination:%d\n", get_int_rand(1, destination));
    }
    printf("number of e:%d\n", e);
    for (int i = 1; i <= e; i++)
    {
        printf("id:%d\n", i);
        printf("weight:%d\n", get_int_rand(1000, 1400));
        printf("length:%d\n", get_int_rand(3500, 4200));
        printf("height:%d\n", get_int_rand(1300, 1500));
        printf("value:%d\n", get_int_rand(10000, 150000));
        printf("destination:%d\n", get_int_rand(1, destination));
    }
    printf("number of f:%d\n", f);
    for (int i = 1; i <= f; i++)
    {
        printf("id:%d\n", i);
        printf("weight:%d\n", get_int_rand(1300, 1800));
        printf("length:%d\n", get_int_rand(4000, 4600));
        printf("height:%d\n", get_int_rand(1400, 1550));
        printf("value:%d\n", get_int_rand(10000, 150000));
        printf("destination:%d\n", get_int_rand(1, destination));
    }
    printf("number of g:%d\n", g);
    for (int i = 1; i <= g; i++)
    {
        printf("id:%d\n", i);
        printf("weight:%d\n", get_int_rand(1600, 2100));
        printf("length:%d\n", get_int_rand(4300, 4800));
        printf("height:%d\n", get_int_rand(1600, 1800));
        printf("value:%d\n", get_int_rand(10000, 150000));
        printf("destination:%d\n", get_int_rand(1, destination));
    }
    printf("number of h:%d\n", h);
    for (int i = 1; i <= h; i++)
    {
        printf("id:%d\n", i);
        printf("weight:%d\n", get_int_rand(1700, 2200));
        printf("length:%d\n", get_int_rand(4550, 5000));
        printf("height:%d\n", get_int_rand(1750, 1900));
        printf("value:%d\n", get_int_rand(10000, 150000));
        printf("destination:%d\n", get_int_rand(1, destination));
    }

    printf("\n");
    printf("number of carrier4:%d\n", c4);
    for (int i = 1; i <= c4; i++)
    {
        printf("id:%d\n", i);
        printf("Deck length:%d\n", get_int_rand(11200, 12000));
        printf("Deck height:%d\n", get_int_rand(1850, 2000));
        printf("Deck weight limit:%d\n", get_int_rand(8000, 11300));
        printf("Number of slots:4\n");
    }
    printf("number of carrier6:%d\n", c6);
    for (int i = 1; i <= c6; i++)
    {
        printf("id:%d\n", i);
        printf("Deck length:%d\n", get_int_rand(13700, 13750));
        printf("Deck height:%d\n", get_int_rand(1950, 2000));
        printf("Deck weight limit:%d\n", get_int_rand(11000, 12000));
        printf("Number of slots:6\n");
    }
    printf("number of carrier8:%d\n", c8);
    for (int i = 1; i <= c8; i++)
    {
        printf("id:%d\n", i);
        printf("Deck length:%d %d %d\n", get_int_rand(9000, 10000), get_int_rand(7000, 8200), get_int_rand(11200, 11900));
        printf("Deck height:%d\n", get_int_rand(1700, 1900));
        printf("Deck weight limit:%d %d\n", get_int_rand(7000, 8000), get_int_rand(8000, 13000));
        printf("Number of slots:8\n");
    }
    printf("\n");

    for (int i = 1; i <= destination; i++)
        for (int j = i + 1; j <= destination; j++)
            dis[i][j] = dis[j][i] = get_int_rand(200000, 400000);
    for (int i = 1; i <= destination; i++)
    {
        for (int j = 1; j <= destination; j++)
            printf("%d ", dis[i][j]);
        printf("\n");
    }
}