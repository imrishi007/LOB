#pragma once
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <unordered_map>

#include "lob/types.hpp"

namespace lob {

struct OrderLoc {
    Side side;
    Price price;
    std::list<Order>::iterator it;
};

class OrderBook {
public:
    void insert(Order order);
    bool cancel(OrderId id);
    bool reduce(OrderId id, Quantity amount);
    std::optional<Price> best_bid() const;
    std::optional<Price> best_ask() const;
    const Order* top(Side side) const;
    void consume(Side side, Quantity fill);
    bool contains(OrderId id) const;

private:
    std::map<Price, std::list<Order>, std::greater<Price>> bids_;
    std::map<Price, std::list<Order>> asks_;
    std::unordered_map<OrderId, OrderLoc> order_map_;
};

}  // namespace lob