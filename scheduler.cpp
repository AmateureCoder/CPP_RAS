#include "scheduler.hpp"
#include <iostream>

std::vector<Project> Scheduler::activitySelection(std::vector<Project> projects)
{
    if (projects.empty())
        return {};

    // Improved: Sort by deadline (more realistic for activity selection)
    std::sort(projects.begin(), projects.end(), [](const Project &a, const Project &b)
              { return a.deadline < b.deadline; });

    std::vector<Project> selected;
    int currentTime = 0;

    for (const auto &proj : projects)
    {
        // Check if project can be scheduled without missing deadline
        if (currentTime + proj.duration <= proj.deadline)
        {
            selected.push_back(proj);
            currentTime += proj.duration;
        }
    }

    return selected;
}

std::pair<std::vector<Project>, int> Scheduler::jobSequencing(std::vector<Project> projects, int timeSlots)
{
    if (projects.empty())
        return {{}, 0};

    // Sort by profit descending
    std::sort(projects.begin(), projects.end(), [](const Project &a, const Project &b)
              { return a.profit > b.profit; });

    std::vector<bool> slot(timeSlots, false);
    std::vector<Project> result(timeSlots);
    int totalProfit = 0;

    for (const auto &proj : projects)
    {
        // Find latest available slot before deadline
        for (int j = std::min(timeSlots, proj.deadline) - 1; j >= 0; j--)
        {
            if (!slot[j])
            {
                slot[j] = true;
                result[j] = proj;
                totalProfit += proj.profit;
                break;
            }
        }
    }

    // Remove empty slots
    std::vector<Project> scheduled;
    for (int i = 0; i < timeSlots; i++)
    {
        if (slot[i])
        {
            scheduled.push_back(result[i]);
        }
    }

    return {scheduled, totalProfit};
}