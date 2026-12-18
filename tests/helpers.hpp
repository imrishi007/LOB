#pragma once

#include "lob/types.hpp"

inline lob::Order make_order(lob::OrderId id, lob::Side side, lob::OrderType type,
                             lob::Price price, lob::Quantity qty) {
    return lob::Order{id, side, type, price, qty, qty, 0};
}