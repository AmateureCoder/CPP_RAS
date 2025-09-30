#ifndef COIN_CHANGE_HPP
#define COIN_CHANGE_HPP

#include <vector>

class CoinChange
{
public:
    // Minimum coins needed to make amount (DP approach)
    static int minCoinsDP(int amount, const std::vector<int> &coins);

    // Number of ways to make amount (DP approach)
    static int waysToMakeAmountDP(int amount, const std::vector<int> &coins);
};

#endif