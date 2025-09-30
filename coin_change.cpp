#include "coin_change.hpp"
#include <vector>
#include <algorithm>
#include <climits>

int CoinChange::minCoinsDP(int amount, const std::vector<int> &coins)
{
    std::vector<int> dp(amount + 1, INT_MAX);
    dp[0] = 0;

    for (int i = 1; i <= amount; i++)
    {
        for (int coin : coins)
        {
            if (coin <= i && dp[i - coin] != INT_MAX)
            {
                dp[i] = std::min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

int CoinChange::waysToMakeAmountDP(int amount, const std::vector<int> &coins)
{
    std::vector<int> dp(amount + 1, 0);
    dp[0] = 1;

    for (int coin : coins)
    {
        for (int i = coin; i <= amount; i++)
        {
            dp[i] += dp[i - coin];
        }
    }

    return dp[amount];
}