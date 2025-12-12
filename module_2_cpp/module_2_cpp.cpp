#include <iostream>
#include <cmath>
using namespace std;

class Point {
public:
    double x, y, z;
};

class Tetrahedron {
protected:
    Point A, B, C, D;

public:
    void setVertices(Point a, Point b, Point c, Point d) {
        A = a; B = b; C = c; D = d;
    }

    virtual void print() {
        cout << "A(" << A.x << ", " << A.y << ", " << A.z << ")\n";
        cout << "B(" << B.x << ", " << B.y << ", " << B.z << ")\n";
        cout << "C(" << C.x << ", " << C.y << ", " << C.z << ")\n";
        cout << "D(" << D.x << ", " << D.y << ", " << D.z << ")\n";
    }

    double volume() {
        double ax = A.x - D.x, ay = A.y - D.y, az = A.z - D.z;
        double bx = B.x - D.x, by = B.y - D.y, bz = B.z - D.z;
        double cx = C.x - D.x, cy = C.y - D.y, cz = C.z - D.z;

        double det =
            ax * (by * cz - bz * cy) -
            ay * (bx * cz - bz * cx) +
            az * (bx * cy - by * cx);

        return abs(det) / 6.0;
    }
};

class Triangle : public Tetrahedron {
public:

    void print() override {
        cout << "A(" << A.x << ", " << A.y << ", " << A.z << ")\n";
        cout << "B(" << B.x << ", " << B.y << ", " << B.z << ")\n";
        cout << "C(" << C.x << ", " << C.y << ", " << C.z << ")\n";
    }

    double area() {
        double abx = B.x - A.x, aby = B.y - A.y, abz = B.z - A.z;
        double acx = C.x - A.x, acy = C.y - A.y, acz = C.z - A.z;

        double cxp = aby * acz - abz * acy;
        double cyp = abz * acx - abx * acz;
        double czp = abx * acy - aby * acx;

        double cross_len = sqrt(cxp * cxp + cyp * cyp + czp * czp);

        return 0.5 * cross_len;
    }
};

int main() {
    setlocale(LC_ALL, "UK_ua");
    Point A{ 0,0,0 }, B{ 1,0,0 }, C{ 0,1,0 }, D{ 0,0,1 };

    Tetrahedron t;
    t.setVertices(A, B, C, D);

    cout << "Тетраедр:\n";
    t.print();
    cout << "Об'єм = " << t.volume() << "\n\n";

    Triangle tri;
    tri.setVertices(A, B, C, D);

    cout << "Трикутник:\n";
    tri.print();
    cout << "Площа = " << tri.area() << "\n";

    return 0;
}