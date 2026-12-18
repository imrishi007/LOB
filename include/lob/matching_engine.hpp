#pragma once

#include <vector>

#include "lob/order_book.hpp"
#include "lob/types.hpp"

namespace lob {

class MatchingEngine {
public:
    explicit MatchingEngine(OrderBook& book);

    std::vector<Trade> process(Order order);

private:
    OrderBook& book_;
};

}  // namespace lob