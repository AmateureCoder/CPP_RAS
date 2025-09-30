#ifndef KNAPSACK_SOLVER_HPP
#define KNAPSACK_SOLVER_HPP

#include "common.hpp"

class KnapsackSolver
{
public:
    // 0/1 Knapsack using Dynamic Programming
    static std::vector<Project> solve01KnapsackDP(const std::vector<Project> &projects, int budget);

    // Fractional Knapsack using Greedy approach
    static std::vector<Project> solveFractionalKnapsack(std::vector<Project> projects, int budget);

private:
    static std::vector<Project> backtrackProjects(const std::vector<Project> &projects,
                                                  const std::vector<std::vector<int>> &dp, int budget);
};

#endif