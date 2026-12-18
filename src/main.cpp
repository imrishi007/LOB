#include <algorithm>
#include <cstdio>
#include <optional>
#include <string>

#include "lob/market_simulator.hpp"
#include "lob/matching_engine.hpp"
#include "lob/metrics.hpp"
#include "lob/order_book.hpp"

namespace {

std::string dollars(lob::Price cents) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%lld.%02lld",
                  static_cast<long long>(cents / 100),
                  static_cast<long long>(cents % 100));
    return buf;
}

std::string optional_dollars(const std::optional<lob::Price>& p) {
    return p ? dollars(*p) : std::string("   ---  ");
}

void print_snapshot(const lob::OrderBook& book, int64_t event, int64_t tick_size) {
    if (event % 10'000 != 0) return;

    const auto bid = book.best_bid();
    const auto ask = book.best_ask();

    char line[256];
    std::snprintf(line, sizeof line,
                  "[event %6lld] bid=%s  ask=%s  spread=%lld ticks  "
                  "bidQty=%lld askQty=%lld",
                  static_cast<long long>(event),
                  optional_dollars(bid).c_str(),
                  optional_dollars(ask).c_str(),
                  static_cast<long long>(
                      (bid && ask) ? (*ask - *bid) / std::max<int64_t>(1, tick_size) : -1),
                  static_cast<long long>(bid ? book.top(lob::Side::Bid)->remaining : 0),
                  static_cast<long long>(ask ? book.top(lob::Side::Ask)->remaining : 0));
    std::printf("%s\n", line);
}

}  // namespace

int main() {
    lob::MarketSimulator::Config cfg;
    cfg.steps = 200'000;

    lob::OrderBook book;
    lob::MatchingEngine engine(book);
    lob::MarketSimulator sim(book, engine, cfg);

    sim.run([&](const lob::OrderBook& b, int64_t event) {
        print_snapshot(b, event, cfg.tick_size);
    });

    std::printf("\n");

    const lob::Summary& s = sim.summary();
    std::printf("%s\n", s.render(cfg.tick_size).c_str());
    std::printf("sampled avg mid: %.2f (fair value ended near %s)\n",
                s.avg_mid() / 100.0, dollars(cfg.start_price).c_str());

    return 0;
}