#include "ob/order_book.hpp"

#include <algorithm>
#include <iterator>

namespace ob
{
    std::vector<Trade> OrderBook::add(const Order &order)
    {
        if (orders_.contains(order.id) || order.quantity == 0)
        {
            return {};
        }

        Order incoming = order;
        std::vector<Trade> trades;

        auto matchAgainst = [&](auto &book, auto priceCrosses)
        {
            while (incoming.quantity > 0 && !book.empty() && priceCrosses(incoming.price, book.begin()->first))
            {
                auto levelIt = book.begin();
                auto &queue = levelIt->second;

                while (incoming.quantity > 0 && !queue.empty())
                {
                    Order &resting = queue.front();
                    Quantity tradeQty = std::min(incoming.quantity, resting.quantity);

                    const bool incomingIsBuy = (incoming.side == Side::Buy);
                    trades.push_back(Trade{
                        .buyId = incomingIsBuy ? incoming.id : resting.id,
                        .sellId = incomingIsBuy ? resting.id : incoming.id,
                        .price = resting.price,
                        .quantity = tradeQty,
                    });
                    incoming.quantity -= tradeQty;
                    resting.quantity -= tradeQty;

                    if (resting.quantity == 0)
                    {
                        orders_.erase(resting.id);
                        queue.pop_front();
                    }
                }

                if (queue.empty())
                    book.erase(levelIt);
            }
        };

        if (incoming.side == Side::Buy)
            matchAgainst(asks_, std::greater_equal<Price>{});
        else
            matchAgainst(bids_, std::less_equal<Price>{});

        if (incoming.quantity > 0)
        {
            auto &level = (incoming.side == Side::Buy) ? bids_[incoming.price] : asks_[incoming.price];
            level.push_back(incoming);
            orders_[incoming.id] = std::prev(level.end());
        }

        return trades;
    }

    bool OrderBook::cancel(OrderId id)
    {
        auto found = orders_.find(id);
        if (found == orders_.end())
            return false;

        auto orderIt = found->second;
        Price price = orderIt->price;
        Side side = orderIt->side;

        if (side == Side::Buy)
        {
            auto level = bids_.find(price);
            level->second.erase(orderIt);
            if (level->second.empty())
                bids_.erase(level);
        }
        else
        {
            auto level = asks_.find(price);
            level->second.erase(orderIt);
            if (level->second.empty())
                asks_.erase(level);
        }

        orders_.erase(found);

        return true;
    }

    std::optional<Price> OrderBook::bestBid() const
    {
        if (bids_.empty())
            return std::nullopt;
        return bids_.begin()->first;
    }

    std::optional<Price> OrderBook::bestAsk() const
    {
        if (asks_.empty())
            return std::nullopt;
        return asks_.begin()->first;
    }
}