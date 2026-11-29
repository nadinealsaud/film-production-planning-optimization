#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include "SimulatedAnnealing.cpp"
#include "Scene.h"
#include "Actor.h"
#include "Location.h"
#include "Schedule.h"
#include "Scheduler.h"
#include <cstdlib>
#include <ctime>

using namespace std;

Scene createScene(int id, int duration, const vector<Actor>& actors)
{
    Scene scene;
    scene.id = id;
    scene.duration = duration;
    scene.actors = actors;

    return scene;
}


void generateRandomScenario(
    vector<Scene>& scenes,
    vector<Location>& locations,
    int& numberOfDays)
{
    scenes.clear();
    locations.clear();

    numberOfDays = 3;

    int numberOfScenes = 4 + rand() % 4;

    vector<Actor> actors(3);

    for (int i = 0; i < 3; i++)
    {
        actors[i].id = i + 1;
        actors[i].name = "Actor " + to_string(i + 1);
    }

    for (int i = 0; i < 2; i++)
    {
        Location location;
        location.id = i + 1;
        location.name = "Location " + to_string(i + 1);
        locations.push_back(location);
    }

    vector<int> sceneDays(numberOfScenes);
    vector<int> sceneLocations(numberOfScenes);
    vector<int> sceneDurations(numberOfScenes);
    vector<vector<int>> sceneActors(numberOfScenes);

    int dailyHours[4] = { 0, 0, 0, 0 };

    for (int i = 0; i < numberOfScenes; i++)
    {
        sceneDurations[i] = 1 + rand() % 3;

        vector<int> possibleDays;

        for (int day = 1; day <= numberOfDays; day++)
        {
            if (dailyHours[day] + sceneDurations[i] <= 8)
                possibleDays.push_back(day);
        }

        int day = possibleDays[rand() % possibleDays.size()];

        sceneDays[i] = day;
        dailyHours[day] += sceneDurations[i];

        sceneLocations[i] = rand() % 2;

        int firstActor = rand() % 3;
        sceneActors[i].push_back(firstActor);

        if (rand() % 2 == 0)
        {
            int secondActor;

            do
            {
                secondActor = rand() % 3;
            } while (secondActor == firstActor);

            sceneActors[i].push_back(secondActor);
        }
    }

    for (int i = 0; i < numberOfScenes; i++)
    {
        for (int actorIndex : sceneActors[i])
        {
            int day = sceneDays[i];

            if (find(
                actors[actorIndex].availableDays.begin(),
                actors[actorIndex].availableDays.end(),
                day) == actors[actorIndex].availableDays.end())
            {
                actors[actorIndex].availableDays.push_back(day);
            }
        }
    }

    for (Actor& actor : actors)
    {
        for (int day = 1; day <= numberOfDays; day++)
        {
            if (rand() % 2 == 0 &&
                find(actor.availableDays.begin(),
                    actor.availableDays.end(), day)
                == actor.availableDays.end())
            {
                actor.availableDays.push_back(day);
            }
        }
    }

    for (int i = 0; i < numberOfScenes; i++)
    {
        int locationIndex = sceneLocations[i];
        int day = sceneDays[i];

        if (find(
            locations[locationIndex].availableDays.begin(),
            locations[locationIndex].availableDays.end(),
            day) == locations[locationIndex].availableDays.end())
        {
            locations[locationIndex].availableDays.push_back(day);
        }
    }

    for (Location& location : locations)
    {
        for (int day = 1; day <= numberOfDays; day++)
        {
            if (rand() % 2 == 0 &&
                find(location.availableDays.begin(),
                    location.availableDays.end(), day)
                == location.availableDays.end())
            {
                location.availableDays.push_back(day);
            }
        }
    }

    for (int i = 0; i < numberOfScenes; i++)
    {
        vector<Actor> sceneActorList;

        for (int actorIndex : sceneActors[i])
        {
            sceneActorList.push_back(actors[actorIndex]);
        }

        scenes.push_back(createScene(
            i + 1,
            sceneDurations[i],
            sceneActorList));
    }
}


int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    Actor actor1;
    actor1.id = 1;
    actor1.name = "Anna";
    actor1.availableDays = { 1, 2, 4 };

    Actor actor2;
    actor2.id = 2;
    actor2.name = "Mark";
    actor2.availableDays = { 1, 2, 3, 4 };

    Actor actor3;
    actor3.id = 3;
    actor3.name = "Sara";
    actor3.availableDays = { 2, 3, 4 };

    vector<Scene> scenes;
    scenes.push_back(createScene(1, 2, { actor1 }));
    scenes.push_back(createScene(2, 3, { actor1, actor2 }));
    scenes.push_back(createScene(3, 1, { actor2 }));
    scenes.push_back(createScene(4, 4, { actor1, actor3 }));
    scenes.push_back(createScene(5, 2, { actor3 }));
    scenes.push_back(createScene(6, 3, { actor1, actor2 }));
    scenes.push_back(createScene(7, 2, { actor2, actor3 }));
    scenes.push_back(createScene(8, 1, { actor1, actor3 }));
    scenes.push_back(createScene(9, 2, { actor1, actor2 }));
    scenes.push_back(createScene(10, 1, { actor2, actor3 }));
    scenes.push_back(createScene(11, 2, { actor1 }));
    scenes.push_back(createScene(12, 1, { actor2, actor3 }));
    scenes.push_back(createScene(13, 3, { actor1, actor2 }));
    scenes.push_back(createScene(14, 2, { actor3 }));
    scenes.push_back(createScene(15, 1, { actor1, actor3 }));

    Location location1;
    location1.id = 1;
    location1.name = "Palace";
    location1.availableDays = { 1, 3, 4 };

    Location location2;
    location2.id = 2;
    location2.name = "Studio";
    location2.availableDays = { 2, 3 };

    vector<Location> locations;
    locations.push_back(location1);
    locations.push_back(location2);

    Schedule schedule1;

    Scheduler scheduler;

    auto start = chrono::high_resolution_clock::now();

    bool foundSchedule =
        scheduler.backtrack(schedule1, scenes, locations, 4, false);

    auto end = chrono::high_resolution_clock::now();

    auto runtime =
        chrono::duration_cast<chrono::microseconds>(end - start).count();

    if (foundSchedule)
    {
        cout << "Backtracking found a valid schedule.\n";

        for (const Schedule::Assignment& assignment : schedule1.assignments)
        {
            cout << "Scene " << assignment.scene.id;
            cout << " is scheduled on day ";
            cout << assignment.day;
            cout << " at ";
            cout << assignment.location.name << ".\n";
        }
    }
    else
    {
        cout << "No valid schedule found.\n";
    }

    cout << "Runtime: " << runtime << " microseconds.\n";

    int backtrackingRentalDays = 0;

    for (const Schedule::Assignment& assignment : schedule1.assignments)
    {
        bool alreadyCounted = false;

        for (const Schedule::Assignment& other : schedule1.assignments)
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
            backtrackingRentalDays++;
    }

    cout << "Backtracking rental days: "
        << backtrackingRentalDays << "\n";

    SimulatedAnnealing annealing;

    auto saStart = chrono::high_resolution_clock::now();

    Schedule saResult = annealing.run(
        schedule1, scenes, locations, 4);

    auto saEnd = chrono::high_resolution_clock::now();

    auto saRuntime =
        chrono::duration_cast<chrono::microseconds>(
            saEnd - saStart).count();

    cout << "\nSimulated Annealing Result:\n";
    cout << "Rental days: "
        << annealing.getRentalDays(saResult) << "\n";

    if (foundSchedule)
    {
        cout << "Schedule valid: "
            << (saResult.isValid() ? "Yes" : "No") << "\n";

        cout << "Runtime: " << saRuntime
            << " microseconds.\n";

        cout << "Assignments: "
            << saResult.assignments.size() << "\n";

        for (const Schedule::Assignment& assignment :
            saResult.assignments)
        {
            cout << "Scene " << assignment.scene.id
                << " is scheduled on day " << assignment.day
                << " at " << assignment.location.name << ".\n";
        }
    }
    else
    {
        cout << "Skipped: backtracking did not find a starting schedule.\n";
    }

    cout << "\n--- Benchmark: 20 runs ---\n";

    long long totalBacktrackingTime = 0;
    long long totalAnnealingTime = 0;
    long long totalBacktrackingRentalDays = 0;
    long long totalAnnealingRentalDays = 0;
    int minAnnealingRentalDays = 999999;
    int maxAnnealingRentalDays = 0;
    int successfulRuns = 0;

    for (int i = 0; i < 20; i++)
    {
        Schedule testSchedule;
        auto startBT = chrono::high_resolution_clock::now();

        bool testFound = scheduler.backtrack(
            testSchedule, scenes, locations, 4, false);

        if (!testFound)
            continue;
        successfulRuns++;

        auto endBT = chrono::high_resolution_clock::now();
        totalBacktrackingTime +=
            chrono::duration_cast<chrono::microseconds>(
                endBT - startBT).count();
        int runRentalDays = 0;

        for (const Schedule::Assignment& assignment : testSchedule.assignments)
        {
            bool counted = false;

            for (const Schedule::Assignment& other : testSchedule.assignments)
            {
                if (other.location.id == assignment.location.id &&
                    other.day == assignment.day &&
                    other.scene.id < assignment.scene.id)
                {
                    counted = true;
                    break;
                }
            }

            if (!counted)
                runRentalDays++;
        }

        totalBacktrackingRentalDays += runRentalDays;

        auto startSA = chrono::high_resolution_clock::now();
        Schedule testSA = annealing.run(testSchedule, scenes, locations, 4);
        auto endSA = chrono::high_resolution_clock::now();

        int saRentalDays = annealing.getRentalDays(testSA);

        totalAnnealingRentalDays += saRentalDays;

        if (saRentalDays < minAnnealingRentalDays)
            minAnnealingRentalDays = saRentalDays;

        if (saRentalDays > maxAnnealingRentalDays)
            maxAnnealingRentalDays = saRentalDays;

        totalAnnealingTime +=
            chrono::duration_cast<chrono::microseconds>(
                endSA - startSA).count();
    }

    cout << "Successful benchmark runs: " << successfulRuns << "\n";

    if (successfulRuns > 0)
    {
        cout << "Average backtracking runtime: "
            << totalBacktrackingTime / successfulRuns
            << " microseconds\n";

        cout << "Average simulated annealing runtime: "
            << totalAnnealingTime / successfulRuns
            << " microseconds\n";

        cout << "Average backtracking rental days: "
            << totalBacktrackingRentalDays /
            static_cast<double>(successfulRuns) << "\n";

        cout << "Average simulated annealing rental days: "
            << totalAnnealingRentalDays /
            static_cast<double>(successfulRuns) << "\n";

        cout << "Minimum simulated annealing rental days: "
            << minAnnealingRentalDays << "\n";

        cout << "Maximum simulated annealing rental days: "
            << maxAnnealingRentalDays << "\n";
    }
    cout << "\n--- Cooling Rate Experiment ---\n";

    vector<double> coolingRates = { 0.99, 0.995, 0.999 };

    for (double rate : coolingRates)
    {
        long long totalRuntime = 0;
        long long totalRentalDays = 0;

        int minRentalDays = 999999;
        int maxRentalDays = 0;
        int validRuns = 0;

        for (int i = 0; i < 20; i++)
        {
            auto startSA = chrono::high_resolution_clock::now();

            Schedule result = annealing.run(
                schedule1, scenes, locations, 4, rate, 500);

            auto endSA = chrono::high_resolution_clock::now();

            long long runtime =
                chrono::duration_cast<chrono::microseconds>(
                    endSA - startSA).count();

            totalRuntime += runtime;

            if (result.isValid())
            {
                validRuns++;

                int rentalDays = annealing.getRentalDays(result);

                totalRentalDays += rentalDays;

                if (rentalDays < minRentalDays)
                    minRentalDays = rentalDays;

                if (rentalDays > maxRentalDays)
                    maxRentalDays = rentalDays;
            }
        }

        cout << "\nCooling rate: " << rate << "\n";
        cout << "Valid runs: " << validRuns << "/20\n";
        cout << "Average runtime: "
            << totalRuntime / 20 << " microseconds\n";

        if (validRuns > 0)
        {
            cout << "Average rental days: "
                << totalRentalDays / static_cast<double>(validRuns)
                << "\n";

            cout << "Minimum rental days: "
                << minRentalDays << "\n";

            cout << "Maximum rental days: "
                << maxRentalDays << "\n";
        }
    }
    cout << "\n--- Exhaustive Search Experiment ---\n";

    vector<Scene> smallScenes(
        scenes.begin(), scenes.begin() + 5);

    auto exhaustiveStart = chrono::high_resolution_clock::now();

    Schedule optimalSchedule = scheduler.exhaustiveSearch(
        smallScenes, locations, 4);

    auto exhaustiveEnd = chrono::high_resolution_clock::now();

    auto exhaustiveRuntime =
        chrono::duration_cast<chrono::microseconds>(
            exhaustiveEnd - exhaustiveStart).count();

    cout << "Number of scenes: " << smallScenes.size() << "\n";
    cout << "Valid schedules explored: "
        << scheduler.getValidScheduleCount() << "\n";

    cout << "Minimum rental days found: "
        << scheduler.getBestRentalDays() << "\n";
    cout << "\n--- Branch and Bound Experiment ---\n";

    auto branchStart = chrono::high_resolution_clock::now();

    Schedule branchSchedule = scheduler.branchAndBound(
        smallScenes, locations, 4);

    auto branchEnd = chrono::high_resolution_clock::now();

    auto branchRuntime =
        chrono::duration_cast<chrono::microseconds>(
            branchEnd - branchStart).count();

    cout << "Branch and Bound schedule valid: "
        << (branchSchedule.isValid() ? "Yes" : "No") << "\n";

    cout << "Branch and Bound rental days: "
        << annealing.getRentalDays(branchSchedule) << "\n";

    cout << "Exhaustive search minimum rental days: "
        << scheduler.getBestRentalDays() << "\n";

    cout << "Branch and Bound runtime: "
        << branchRuntime << " microseconds\n";

    cout << "Branch and Bound candidate assignments checked: "
        << scheduler.getBranchAndBoundNodes() << "\n";

    cout << "Schedule valid: "
        << (optimalSchedule.isValid() ? "Yes" : "No") << "\n";

    cout << "Runtime: " << exhaustiveRuntime
        << " microseconds\n";
    cout << "\n--- Branch and Bound: 15-Scene Experiment ---\n";

    auto largeBranchStart = chrono::high_resolution_clock::now();

    Schedule largeBranchSchedule = scheduler.branchAndBound(
        scenes, locations, 4);

    auto largeBranchEnd = chrono::high_resolution_clock::now();

    auto largeBranchRuntime =
        chrono::duration_cast<chrono::microseconds>(
            largeBranchEnd - largeBranchStart).count();

    cout << "Number of scenes: " << scenes.size() << "\n";

    cout << "Branch and Bound schedule valid: "
        << (largeBranchSchedule.isValid() ? "Yes" : "No") << "\n";

    cout << "Branch and Bound rental days: "
        << annealing.getRentalDays(largeBranchSchedule) << "\n";

    cout << "Branch and Bound runtime: "
        << largeBranchRuntime << " microseconds\n";

    cout << "Branch and Bound candidate assignments checked: "
        << scheduler.getBranchAndBoundNodes() << "\n";
    cout << "\n--- Five-Scene Algorithm Comparison ---\n";

    Schedule smallBTSchedule;

    bool smallBTFound = scheduler.backtrack(
        smallBTSchedule, smallScenes, locations, 4, false);

    cout << "Backtracking found schedule: "
        << (smallBTFound ? "Yes" : "No") << "\n";

    if (smallBTFound)
    {
        cout << "Backtracking rental days: "
            << annealing.getRentalDays(smallBTSchedule) << "\n";
    }

    Schedule smallSAResult;

    if (smallBTFound)
    {
        smallSAResult = annealing.run(
            smallBTSchedule, smallScenes, locations, 4);

        cout << "Simulated Annealing valid: "
            << (smallSAResult.isValid() ? "Yes" : "No") << "\n";

        cout << "Simulated Annealing rental days: "
            << annealing.getRentalDays(smallSAResult) << "\n";
    }

    cout << "Exhaustive search minimum rental days: "
        << scheduler.getBestRentalDays() << "\n";
    cout << "\n--- Simulated Annealing Improvement Test ---\n";

    Schedule inefficientSchedule;

    Schedule::Assignment a1;
    a1.scene = smallScenes[0];
    a1.day = 1;
    a1.location = locations[0];
    inefficientSchedule.assignments.push_back(a1);

    Schedule::Assignment a2;
    a2.scene = smallScenes[1];
    a2.day = 2;
    a2.location = locations[1];
    inefficientSchedule.assignments.push_back(a2);

    Schedule::Assignment a3;
    a3.scene = smallScenes[2];
    a3.day = 3;
    a3.location = locations[0];
    inefficientSchedule.assignments.push_back(a3);

    Schedule::Assignment a4;
    a4.scene = smallScenes[3];
    a4.day = 4;
    a4.location = locations[0];
    inefficientSchedule.assignments.push_back(a4);

    Schedule::Assignment a5;
    a5.scene = smallScenes[4];
    a5.day = 3;
    a5.location = locations[1];
    inefficientSchedule.assignments.push_back(a5);

    cout << "Starting schedule valid: "
        << (inefficientSchedule.isValid() ? "Yes" : "No") << "\n";

    cout << "Starting rental days: "
        << annealing.getRentalDays(inefficientSchedule) << "\n";

    Schedule improvedSchedule = annealing.run(
        inefficientSchedule, smallScenes, locations, 4);

    cout << "Improved schedule valid: "
        << (improvedSchedule.isValid() ? "Yes" : "No") << "\n";

    cout << "Rental days after Simulated Annealing: "
        << annealing.getRentalDays(improvedSchedule) << "\n";

    cout << "Exhaustive search minimum: "
        << scheduler.getBestRentalDays() << "\n";
    cout << "\n--- Repeated Improvement Experiment: 20 Runs ---\n";

    int validImprovementRuns = 0;
    int successfulImprovementRuns = 0;
    int optimalRuns = 0;

    long long totalImprovementRuntime = 0;
    long long totalImprovementRentalDays = 0;

    for (int i = 0; i < 20; i++)
    {
        auto start = chrono::high_resolution_clock::now();

        Schedule result = annealing.run(
            inefficientSchedule, smallScenes, locations, 4);

        auto end = chrono::high_resolution_clock::now();

        totalImprovementRuntime +=
            chrono::duration_cast<chrono::microseconds>(
                end - start).count();

        if (result.isValid())
        {
            validImprovementRuns++;

            int rentalDays = annealing.getRentalDays(result);

            totalImprovementRentalDays += rentalDays;

            if (rentalDays < 5)
                successfulImprovementRuns++;

            if (rentalDays == scheduler.getBestRentalDays())
                optimalRuns++;
        }
    }

    cout << "Valid runs: " << validImprovementRuns << "/20\n";

    cout << "Runs that improved on the starting schedule: "
        << successfulImprovementRuns << "/20\n";

    cout << "Runs that reached the optimal result: "
        << optimalRuns << "/20\n";

    if (validImprovementRuns > 0)
    {
        cout << "Average rental days: "
            << totalImprovementRentalDays /
            static_cast<double>(validImprovementRuns) << "\n";

        cout << "Average runtime: "
            << totalImprovementRuntime /
            validImprovementRuns << " microseconds\n";
    }
    cout << "\n--- Random Scenario Experiment: 50 Runs ---\n";

    int randomBTOptimalRuns = 0;
    int randomSAOptimalRuns = 0;
    int randomValidBTRuns = 0;
    int randomValidSARuns = 0;

    int randomMinSADays = 999999;
    int randomMaxSADays = 0;

    long long randomBTGap = 0;
    long long randomSAGap = 0;
    long long randomTotalSADays = 0;

    long long randomExhaustiveTime = 0;
    long long randomBTTime = 0;
    long long randomSATime = 0;

    for (int i = 0; i < 50; i++)
    {
        vector<Scene> randomScenes;
        vector<Location> randomLocations;
        int randomDays;

        generateRandomScenario(
            randomScenes, randomLocations, randomDays);

        auto exhaustiveStart = chrono::high_resolution_clock::now();

        Schedule randomOptimalSchedule = scheduler.exhaustiveSearch(
            randomScenes, randomLocations, randomDays);

        auto exhaustiveEnd = chrono::high_resolution_clock::now();

        randomExhaustiveTime +=
            chrono::duration_cast<chrono::microseconds>(
                exhaustiveEnd - exhaustiveStart).count();

        int optimalDays = scheduler.getBestRentalDays();

        Schedule randomBTSchedule;

        auto btStart = chrono::high_resolution_clock::now();

        bool btFound = scheduler.backtrack(
            randomBTSchedule, randomScenes,
            randomLocations, randomDays, false);

        auto btEnd = chrono::high_resolution_clock::now();

        randomBTTime +=
            chrono::duration_cast<chrono::microseconds>(
                btEnd - btStart).count();

        if (btFound && randomBTSchedule.isValid())
        {
            randomValidBTRuns++;

            int btDays = annealing.getRentalDays(randomBTSchedule);

            randomBTGap += btDays - optimalDays;

            if (btDays == optimalDays)
                randomBTOptimalRuns++;

            auto saStart = chrono::high_resolution_clock::now();

            Schedule randomSAResult = annealing.run(
                randomBTSchedule, randomScenes,
                randomLocations, randomDays);

            auto saEnd = chrono::high_resolution_clock::now();

            randomSATime +=
                chrono::duration_cast<chrono::microseconds>(
                    saEnd - saStart).count();

            if (randomSAResult.isValid())
            {
                randomValidSARuns++;

                int saDays = annealing.getRentalDays(randomSAResult);

                randomTotalSADays += saDays;
                randomSAGap += saDays - optimalDays;

                if (saDays < randomMinSADays)
                    randomMinSADays = saDays;

                if (saDays > randomMaxSADays)
                    randomMaxSADays = saDays;

                if (saDays == optimalDays)
                    randomSAOptimalRuns++;
            }
        }
    }

    cout << "Scenarios generated: 50\n";
    cout << "Valid Backtracking runs: "
        << randomValidBTRuns << "/50\n";
    cout << "Valid Simulated Annealing runs: "
        << randomValidSARuns << "/50\n";

    cout << "Backtracking reached optimum: "
        << randomBTOptimalRuns << "/50\n";
    cout << "Simulated Annealing reached optimum: "
        << randomSAOptimalRuns << "/50\n";

    if (randomValidBTRuns > 0)
    {
        cout << "Average Backtracking gap: "
            << randomBTGap /
            static_cast<double>(randomValidBTRuns) << "\n";
    }

    if (randomValidSARuns > 0)
    {
        cout << "Average Simulated Annealing gap: "
            << randomSAGap /
            static_cast<double>(randomValidSARuns) << "\n";

        cout << "Average Simulated Annealing rental days: "
            << randomTotalSADays /
            static_cast<double>(randomValidSARuns) << "\n";

        cout << "Minimum Simulated Annealing rental days: "
            << randomMinSADays << "\n";

        cout << "Maximum Simulated Annealing rental days: "
            << randomMaxSADays << "\n";
    }

    cout << "Average exhaustive search runtime: "
        << randomExhaustiveTime / 50 << " microseconds\n";

    cout << "Average Backtracking runtime: "
        << randomBTTime / 50 << " microseconds\n";

    if (randomValidSARuns > 0)
    {
        cout << "Average Simulated Annealing runtime: "
            << randomSATime /
            randomValidSARuns << " microseconds\n";
    }

    cout << "\n--- Schedule Repair Comparison: 20 Runs ---\n";

    Schedule repairStartingSchedule;

    bool repairScheduleFound = scheduler.backtrack(
        repairStartingSchedule, smallScenes, locations, 4, false);

    if (repairScheduleFound)
    {
        int unavailableActorId =
            repairStartingSchedule.assignments[0].scene.actors[0].id;

        int unavailableDay =
            repairStartingSchedule.assignments[0].day;

        vector<Scene> disruptedScenes = smallScenes;

        for (Scene& scene : disruptedScenes)
        {
            for (Actor& actor : scene.actors)
            {
                if (actor.id == unavailableActorId)
                {
                    actor.availableDays.erase(
                        remove(
                            actor.availableDays.begin(),
                            actor.availableDays.end(),
                            unavailableDay),
                        actor.availableDays.end());
                }
            }
        }

        for (Schedule::Assignment& assignment :
            repairStartingSchedule.assignments)
        {
            for (Actor& actor : assignment.scene.actors)
            {
                if (actor.id == unavailableActorId)
                {
                    actor.availableDays.erase(
                        remove(
                            actor.availableDays.begin(),
                            actor.availableDays.end(),
                            unavailableDay),
                        actor.availableDays.end());
                }
            }
        }

        cout << "Original schedule valid: "
            << "Yes\n";

        cout << "Schedule after disruption valid: "
            << (repairStartingSchedule.isValid() ? "Yes" : "No") << "\n";

        int validRepairRuns = 0;
        int validBTRebuildRuns = 0;

        long long totalRepairRuntime = 0;
        long long totalBTRebuildRuntime = 0;

        long long totalRepairDays = 0;
        long long totalBTRebuildDays = 0;

        for (int i = 0; i < 20; i++)
        {
            auto repairStart = chrono::high_resolution_clock::now();

            Schedule repairedSchedule = annealing.run(
                repairStartingSchedule, disruptedScenes,
                locations, 4);

            auto repairEnd = chrono::high_resolution_clock::now();

            totalRepairRuntime +=
                chrono::duration_cast<chrono::microseconds>(
                    repairEnd - repairStart).count();

            if (repairedSchedule.isValid())
            {
                validRepairRuns++;

                totalRepairDays +=
                    annealing.getRentalDays(repairedSchedule);
            }

            Schedule rebuiltSchedule;

            auto btRepairStart = chrono::high_resolution_clock::now();

            bool rebuilt = scheduler.backtrack(
                rebuiltSchedule, disruptedScenes,
                locations, 4, false);

            auto btRepairEnd = chrono::high_resolution_clock::now();

            totalBTRebuildRuntime +=
                chrono::duration_cast<chrono::microseconds>(
                    btRepairEnd - btRepairStart).count();

            if (rebuilt && rebuiltSchedule.isValid())
            {
                validBTRebuildRuns++;

                totalBTRebuildDays +=
                    annealing.getRentalDays(rebuiltSchedule);
            }
        }

        cout << "\nSimulated Annealing Repair:\n";
        cout << "Valid repaired schedules: "
            << validRepairRuns << "/20\n";

        if (validRepairRuns > 0)
        {
            cout << "Average rental days: "
                << totalRepairDays /
                static_cast<double>(validRepairRuns) << "\n";

            cout << "Average runtime: "
                << totalRepairRuntime / 20
                << " microseconds\n";
        }

        cout << "\nBacktracking Rebuild:\n";
        cout << "Valid rebuilt schedules: "
            << validBTRebuildRuns << "/20\n";

        if (validBTRebuildRuns > 0)
        {
            cout << "Average rental days: "
                << totalBTRebuildDays /
                static_cast<double>(validBTRebuildRuns) << "\n";

            cout << "Average runtime: "
                << totalBTRebuildRuntime / 20
                << " microseconds\n";
        }
    }
    cout << "\n--- Algorithm Runtime Comparison: 4 to 7 Scenes ---\n";

    for (int sceneCount = 4; sceneCount <= 7; sceneCount++)
    {
        long long totalExhaustiveRuntime = 0;
        long long totalBranchRuntime = 0;
        long long totalBacktrackingRuntime = 0;

        int branchOptimalRuns = 0;
        int backtrackingOptimalRuns = 0;

        int successfulRuns = 0;

        for (int run = 0; run < 20; run++)
        {
            vector<Scene> testScenes;
            vector<Location> testLocations;
            int testDays;

            generateRandomScenario(
                testScenes, testLocations, testDays);

            while (static_cast<int>(testScenes.size()) != sceneCount)
            {
                generateRandomScenario(
                    testScenes, testLocations, testDays);
            }

            auto exhaustiveStart = chrono::high_resolution_clock::now();

            Schedule exhaustiveResult = scheduler.exhaustiveSearch(
                testScenes, testLocations, testDays);

            auto exhaustiveEnd = chrono::high_resolution_clock::now();

            totalExhaustiveRuntime +=
                chrono::duration_cast<chrono::microseconds>(
                    exhaustiveEnd - exhaustiveStart).count();

            int optimalDays = scheduler.getBestRentalDays();

            auto branchStart = chrono::high_resolution_clock::now();

            Schedule branchResult = scheduler.branchAndBound(
                testScenes, testLocations, testDays);

            auto branchEnd = chrono::high_resolution_clock::now();

            totalBranchRuntime +=
                chrono::duration_cast<chrono::microseconds>(
                    branchEnd - branchStart).count();

            auto btStart = chrono::high_resolution_clock::now();

            Schedule btResult;

            bool btFound = scheduler.backtrack(
                btResult, testScenes, testLocations, testDays, false);

            auto btEnd = chrono::high_resolution_clock::now();

            totalBacktrackingRuntime +=
                chrono::duration_cast<chrono::microseconds>(
                    btEnd - btStart).count();

            if (exhaustiveResult.isValid() && branchResult.isValid())
            {
                successfulRuns++;

                if (annealing.getRentalDays(branchResult) == optimalDays)
                    branchOptimalRuns++;

                if (btFound && btResult.isValid() &&
                    annealing.getRentalDays(btResult) == optimalDays)
                {
                    backtrackingOptimalRuns++;
                }
            }
        }

        cout << "\nNumber of scenes: " << sceneCount << "\n";

        cout << "Successful exhaustive and Branch and Bound runs: "
            << successfulRuns << "/20\n";

        cout << "Branch and Bound reached optimum: "
            << branchOptimalRuns << "/" << successfulRuns << "\n";

        cout << "Backtracking reached optimum: "
            << backtrackingOptimalRuns << "/" << successfulRuns << "\n";

        cout << "Average Exhaustive Search runtime: "
            << totalExhaustiveRuntime / 20 << " microseconds\n";

        cout << "Average Branch and Bound runtime: "
            << totalBranchRuntime / 20 << " microseconds\n";

        cout << "Average Backtracking runtime: "
            << totalBacktrackingRuntime / 20 << " microseconds\n";
    }
    return 0;
}