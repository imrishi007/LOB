#include "helpers.hpp"

#include <vector>

#include "check.hpp"
#include "lob/matching_engine.hpp"
#include "lob/order_book.hpp"

using namespace lob;

namespace {
Quantity filled_of(const std::vector<Trade>& trades) {
    Quantity total = 0;
    for (const Trade& t : trades) total += t.quantity;
    return total;
}
}  // namespace

void run_matching_engine_tests() {
    // market buy drains multiple ask levels, price = maker price
    {
        OrderBook book;
        MatchingEngine engine(book);
        book.insert(make_order(1, Side::Ask, OrderType::Limit, 9600, 100));
        book.insert(make_order(2, Side::Ask, OrderType::Limit, 9700, 50));

        std::vector<Trade> trades =
            engine.process(make_order(99, Side::Bid, OrderType::Market, 0, 120));

        CHECK(trades.size() == 2);
        CHECK(trades[0].price == 9600 && trades[0].quantity == 100);
        CHECK(trades[1].price == 9700 && trades[1].quantity == 20);
        CHECK(filled_of(trades) == 120);
        CHECK(book.best_ask() == std::optional<Price>{9700});
        CHECK(book.top(Side::Ask)->remaining == 30);
    }

    // a fully-consuming market buy leaves nothing resting for the taker
    {
        OrderBook book;
        MatchingEngine engine(book);
        book.insert(make_order(1, Side::Ask, OrderType::Limit, 9600, 100));
        std::vector<Trade> trades =
            engine.process(make_order(99, Side::Bid, OrderType::Market, 0, 100));
        CHECK(trades.size() == 1);
        CHECK(!book.contains(99));  // fully filled, nothing rests
        CHECK(!book.best_ask().has_value());
    }

    // limit buy crosses only at its price or better, rest rests
    {
        OrderBook book;
        MatchingEngine engine(book);
        book.insert(make_order(1, Side::Ask, OrderType::Limit, 9600, 100));
        book.insert(make_order(2, Side::Ask, OrderType::Limit, 9700, 50));

        std::vector<Trade> trades =
            engine.process(make_order(99, Side::Bid, OrderType::Limit, 9650, 150));

        CHECK(trades.size() == 1);
        CHECK(trades[0].price == 9600 && trades[0].quantity == 100);
        CHECK(book.contains(99));  // remainder rested
        CHECK(book.top(Side::Bid)->id == 99);
        CHECK(book.top(Side::Bid)->remaining == 50);
        CHECK(book.best_ask() == std::optional<Price>{9700});  // untouched level
    }

    // limit buy priced below best ask never crosses
    {
        OrderBook book;
        MatchingEngine engine(book);
        book.insert(make_order(1, Side::Ask, OrderType::Limit, 9600, 100));

        std::vector<Trade> trades =
            engine.process(make_order(99, Side::Bid, OrderType::Limit, 9550, 100));

        CHECK(trades.empty());
        CHECK(book.contains(99));
        CHECK(book.best_bid() == std::optional<Price>{9550});
    }

    // sell side: market sell crosses highest bid
    {
        OrderBook book;
        MatchingEngine engine(book);
        book.insert(make_order(1, Side::Bid, OrderType::Limit, 9500, 100));
        book.insert(make_order(2, Side::Bid, OrderType::Limit, 9400, 50));

        std::vector<Trade> trades =
            engine.process(make_order(99, Side::Ask, OrderType::Market, 0, 130));

        CHECK(trades.size() == 2);
        CHECK(trades[0].price == 9500 && trades[0].quantity == 100);
        CHECK(trades[1].price == 9400 && trades[1].quantity == 30);
        CHECK(book.top(Side::Bid)->remaining == 20);
    }

    // partially-filled maker stays in the book with reduced remaining
    {
        OrderBook book;
        MatchingEngine engine(book);
        book.insert(make_order(1, Side::Ask, OrderType::Limit, 9600, 100));

        std::vector<Trade> trades =
            engine.process(make_order(99, Side::Bid, OrderType::Market, 0, 40));

        CHECK(trades.size() == 1);
        CHECK(book.contains(1));  // still resting, just smaller
        CHECK(book.top(Side::Ask)->remaining == 60);
        CHECK(book.top(Side::Ask)->quantity == 100);  // original intent preserved
    }
}