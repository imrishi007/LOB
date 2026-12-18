#include "lob/metrics.hpp"

namespace lob {

std::string Summary::render(int64_t tick_size) const {
    std::string out;
    out += "===== Simulation summary =====\n";
    out += "events:             " + std::to_string(events) + "\n";
    out += "  limit bids:       " + std::to_string(limit_bids) + "\n";
    out += "  limit asks:       " + std::to_string(limit_asks) + "\n";
    out += "  market buys:      " + std::to_string(market_bids) + "\n";
    out += "  market sells:     " + std::to_string(market_asks) + "\n";
    out += "  cancels:          " + std::to_string(cancels) + "\n";
    out += "  reduces:          " + std::to_string(reduces) + "\n";
    out += "trades:             " + std::to_string(trades) + "\n";
    out += "units filled:       " + std::to_string(filled) + "\n";
    out += "directional order flow imbalance: " + std::to_string(ofi) + "\n";
    out += "avg mid price:      " + std::to_string(avg_mid() / 100.0) + "\n";
    out += "avg spread:         " + std::to_string(avg_spread_ticks()) + " ticks (" +
           std::to_string(tick_size) + "-cent ticks)\n";
    out += "spread range:       [" + std::to_string(spread_min_ticks) + ", " +
           std::to_string(spread_max_ticks) + "] ticks\n";
    out += "=============================";
    return out;
}

}  // namespace lob