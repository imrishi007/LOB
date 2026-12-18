#pragma once

#include <functional>
#include <random>
#include <unordered_map>
#include <unordered_set>

#include "lob/matching_engine.hpp"
#include "lob/metrics.hpp"
#include "lob/order_book.hpp"
#include "lob/types.hpp"

namespace lob {

class MarketSimulator {
public:
    struct Config {
        Price start_price = 100'00;
        int64_t tick_size = 1;
        int64_t max_offset_ticks = 5;
        double arrival_rate = 50.0;
        double volatility = 0.05;
        uint64_t steps = 100'000;
        uint64_t seed = 12345;
    };

    using Observer = std::function<void(const OrderBook&, int64_t event)>;

    MarketSimulator(OrderBook& book, MatchingEngine& engine, const Config& cfg);

    void run(const Observer& observer);
    const Summary& summary() const { return summary_; }

private:
    void step();
    Order make_limit(Side side);
    Order make_market(Side side);
    void process_into_book(Order order);
    void do_cancel();
    void do_reduce();

    OrderBook& book_;
    MatchingEngine& engine_;
    Config cfg_;

    uint64_t next_id_ = 1;
    int64_t time_ = 0;
    Price fair_ = 0;

    std::mt19937 rng_;
    std::uniform_real_distribution<double> uni_{0.0, 1.0};
    std::normal_distribution<double> normal_{0.0, 1.0};
    std::exponential_distribution<double> inter_{1.0};

    std::unordered_set<OrderId> live_orders_;
    Summary summary_;
};

}  // namespace lob