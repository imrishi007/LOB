#include "lob/order_book.hpp"

#include <iterator>

namespace lob {

void OrderBook::insert(Order order) {
    auto& level = (order.side == Side::Bid) ? bids_[order.price] : asks_[order.price];
    level.push_back(order);
    order_map_[order.id] = OrderLoc{order.side, order.price, std::prev(level.end())};
}

bool OrderBook::cancel(OrderId id) {
    auto loc = order_map_.find(id);
    if (loc == order_map_.end()) return false;

    OrderLoc L = loc->second;
    auto& level = (L.side == Side::Bid) ? bids_[L.price] : asks_[L.price];
    level.erase(L.it);

    if (level.empty()) {
        if (L.side == Side::Bid)
            bids_.erase(L.price);
        else
            asks_.erase(L.price);
    }

    order_map_.erase(loc);
    return true;
}

bool OrderBook::reduce(OrderId id, Quantity amount) {
    auto loc = order_map_.find(id);
    if (loc == order_map_.end()) return false;

    OrderLoc L = loc->second;
    auto& level = (L.side == Side::Bid) ? bids_[L.price] : asks_[L.price];
    Order& o = *L.it;

    if (amount >= o.remaining) {
        level.erase(L.it);
        if (level.empty()) {
            if (L.side == Side::Bid)
                bids_.erase(L.price);
            else
                asks_.erase(L.price);
        }
        order_map_.erase(loc);
        return true;
    }

    o.remaining -= amount;
    return true;
}

std::optional<Price> OrderBook::best_bid() const {
    if (bids_.empty()) return std::nullopt;
    return bids_.begin()->first;
}

std::optional<Price> OrderBook::best_ask() const {
    if (asks_.empty()) return std::nullopt;
    return asks_.begin()->first;
}

const Order* OrderBook::top(Side side) const {
    if (side == Side::Bid) {
        if (bids_.empty()) return nullptr;
        return &bids_.begin()->second.front();
    }
    if (asks_.empty()) return nullptr;
    return &asks_.begin()->second.front();
}

void OrderBook::consume(Side side, Quantity fill) {
    if (side == Side::Bid) {
        if (bids_.empty()) return;
        auto& order = bids_.begin()->second.front();
        order.remaining -= fill;
        if (order.remaining == 0) {
            order_map_.erase(order.id);
            bids_.begin()->second.pop_front();
            if (bids_.begin()->second.empty()) bids_.erase(bids_.begin());
        }
        return;
    }

    if (asks_.empty()) return;
    auto& order = asks_.begin()->second.front();
    order.remaining -= fill;
    if (order.remaining == 0) {
        order_map_.erase(order.id);
        asks_.begin()->second.pop_front();
        if (asks_.begin()->second.empty()) asks_.erase(asks_.begin());
    }
}

bool OrderBook::contains(OrderId id) const {
    return order_map_.count(id) > 0;
}

}  // namespace lob  