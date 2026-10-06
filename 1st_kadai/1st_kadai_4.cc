#include <iostream>

using namespace std;

class Matrix {
public:
    double a, b, c, d;

    void set(double x, double y, double z, double w)
    {
        a = x;
        b = y;
        c = z;
        d = w;
    }

    Matrix add(Matrix &q)
    {
        Matrix m;
        m.a = a + q.a;
        m.b = b + q.b;
        m.c = c + q.c;
        m.d = d + q.d;
        return m;
    }

    Matrix mult(Matrix &q)
    {
        Matrix m;
        m.a = a * q.a + b * q.c;
        m.b = a * q.b + b * q.d;
        m.c = c * q.a + d * q.c;
        m.d = c * q.b + d * q.d;
        return m;
    }

    double trace(void)
    {
        return a + d;
    }

    Matrix inverse(void)
    {
        Matrix m;
        double det = a * d - b * c;

        m.a = (1 / det) * d;
        m.b = (1 / det) * (-b);
        m.c = (1 / det) * (-c);
        m.d = (1 / det) * a;
        return m;
    }
};

int main(void)
{
    Matrix p, q;
    Matrix r, s;
    Matrix inv;

    p.set(3.23, 1.24, 5.13, 1.34);
    q.set(2.22, 4.21, 3.75, 2.18);

    r = p.add(q);
    s = p.mult(q);

    cout << p.trace() << endl;
    inv = p.inverse();
    cout << inv.a << " " << inv.b << " " << inv.c << " " << inv.d << endl;

    return 0;
}