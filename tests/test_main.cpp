#include "test_framework.hpp"
#include <iostream>

using namespace std;

namespace test {

vector<Case>& registry() {
    static vector<Case> r;
    return r;
}

Registrar::Registrar(const string& name, function<void()> fn) {
    registry().push_back({name, move(fn)});
}

void fail(const string& msg, const char* file, int line) {
    throw TestFailure(string(file) + ":" + to_string(line) + ": " + msg);
}

} 

int main() {
    int passed = 0, failed = 0;
    for (auto& c : test::registry()) {
        try {
            c.fn();
            ++passed;
            cout << "[PASS] " << c.name << "\n";
        } catch (const exception& e) {
            ++failed;
            cout << "[FAIL] " << c.name << " - " << e.what() << "\n";
        }
    }
    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}