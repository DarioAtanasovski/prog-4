#include <iostream>
using namespace std;

bool prost(int x)
{
    if (x < 2)
        return false;

    for (int i = 2; i * i <= x; i++)
    {
        if (x % i == 0)
            return false;
    }

    return true;
}

int main()
{
    int t, n, p, q;
    cin >> t;

    while (t > 0)
    {
        cin >> n;

        for (p = 2; p <= n / 2; p++)
        {
            q = n - p;

            if (prost(p) && prost(q))
            {
                cout << n << " = " << p << " + " << q << endl;
                break;
            }
        }

        t--;
    }

    return 0;
}
