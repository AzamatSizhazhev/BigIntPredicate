#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>

static int failures = 0;

static void check(bool cond, const std::string &msg)
{
    if (!cond) {
        std::cerr << "FAIL: " << msg << "\n";
        ++failures;
    }
}

struct Pt {
    double x, y;
};

static double cross(const Pt &a, const Pt &b)
{
    return a.x * b.y - a.y * b.x;
}

static double dot(const Pt &a, const Pt &b)
{
    return a.x * b.x + a.y * b.y;
}

static int intersectKind(Pt A, Pt B, Pt C, Pt D)
{
    Pt r{B.x - A.x, B.y - A.y};
    Pt s{D.x - C.x, D.y - C.y};
    Pt qp{C.x - A.x, C.y - A.y};

    double rxs = cross(r, s);
    double qpxr = cross(qp, r);
    const double EPS = 1e-9;

    if (std::fabs(rxs) < EPS) {
        if (std::fabs(qpxr) < EPS) {
            double rr = dot(r, r);
            if (rr < EPS) {
                double dist = std::hypot(C.x - A.x, C.y - A.y);
                return dist < EPS ? 1 : 0;
            }
            double t0 = dot(Pt{C.x - A.x, C.y - A.y}, r) / rr;
            double t1 = dot(Pt{D.x - A.x, D.y - A.y}, r) / rr;
            double tMin = std::max(0.0, std::min(t0, t1));
            double tMax = std::min(1.0, std::max(t0, t1));

            if (tMin > tMax + EPS) return 0;
            if (std::fabs(tMin - tMax) <= EPS) return 1;
            return 2;
        }
        return 0;
    }

    double t = cross(qp, s) / rxs;
    double u = cross(qp, r) / rxs;

    if (t >= -EPS && t <= 1.0 + EPS && u >= -EPS && u <= 1.0 + EPS) {
        bool atEndpoint = std::fabs(t) < EPS || std::fabs(t - 1.0) < EPS ||
                          std::fabs(u) < EPS || std::fabs(u - 1.0) < EPS;
        return atEndpoint ? 1 : 3;
    }
    return 0;
}

int main()
{
    check(intersectKind({0, 0}, {10, 10}, {0, 10}, {10, 0}) == 3, "normal crossing");
    check(intersectKind({0, 0}, {10, 0}, {0, 5}, {10, 5}) == 0, "parallel");
    check(intersectKind({0, 0}, {10, 0}, {10, 0}, {10, 10}) == 1, "touch by endpoint");
    check(intersectKind({0, 0}, {10, 0}, {5, 0}, {15, 0}) == 2, "collinear overlap");
    check(intersectKind({0, 0}, {1, 1}, {5, 5}, {6, 6}) == 0, "disjoint collinear");

    if (failures == 0) {
        std::cout << "test_segments: ALL PASSED\n";
        return 0;
    }
    std::cerr << "test_segments: " << failures << " FAILED\n";
    return 1;
}