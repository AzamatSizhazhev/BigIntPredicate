#include "biginteger.h"
#include <iostream>
#include <string>

static int failures = 0;
static void check(bool cond, const std::string &msg)
{
    if (!cond) { std::cerr << "FAIL: " << msg << "\n"; ++failures; }
}

int main()
{
    BigInteger a("100000000000000000000000000000000000000000000000001");
    BigInteger b("-100000000000000000000000000000000000000000000000000");
    check((a + b) == BigInteger("1"), "add 70-digit with negative");
    check((b + a) == BigInteger("1"), "commutativity");

    BigInteger x("12345678901234567890");
    BigInteger y("98765432109876543210");
    check((x * y) == BigInteger("1219326311370217952237463801111263526900"), "multiply 20-digit");
    check(x * BigInteger(0) == BigInteger(0), "multiply by zero");

    BigInteger p;
    check(BigInteger::parseDecimal("   000123  ", p) && p == BigInteger(123), "parse spaces/zeros");

    BigInteger num; int scale = 0;
    check(BigInteger::parseScaled("1.5", num, scale) && scale == 1 && num == BigInteger(15), "parse 1.5");
    check(BigInteger::parseScaled("1e-30", num, scale) && scale == 30 && num == BigInteger(1), "parse 1e-30");
    check(BigInteger::parseScaled("1,25", num, scale) && scale == 2 && num == BigInteger(125), "parse comma");

    check(!BigInteger::parseScaled("", num, scale), "empty rejected");
    check(!BigInteger::parseScaled("abc", num, scale), "letters rejected");
    check(!BigInteger::parseDecimal("1.5", p), "non-integer rejected");

    BigInteger zero(0);
    check(zero.isZero() && !zero.isNegative(), "zero flags");
    check(BigInteger("-10") < BigInteger("5"), "neg < pos");
    check(BigInteger("-10") < BigInteger("-5"), "neg < neg");
    check(-BigInteger("5") == BigInteger("-5"), "unary minus");

    if (failures == 0) { std::cout << "test_bigint: ALL PASSED\n"; return 0; }
    std::cerr << "test_bigint: " << failures << " FAILED\n";
    return 1;
}