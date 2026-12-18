#include "helpers.hpp"

#include "check.hpp"
#include "lob/order_book.hpp"

using namespace lob;

void run_order_book_tests() {
    // best_bid returns the highest resting bid
    {
        OrderBook book;
        book.insert(make_order(1, Side::Bid, OrderType::Limit, 9500, 100));
        book.insert(make_order(2, Side::Bid, OrderType::Limit, 9400, 200));
        CHECK(book.best_bid() == std::optional<Price>{9500});
    }

    // best_ask returns the lowest resting ask
    {
        OrderBook book;
        book.insert(make_order(1, Side::Ask, OrderType::Limit, 9600, 100));
        book.insert(make_order(2, Side::Ask, OrderType::Limit, 9700, 100));
        CHECK(book.best_ask() == std::optional<Price>{9600});
    }

    // empty book reports no best price
    {
        OrderBook book;
        CHECK(!book.best_bid().has_value());
        CHECK(!book.best_ask().has_value());
    }

    // time priority: first order at a price is on top
    {
        OrderBook book;
        book.insert(make_order(1, Side::Bid, OrderType::Limit, 9500, 100));
        book.insert(make_order(2, Side::Bid, OrderType::Limit, 9500, 100));
        const Order* top = book.top(Side::Bid);
        CHECK(top != nullptr);
        CHECK(top->id == 1);
    }

    // cancel sweeps an emptied price level
    {
        OrderBook book;
        book.insert(make_order(1, Side::Bid, OrderType::Limit, 9500, 100));
        CHECK(book.cancel(1));
        CHECK(!book.best_bid().has_value());
        CHECK(!book.contains(1));
        CHECK(!book.cancel(1));  // id is gone now
    }

    // cancel of unknown id is a no-op with false
    {
        OrderBook book;
        CHECK(!book.cancel(999));
    }

    // reduce shrinks remaining but preserves queue position
    {
        OrderBook book;
        book.insert(make_order(1, Side::Bid, OrderType::Limit, 9500, 100));
        book.insert(make_order(2, Side::Bid, OrderType::Limit, 9500, 100));
        CHECK(book.reduce(1, 60));
        const Order* top = book.top(Side::Bid);
        CHECK(top != nullptr);
        CHECK(top->id == 1);
        CHECK(top->remaining == 40);
        CHECK(top->quantity == 100);  // original size never mutated
        CHECK(book.contains(1));
    }

    // reduce wiping remaining is a full removal
    {
        OrderBook book;
        book.insert(make_order(1, Side::Bid, OrderType::Limit, 9500, 100));
        CHECK(book.reduce(1, 100));
        CHECK(!book.contains(1));
        CHECK(!book.best_bid().has_value());
    }

    // consume shrinks the front order; level survives if others remain
    {
        OrderBook book;
        book.insert(make_order(1, Side::Ask, OrderType::Limit, 9600, 100));
        book.insert(make_order(2, Side::Ask, OrderType::Limit, 9600, 100));
        book.consume(Side::Ask, 40);
        const Order* top = book.top(Side::Ask);
        CHECK(top != nullptr);
        CHECK(top->id == 1);
        CHECK(top->remaining == 60);
        CHECK(book.contains(1));
    }

    // consume wiping the last order at the best level sweeps the level
    {
        OrderBook book;
        book.insert(make_order(1, Side::Ask, OrderType::Limit, 9600, 100));
        book.insert(make_order(2, Side::Ask, OrderType::Limit, 9700, 100));
        book.consume(Side::Ask, 100);  // kills 9600 level entirely
        CHECK(book.best_ask() == std::optional<Price>{9700});
        CHECK(!book.contains(1));
    }
}