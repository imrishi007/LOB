#pragma once

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#include "lob/order_book.hpp"
#include "lob/types.hpp"

namespace lob {

struct Summary {
    int64_t events = 0;
    int64_t limit_bids = 0;
    int64_t limit_asks = 0;
    int64_t market_bids = 0;
    int64_t market_asks = 0;
    int64_t cancels = 0;
    int64_t reduces = 0;
    int64_t trades = 0;
    int64_t filled = 0;
    int64_t ofi = 0;

    double mid_sum = 0;
    int64_t mid_samples = 0;
    int64_t spread_sum_ticks = 0;
    int64_t spread_min_ticks = 0;
    int64_t spread_max_ticks = 0;

    void observe_book(const OrderBook& book, int64_t tick_size) {
        auto bid = book.best_bid();
        auto ask = book.best_ask();
        if (!bid || !ask) return;

        mid_sum += (*bid + *ask) / 2.0;
        ++mid_samples;

        int64_t spread = (*ask - *bid) / std::max<int64_t>(1, tick_size);
        spread_sum_ticks += spread;
        if (mid_samples == 1 || spread < spread_min_ticks) spread_min_ticks = spread;
        if (spread > spread_max_ticks) spread_max_ticks = spread;
    }

    double avg_mid() const {
        return mid_samples == 0 ? 0.0 : mid_sum / mid_samples;
    }

    double avg_spread_ticks() const {
        return mid_samples == 0 ? 0.0 : static_cast<double>(spread_sum_ticks) / mid_samples;
    }

    std::string render(int64_t tick_size) const;
};

}  // namespace lob