#ifndef COMMON_HPP
#define COMMON_HPP

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>

struct Project
{
    std::string name;
    int cost;     // Resource needed
    int profit;   // Expected return
    int deadline; // Deadline for scheduling
    int duration; // Duration in time slots

    // ADD DEFAULT CONSTRUCTOR
    Project() : name(""), cost(0), profit(0), deadline(0), duration(0) {}

    Project(std::string n, int c, int p, int d, int dur)
        : name(n), cost(c), profit(p), deadline(d), duration(dur) {}
};

// Utility functions
// ADD INLINE KEYWORD to avoid multiple definition errors
inline void printProjects(const std::vector<Project> &projects, const std::string &title)
{
    std::cout << "\n"
              << title << ":\n";
    std::cout << "========================================\n";
    int totalProfit = 0, totalCost = 0;

    for (const auto &proj : projects)
    {
        std::cout << std::left << std::setw(4) << "Project: " << std::setw(20) << proj.name
                  << " | Cost: " << std::setw(8) << proj.cost
                  << " | Profit: " << std::setw(8) << proj.profit
                  << " | Deadline: " << std::setw(8) << proj.deadline
                  << " | Duration: " << std::setw(8) << proj.duration << "\n";
        totalProfit += proj.profit;
        totalCost += proj.cost;
    }
    std::cout << "----------------------------------------\n";
    std::cout << "Total Projects: " << projects.size()
              << " | Total Cost: " << totalCost
              << " | Total Profit: " << totalProfit << "\n";
    std::cout << "========================================\n";
}

inline std::vector<Project> loadProjectsFromFile(const std::string &filename)
{
    std::ifstream file(filename);
    std::vector<Project> projects;
    std::string line;

    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string name;
        int cost, profit, deadline, duration;

        if (iss >> name >> cost >> profit >> deadline >> duration)
        {
            projects.emplace_back(name, cost, profit, deadline, duration);
        }
    }
    return projects;
}

#endif