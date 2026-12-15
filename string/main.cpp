#include <iostream>
using namespace std;

int main()
{
    int n, brojac = 0;
    cin >> n;

    for (int i = 2; i <= n; i++)
    {
        int x = i;
        int deliteli = 0;

        for (int j = 2; j <= x; j++)
        {
            if (x % j == 0)
            {
                deliteli++;

                while (x % j == 0)
                {
                    x = x / j;
                }
            }
        }

        if (deliteli == 2)
        {
            brojac++;
        }
    }

    cout << brojac;

    return 0;
}
