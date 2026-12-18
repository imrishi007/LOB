#pragma once

#include <cstdio>

namespace test {
inline int passed = 0;
inline int failed = 0;

struct Reporter {
    ~Reporter() { std::printf("\n%d passed, %d failed\n", passed, failed); }
};
inline Reporter reporter;
}  // namespace test

#define CHECK(cond)                                                      \
    do {                                                                 \
        if (cond) {                                                      \
            ++test::passed;                                              \
        } else {                                                         \
            ++test::failed;                                              \
            std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond);  \
        }                                                                \
    } while (0)
