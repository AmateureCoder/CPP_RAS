#include "knapsack_solver.hpp"

std::vector<Project> KnapsackSolver::solve01KnapsackDP(const std::vector<Project> &projects, int budget)
{
    int n = projects.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(budget + 1, 0));

    // Build DP table
    for (int i = 1; i <= n; i++)
    {
        for (int w = 1; w <= budget; w++)
        {
            if (projects[i - 1].cost <= w)
            {
                dp[i][w] = std::max(dp[i - 1][w],
                                    projects[i - 1].profit + dp[i - 1][w - projects[i - 1].cost]);
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    return backtrackProjects(projects, dp, budget);
}

std::vector<Project> KnapsackSolver::backtrackProjects(const std::vector<Project> &projects,
                                                       const std::vector<std::vector<int>> &dp, int budget)
{
    std::vector<Project> selected;
    int n = projects.size();
    int w = budget;

    for (int i = n; i > 0 && w > 0; i--)
    {
        if (dp[i][w] != dp[i - 1][w])
        {
            selected.push_back(projects[i - 1]);
            w -= projects[i - 1].cost;
        }
    }

    return selected;
}

std::vector<Project> KnapsackSolver::solveFractionalKnapsack(std::vector<Project> projects, int budget)
{
    // Sort by profit-to-cost ratio (greedy criterion)
    std::sort(projects.begin(), projects.end(), [](const Project &a, const Project &b)
              { return (double)a.profit / a.cost > (double)b.profit / b.cost; });

    std::vector<Project> selected;
    int remainingBudget = budget;

    for (const auto &proj : projects)
    {
        if (proj.cost <= remainingBudget)
        {
            selected.push_back(proj);
            remainingBudget -= proj.cost;
        }
    }

    return selected;
}