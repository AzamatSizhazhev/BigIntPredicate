#include "biginteger.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

static int failures = 0;
static void check(bool cond, const std::string &msg)
{
    if (!cond) { std::cerr << "FAIL: " << msg << "\n"; ++failures; }
}

struct Scaled { BigInteger num; int scale = 0; };

static bool parseScaled(const std::string &s, Scaled &out)
{
    return BigInteger::parseScaled(s, out.num, out.scale);
}

static int predicate(const std::vector<std::string> &c)
{
    Scaled ax, ay, bx, by, px, py;
    if (!parseScaled(c[0], ax) || !parseScaled(c[1], ay) ||
        !parseScaled(c[2], bx) || !parseScaled(c[3], by) ||
        !parseScaled(c[4], px) || !parseScaled(c[5], py))
        return 999;

    int maxScale = std::max({ax.scale, ay.scale, bx.scale, by.scale, px.scale, py.scale});
    auto up = [&](const Scaled &n) {
        BigInteger factor(1);
        for (int i = 0; i < maxScale - n.scale; ++i) factor = factor * BigInteger(10);
        return n.num * factor;
    };

    BigInteger Ax = up(ax), Ay = up(ay);
    BigInteger Bx = up(bx), By = up(by);
    BigInteger Px = up(px), Py = up(py);

    BigInteger cross = (Bx - Ax) * (Py - Ay) - (By - Ay) * (Px - Ax);
    if (cross.isZero()) return 0;
    return cross.isNegative() ? -1 : 1;
}

int main()
{
    check(predicate({"0","0","10","0","5","5"}) == 1, "point left");
    check(predicate({"0","0","10","0","5","-5"}) == -1, "point right");
    check(predicate({"0","0","10","10","5","5"}) == 0, "point on line");

    std::string big = "1" + std::string(68, '0') + "1";
    check(predicate({"1","1","2","2","1",big}) == 1, "huge number almost on line");

    check(predicate({"0","0","1.5","1.5","0.75","0.75"}) == 0, "fractional on line");
    check(predicate({"0","0","1.5","1.5","0.75","0.8"}) == 1, "fractional left");

    if (failures == 0) { std::cout << "test_predicate: ALL PASSED\n"; return 0; }
    std::cerr << "test_predicate: " << failures << " FAILED\n";
    return 1;
}