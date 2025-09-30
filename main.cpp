#include "common.hpp"
#include "knapsack_solver.hpp"
#include "scheduler.hpp"
#include "coin_change.hpp"
#include <vector>
#include <iomanip>

void printComplexities()
{
    std::cout << "\n=== COMPLEXITY ANALYSIS ===\n";
    std::cout << "========================================\n";
    std::cout << std::left << std::setw(25) << "Algorithm"
              << std::setw(20) << "Time Complexity"
              << std::setw(20) << "Space Complexity" << "\n";
    std::cout << "----------------------------------------\n";
    std::cout << std::setw(25) << "0/1 Knapsack DP"
              << std::setw(20) << "O(n*budget)"
              << std::setw(20) << "O(n*budget)" << "\n";
    std::cout << std::setw(25) << "Fractional Knapsack"
              << std::setw(20) << "O(n log n)"
              << std::setw(20) << "O(1)" << "\n";
    std::cout << std::setw(25) << "Activity Selection"
              << std::setw(20) << "O(n log n)"
              << std::setw(20) << "O(1)" << "\n";
    std::cout << std::setw(25) << "Job Sequencing"
              << std::setw(20) << "O(n log n)"
              << std::setw(20) << "O(n)" << "\n";
    std::cout << std::setw(25) << "Coin Change DP"
              << std::setw(20) << "O(n*amount)"
              << std::setw(20) << "O(amount)" << "\n";
    std::cout << "========================================\n";
}

void comparativeAnalysis(const std::vector<Project> &dpSelected,
                         const std::vector<Project> &greedySelected,
                         const std::vector<Project> &activities,
                         const std::pair<std::vector<Project>, int> &jobs)
{

    std::cout << "\n=== COMPARATIVE ANALYSIS ===\n";
    std::cout << "========================================\n";
    std::cout << std::left << std::setw(20) << "Algorithm"
              << std::setw(15) << "Projects"
              << std::setw(15) << "Total Profit"
              << std::setw(20) << "Optimality" << "\n";
    std::cout << "----------------------------------------\n";

    auto calculateTotalProfit = [](const std::vector<Project> &projects)
    {
        int total = 0;
        for (const auto &p : projects)
            total += p.profit;
        return total;
    };

    std::cout << std::setw(20) << "0/1 Knapsack DP"
              << std::setw(15) << dpSelected.size()
              << std::setw(15) << calculateTotalProfit(dpSelected)
              << std::setw(20) << "Optimal" << "\n";

    std::cout << std::setw(20) << "Fractional Knapsack"
              << std::setw(15) << greedySelected.size()
              << std::setw(15) << calculateTotalProfit(greedySelected)
              << std::setw(20) << "Approximate" << "\n";

    std::cout << std::setw(20) << "Activity Selection"
              << std::setw(15) << activities.size()
              << std::setw(15) << calculateTotalProfit(activities)
              << std::setw(20) << "Max Tasks" << "\n";

    std::cout << std::setw(20) << "Job Sequencing"
              << std::setw(15) << jobs.first.size()
              << std::setw(15) << jobs.second
              << std::setw(20) << "Max Profit" << "\n";
    std::cout << "========================================\n";

    // Key insights
    std::cout << "\n=== KEY INSIGHTS ===\n";
    std::cout << "• DP Knapsack guarantees optimal profit but requires more computation\n";
    std::cout << "• Greedy Knapsack is faster but may miss optimal solutions\n";
    std::cout << "• Activity Selection maximizes number of tasks completed\n";
    std::cout << "• Job Sequencing maximizes profit under deadline constraints\n";
}

void demonstrateAlgorithms(const std::string &filename, int budget, int timeSlots)
{
    // Load projects from file
    std::cout << "Loading projects from file: " << filename << "\n";
    auto projects = loadProjectsFromFile(filename);

    if (projects.empty())
    {
        std::cout << "No projects loaded. Using sample data.\n";
        projects = {
            {"Website", 5000, 8000, 30, 10},
            {"MobileApp", 8000, 12000, 45, 15},
            {"Database", 3000, 5000, 20, 8},
            {"Analytics", 2000, 3000, 25, 5},
            {"Security", 4000, 6000, 15, 12},
            {"AI_Model", 7000, 15000, 40, 20}};
    }

    std::cout << "\n=== RESOURCE ALLOCATION SYSTEM ===\n";
    std::cout << "Dataset: " << filename << "\n";
    std::cout << "Total Budget: " << budget << "\n";
    std::cout << "Total Time Slots: " << timeSlots << "\n";
    std::cout << "Available Projects: " << projects.size() << "\n";

    // 1. 0/1 Knapsack DP
    auto dpSelected = KnapsackSolver::solve01KnapsackDP(projects, budget);
    printProjects(dpSelected, "0/1 KNAPSACK (DP) - Optimal Project Selection");

    // 2. Fractional Knapsack Greedy
    auto greedySelected = KnapsackSolver::solveFractionalKnapsack(projects, budget);
    printProjects(greedySelected, "FRACTIONAL KNAPSACK (Greedy) - Project Selection");

    // 3. Activity Selection
    auto activities = Scheduler::activitySelection(projects);
    printProjects(activities, "ACTIVITY SELECTION - Maximum Non-overlapping Tasks");

    // 4. Job Sequencing
    auto jobs = Scheduler::jobSequencing(projects, timeSlots);
    std::cout << "\nJOB SEQUENCING - Maximum Profit with Deadlines:\n";
    std::cout << "========================================\n";
    printProjects(jobs.first, "Scheduled Jobs");
    std::cout << "Total Profit from Job Sequencing: " << jobs.second << "\n";
/*
    // 5. Coin Change Demonstration
    std::cout << "\n=== COIN CHANGE DEMONSTRATION ===\n";
    std::vector<int> coins = {1, 5, 10, 25};
    int amount = 63;

    int minCoins = CoinChange::minCoinsDP(amount, coins);
    int ways = CoinChange::waysToMakeAmountDP(amount, coins);

    std::cout << "Amount: " << amount << "\n";
    std::cout << "Coins available: {1, 5, 10, 25}\n";
    std::cout << "Minimum coins needed: " << minCoins << "\n";
    std::cout << "Number of ways to make amount: " << ways << "\n"; */

    // Comparative Analysis
    comparativeAnalysis(dpSelected, greedySelected, activities, jobs);

    // Complexity Analysis
    printComplexities();
}
void runAllDatasets()
{
    std::vector<std::tuple<std::string, int, int>> testCases = {
        //{"projects.txt", 15000, 30},
        //{"projects_tight_budget.txt", 2000, 20},
        //{"projects_high_value.txt", 50000, 100},
        {"projects_time_critical.txt", 5000, 10},
        {"projects_mixed.txt", 12000, 25}
        };

    for (const auto &testCase : testCases)
    {
        std::string filename = std::get<0>(testCase);
        int budget = std::get<1>(testCase);
        int timeSlots = std::get<2>(testCase);

        std::cout << "\n"
                  << std::string(60, '=') << "\n";
        std::cout << "TESTING DATASET: " << filename << "\n";
        std::cout << std::string(60, '=') << "\n";

        demonstrateAlgorithms(filename, budget, timeSlots);
    }
}

int main()
{
    // Option 1: Test specific dataset
    // demonstrateAlgorithms("projects_tight_budget.txt", 2000, 20);

    // Option 2: Run all datasets
    runAllDatasets();

    return 0;
}
