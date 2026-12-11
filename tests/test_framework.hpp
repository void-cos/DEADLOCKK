#pragma once
#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

namespace test {

struct TestFailure : runtime_error {
    using runtime_error::runtime_error;
};

struct Case {
    string name;
    function<void()> fn;
};

vector<Case>& registry();

struct Registrar {
    Registrar(const string& name, function<void()> fn);
};

void fail(const string& msg, const char* file, int line);

} 

#define TEST(name)                                                         \
    static void name();                                                    \
    static ::test::Registrar reg_##name(#name, name);                      \
    static void name()

#define EXPECT_TRUE(x)  do { if (!(x)) ::test::fail("EXPECT_TRUE(" #x ")",  __FILE__, __LINE__); } while(0)
#define EXPECT_FALSE(x) do { if ((x))  ::test::fail("EXPECT_FALSE(" #x ")", __FILE__, __LINE__); } while(0)

#define EXPECT_EQ(a,b) do {                                                \
    auto _a = (a); auto _b = (b);                                          \
    if (!(_a == _b)) ::test::fail("EXPECT_EQ(" #a ", " #b ")", __FILE__, __LINE__); \
} while(0)

#define EXPECT_NEAR(a,b,eps) do {                                          \
    auto _a = (a); auto _b = (b);                                          \
    if (fabs(_a - _b) > (eps))                                             \
        ::test::fail("EXPECT_NEAR(" #a ", " #b ")", __FILE__, __LINE__);   \
} while(0)

#define EXPECT_THROW(stmt, ex) do {                                        \
    bool _thrown = false;                                                  \
    try { stmt; } catch (const ex&) { _thrown = true; } catch (...) {}     \
    if (!_thrown) ::test::fail("EXPECT_THROW(" #stmt ", " #ex ")", __FILE__, __LINE__); \
} while(0)