#include "check.hpp"

void run_order_book_tests();
void run_matching_engine_tests();

int main() {
    run_order_book_tests();
    run_matching_engine_tests();
    return test::failed ? 1 : 0;
}