#pragma once
#include <cstdint>


namespace lob {
using OrderId = uint64_t;
using Price = int64_t;
using Quantity = uint64_t;

enum class Side { Bid, Ask };

enum class OrderType { Limit, Market };

// Orders in the market
struct Order {
    OrderId id;
    Side side;
    OrderType type;
    Price price;
    Quantity quantity;
    Quantity remaining;
    int64_t time;
};

// Trade
struct Trade {
    Price price;
    Quantity quantity;
    OrderId taker_id;
    OrderId maker_id;
    int64_t time;
};
} 