#include "lob/matching_engine.hpp"

#include <algorithm>

namespace lob {

MatchingEngine::MatchingEngine(OrderBook& book) : book_(book) {}

std::vector<Trade> MatchingEngine::process(Order order) {
    std::vector<Trade> trades;

    const Side maker_side = (order.side == Side::Bid) ? Side::Ask : Side::Bid;

    while (order.remaining > 0) {
        const Order* maker = book_.top(maker_side);
        if (maker == nullptr) break;

        if (order.type == OrderType::Limit) {
            const bool crosses = (order.side == Side::Bid)
                                     ? (maker->price <= order.price)
                                     : (maker->price >= order.price);
            if (!crosses) break;
        }

        const Quantity fill = std::min(order.remaining, maker->remaining);
        trades.push_back(Trade{maker->price, fill, order.id, maker->id, order.time});

        order.remaining -= fill;
        book_.consume(maker_side, fill);
    }

    if (order.remaining > 0 && order.type == OrderType::Limit) {
        book_.insert(order);
    }

    return trades;
}

}  // namespace lob