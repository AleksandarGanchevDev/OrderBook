#include <iostream>
#include <optional>

#include "ob/order_book.hpp"

void printPrice(const char *label, std::optional<ob::Price> p)
{
    std::cout << label << ": ";
    if (p)
        std::cout << *p;
    else
        std::cout << "none";
    std::cout << '\n';
}

void printTrades(const char *label, const std::vector<ob::Trade> &trades)
{
    std::cout << label << " (" << trades.size() << " trades):\n";
    for (const auto &t : trades)
    {
        std::cout << "  buy=" << t.buyId
                  << " sell=" << t.sellId
                  << " price=" << t.price
                  << " qty=" << t.quantity << '\n';
    }
}

int main()
{
    ob::OrderBook book;

    // Seed resting book
    book.add({1, ob::Side::Sell, 9501, 10});
    book.add({2, ob::Side::Sell, 9501, 40});
    book.add({3, ob::Side::Sell, 9502, 30});
    book.add({4, ob::Side::Buy, 9500, 25});

    // Buy 60 @ 9502 walks 9501 (10 w/ #1, 40 w/ #2) and partially fills 9502 (10 w/ #3)
    printTrades("Add Buy 60@9502 (#5)", book.add({5, ob::Side::Buy, 9502, 60}));

    // Buy 10 @ 9500 rests behind #4
    printTrades("Add Buy 10@9500 (#6)", book.add({6, ob::Side::Buy, 9500, 10}));

    // Sell 30 @ 9500 fills #4 (25) and partially fills #6 (5), leaving 5 on #6
    printTrades("Add Sell 30@9500 (#7)", book.add({7, ob::Side::Sell, 9500, 30}));

    std::cout << std::boolalpha;
    std::cout << "cancel(2): " << book.cancel(2) << '\n'; // false (already filled)
    std::cout << "cancel(6): " << book.cancel(6) << '\n'; // true (cancels remaining 5)

    printPrice("BestBid", book.bestBid()); // none
    printPrice("BestAsk", book.bestAsk()); // 9502 (20 left on #3)
    
    return 0;
}