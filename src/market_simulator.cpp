#include "lob/market_simulator.hpp"

#include <algorithm>

namespace lob {

MarketSimulator::MarketSimulator(OrderBook& book, MatchingEngine& engine, const Config& cfg)
    : book_(book), engine_(engine), cfg_(cfg), rng_(cfg.seed) {
    inter_ = std::exponential_distribution<double>(cfg.arrival_rate);
}

void MarketSimulator::run(const Observer& observer) {
    fair_ = cfg_.start_price;
    double sim_time = 0.0;

    for (uint64_t i = 0; i < cfg_.steps; ++i) {
        sim_time += inter_(rng_);
        time_ = static_cast<int64_t>(sim_time * 1'000.0);

        step();

        ++summary_.events;
        summary_.observe_book(book_, cfg_.tick_size);
        if (observer) observer(book_, static_cast<int64_t>(i));
    }
}

void MarketSimulator::step() {
    fair_ += static_cast<Price>(std::llround(normal_(rng_) * cfg_.volatility));

    const double r = uni_(rng_);
    if (r < 0.30) {
        process_into_book(make_limit(Side::Bid));
        ++summary_.limit_bids;
    } else if (r < 0.60) {
        process_into_book(make_limit(Side::Ask));
        ++summary_.limit_asks;
    } else if (r < 0.72) {
        process_into_book(make_market(Side::Bid));
        ++summary_.market_bids;
    } else if (r < 0.84) {
        process_into_book(make_market(Side::Ask));
        ++summary_.market_asks;
    } else if (r < 0.95) {
        do_cancel();
        ++summary_.cancels;
    } else {
        do_reduce();
        ++summary_.reduces;
    }
}

Order MarketSimulator::make_limit(Side side) {
    const int64_t offset = static_cast<int64_t>(uni_(rng_) * cfg_.max_offset_ticks) + 1;
    const Price price = (side == Side::Bid)
                            ? fair_ - offset * cfg_.tick_size
                            : fair_ + offset * cfg_.tick_size;
    const Quantity qty = static_cast<Quantity>(uni_(rng_) * 90) + 10;

    return Order{next_id_++, side, OrderType::Limit, std::max<Price>(0, price), qty, qty, time_};
}

Order MarketSimulator::make_market(Side side) {
    const Quantity qty = static_cast<Quantity>(uni_(rng_) * 90) + 10;
    return Order{next_id_++, side, OrderType::Market, 0, qty, qty, time_};
}

void MarketSimulator::process_into_book(Order order) {
    std::vector<Trade> trades = engine_.process(order);

    summary_.trades += static_cast<int64_t>(trades.size());
    for (const Trade& t : trades) {
        summary_.filled += static_cast<int64_t>(t.quantity);
        if (!book_.contains(t.maker_id)) live_orders_.erase(t.maker_id);
        if (!book_.contains(t.taker_id)) live_orders_.erase(t.taker_id);
    }

    const int64_t signed_qty =
        (order.side == Side::Bid) ? static_cast<int64_t>(order.quantity)
                                  : -static_cast<int64_t>(order.quantity);
    summary_.ofi += signed_qty;

    if (book_.contains(order.id))
        live_orders_.insert(order.id);
    else
        live_orders_.erase(order.id);
}

void MarketSimulator::do_cancel() {
    if (live_orders_.empty()) return;
    auto it = live_orders_.begin();
    std::advance(it, static_cast<int64_t>(uni_(rng_) * live_orders_.size()));
    const OrderId id = *it;
    if (book_.cancel(id)) live_orders_.erase(id);
}

void MarketSimulator::do_reduce() {
    if (live_orders_.empty()) return;
    auto it = live_orders_.begin();
    std::advance(it, static_cast<int64_t>(uni_(rng_) * live_orders_.size()));
    const OrderId id = *it;
    const Quantity amount = static_cast<Quantity>(uni_(rng_) * 50) + 1;
    if (book_.reduce(id, amount)) {
        if (!book_.contains(id)) live_orders_.erase(id);
    }
}

}  // namespace lob