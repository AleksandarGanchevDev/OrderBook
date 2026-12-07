#pragma once

#include "ob/types.hpp"

namespace ob
{
    struct Trade
    {
        OrderId buyId;
        OrderId sellId;
        Price price;
        Quantity quantity;
    };
}