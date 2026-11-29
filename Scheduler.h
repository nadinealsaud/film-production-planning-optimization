#pragma once
#include "Schedule.h"
#include <vector>
#include <limits>
#include <utility>

using namespace std;

class Scheduler
{
private:
    int validScheduleCount = 0;
    int bestRentalDays = numeric_limits<int>::max();
    Schedule bestSchedule;
    long long branchAndBoundNodes = 0;
    long long exhaustiveNodes = 0;

    int countAvailableOptions(
        const Scene& scene,
        const vector<Location>& locations,
        int numberOfDays)
    {
        int count = 0;

        for (int day = 1; day <= numberOfDays; day++)
        {
            for (const Location& location : locations)
            {
                bool locationAvailable = false;

                for (int availableDay : location.availableDays)
                {
                    if (availableDay == day)
                    {
                        locationAvailable = true;
                        break;
                    }
                }

                if (!locationAvailable)
                {
                    continue;
                }

                bool allActorsAvailable = true;

                for (const Actor& actor : scene.actors)
                {
                    bool actorAvailable = false;

                    for (int availableDay : actor.availableDays)
                    {
                        if (availableDay == day)
                        {
                            actorAvailable = true;
                            break;
                        }
                    }

                    if (!actorAvailable)
                    {
                        allActorsAvailable = false;
                        break;
                    }
                }

                if (allActorsAvailable)
                {
                    count++;
                }
            }
        }

        return count;
    }
    int countRentalDays(const Schedule& schedule)
    {
        vector<pair<int, int>> usedLocationDays;

        for (const Schedule::Assignment& assignment :
            schedule.assignments)
        {
            pair<int, int> locationDay(
                assignment.location.id,
                assignment.day);

            bool alreadyCounted = false;

            for (const pair<int, int>& existing : usedLocationDays)
            {
                if (existing == locationDay)
                {
                    alreadyCounted = true;
                    break;
                }
            }

            if (!alreadyCounted)
            {
                usedLocationDays.push_back(locationDay);
            }
        }

        return static_cast<int>(usedLocationDays.size());
    }


    void branchAndBoundSearch(
        Schedule& schedule,
        const vector<Scene>& scenes,
        const vector<Location>& locations,
        int numberOfDays,
        int minimumRentalDays)
    {
        if (schedule.assignments.size() == scenes.size())
        {
            int rentalDays = countRentalDays(schedule);

            if (rentalDays < bestRentalDays)
            {
                bestRentalDays = rentalDays;
                bestSchedule = schedule;
            }

            return;
        }

        int currentRentalDays = countRentalDays(schedule);

        int lowerBound = max(currentRentalDays, minimumRentalDays);

        if (lowerBound >= bestRentalDays)
            return;

        const Scene& scene = scenes[schedule.assignments.size()];

        for (int day = 1; day <= numberOfDays; day++)
        {
            for (const Location& location : locations)
            {
                branchAndBoundNodes++;

                Schedule::Assignment assignment;
                assignment.scene = scene;
                assignment.day = day;
                assignment.location = location;

                schedule.assignments.push_back(assignment);

                if (schedule.isValid())
                {
                    branchAndBoundSearch(
                        schedule, scenes, locations,
                        numberOfDays, minimumRentalDays);
                }

                schedule.assignments.pop_back();
            }
        }
    }

    void findAllSchedules(
        Schedule& schedule,
        const vector<Scene>& scenes,
        const vector<Location>& locations,
        int numberOfDays)
    {
        if (schedule.assignments.size() == scenes.size())
        {
            validScheduleCount++;

            int rentalDays = 0;

            for (const Schedule::Assignment& assignment :
                schedule.assignments)
            {
                bool alreadyCounted = false;

                for (const Schedule::Assignment& other :
                    schedule.assignments)
                {
                    if (other.location.id == assignment.location.id &&
                        other.day == assignment.day &&
                        other.scene.id < assignment.scene.id)
                    {
                        alreadyCounted = true;
                        break;
                    }
                }

                if (!alreadyCounted)
                    rentalDays++;
            }

            if (rentalDays < bestRentalDays)
            {
                bestRentalDays = rentalDays;
                bestSchedule = schedule;
            }

            return;
        }

        const Scene& scene = scenes[schedule.assignments.size()];

        for (int day = 1; day <= numberOfDays; day++)
        {
            for (const Location& location : locations)
            {
                exhaustiveNodes++;
                Schedule::Assignment assignment;
                assignment.scene = scene;
                assignment.day = day;
                assignment.location = location;

                schedule.assignments.push_back(assignment);

                if (schedule.isValid())
                {
                    findAllSchedules(
                        schedule, scenes, locations, numberOfDays);
                }

                schedule.assignments.pop_back();
            }
        }
    }

public:
    Schedule branchAndBound(
        const vector<Scene>& scenes,
        const vector<Location>& locations,
        int numberOfDays)
    {
        branchAndBoundNodes = 0;
        bestRentalDays = numeric_limits<int>::max();
        bestSchedule = Schedule();

        Schedule initialSchedule;

        if (backtrack(
            initialSchedule, scenes, locations,
            numberOfDays, false))
        {
            bestSchedule = initialSchedule;
            bestRentalDays = countRentalDays(initialSchedule);
        }

        else
        {
            bestRentalDays = numeric_limits<int>::max();
        }

        int totalHours = 0;

        for (const Scene& scene : scenes)
        {
            totalHours += scene.duration;
        }

        int minimumRentalDays = (totalHours + 7) / 8;

        Schedule schedule;

        branchAndBoundSearch(
            schedule, scenes, locations,
            numberOfDays, minimumRentalDays);

        return bestSchedule;
    }
    Schedule exhaustiveSearch(
        const vector<Scene>& scenes,
        const vector<Location>& locations,
        int numberOfDays)
    {
        validScheduleCount = 0;
        exhaustiveNodes = 0;
        bestRentalDays = numeric_limits<int>::max();
        bestSchedule = Schedule();

        Schedule schedule;

        findAllSchedules(
            schedule, scenes, locations, numberOfDays);

        return bestSchedule;
    }

    int getValidScheduleCount()
    {
        return validScheduleCount;
    }

    long long getBranchAndBoundNodes()
    {
        return branchAndBoundNodes;
    }

    long long getExhaustiveNodes()
    {
        return exhaustiveNodes;
    }

    int getBestRentalDays()
    {
        return bestRentalDays;
    }
    bool backtrack(
        Schedule& schedule,
        const vector<Scene>& scenes,
        const vector<Location>& locations,
        int numberOfDays,
        bool useHeuristic = true)
    {
        if (schedule.assignments.size() == scenes.size())
        {
            return true;
        }

        int selectedIndex = -1;
        int fewestOptions = numeric_limits<int>::max();

        for (int i = 0; i < static_cast<int>(scenes.size()); i++)
        {
            bool alreadyAssigned = false;

            for (const Schedule::Assignment& assignment : schedule.assignments)
            {
                if (assignment.scene.id == scenes[i].id)
                {
                    alreadyAssigned = true;
                    break;
                }
            }

            if (alreadyAssigned)
            {
                continue;
            }

            if (!useHeuristic)
            {
                selectedIndex = i;
                break;
            }

            int options = countAvailableOptions(
                scenes[i], locations, numberOfDays);

            if (options < fewestOptions)
            {
                fewestOptions = options;
                selectedIndex = i;
            }
        }

        if (selectedIndex == -1 ||
            (useHeuristic && fewestOptions == 0))
        {
            return false;
        }

        const Scene& scene = scenes[selectedIndex];

        for (int day = 1; day <= numberOfDays; day++)
        {
            for (const Location& location : locations)
            {
                Schedule::Assignment assignment;
                assignment.scene = scene;
                assignment.day = day;
                assignment.location = location;

                schedule.assignments.push_back(assignment);

                if (schedule.isValid())
                {
                    if (backtrack(
                        schedule, scenes, locations,
                        numberOfDays, useHeuristic))
                    {
                        return true;
                    }
                }

                schedule.assignments.pop_back();
            }
        }

        return false;
    }
};
