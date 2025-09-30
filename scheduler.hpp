#ifndef SCHEDULER_HPP
#define SCHEDULER_HPP

#include "common.hpp"
#include <utility> // for std::pair

class Scheduler
{
public:
    // Activity Selection - Maximize number of non-overlapping activities
    static std::vector<Project> activitySelection(std::vector<Project> projects);

    // Job Sequencing with Deadlines - Returns projects and total profit
    static std::pair<std::vector<Project>, int> jobSequencing(std::vector<Project> projects, int timeSlots);
};

#endif