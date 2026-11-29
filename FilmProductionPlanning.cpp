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
#include <iomanip>
#include "ConsoleUI.h"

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

// ---------- Unit tests for Schedule::isValid() ----------
void printTestResult(const string& testName, bool expected, bool actual)
{
    cout << (expected == actual ? "PASS  " : "FAIL  ") << testName
        << " (expected " << (expected ? "valid" : "invalid")
        << ", got " << (actual ? "valid" : "invalid") << ")\n";
}

void runValidityTests()
{
    cout << "--- Unit Tests: isValid() ---\n";

    Actor actor;
    actor.id = 1;
    actor.name = "Test Actor";
    actor.availableDays = { 1, 2 };

    Location location;
    location.id = 1;
    location.name = "Test Location";
    location.availableDays = { 1, 3 };

    Schedule::Assignment a;
    a.scene = createScene(1, 3, { actor });
    a.day = 1;
    a.location = location;

    Schedule t1;
    printTestResult("T1 Empty schedule", true, t1.isValid());

    Schedule t2;
    t2.assignments.push_back(a);
    printTestResult("T2 Actor and location available", true, t2.isValid());

    Schedule t3;
    a.day = 3;
    t3.assignments.push_back(a);
    printTestResult("T3 Actor unavailable on day 3", false, t3.isValid());

    Schedule t4;
    a.day = 2;
    t4.assignments.push_back(a);
    printTestResult("T4 Location unavailable on day 2", false, t4.isValid());

    Schedule t5;
    a.day = 1;
    a.scene = createScene(1, 4, { actor });
    t5.assignments.push_back(a);
    a.scene = createScene(2, 4, { actor });
    t5.assignments.push_back(a);
    printTestResult("T5 Exactly 8 hours on one day", true, t5.isValid());

    Schedule t6 = t5;
    a.scene = createScene(3, 1, { actor });
    t6.assignments.push_back(a);
    printTestResult("T6 9 hours on one day", false, t6.isValid());

    cout << "\n";
}

int runAllExperiments()
{
    const unsigned int RANDOM_SEED = 12345;
    srand(RANDOM_SEED);
    cout << "Random seed: " << RANDOM_SEED << "\n\n";

    runValidityTests();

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

    cout << "\n--- Heuristic Comparison: 15 Scenes, 20 Runs ---\n";

    for (int useHeuristic = 0; useHeuristic <= 1; useHeuristic++)
    {
        long long totalHeuristicTime = 0;
        int heuristicRentalDays = -1;
        bool heuristicFound = false;

        for (int i = 0; i < 20; i++)
        {
            Schedule heuristicSchedule;

            auto hStart = chrono::high_resolution_clock::now();

            heuristicFound = scheduler.backtrack(
                heuristicSchedule, scenes, locations, 4,
                useHeuristic == 1);

            auto hEnd = chrono::high_resolution_clock::now();

            totalHeuristicTime +=
                chrono::duration_cast<chrono::microseconds>(
                    hEnd - hStart).count();

            if (heuristicFound)
                heuristicRentalDays =
                annealing.getRentalDays(heuristicSchedule);
        }

        cout << (useHeuristic == 1 ? "With" : "Without")
            << " most-constrained-scene-first heuristic: "
            << "found=" << (heuristicFound ? "Yes" : "No")
            << ", rental days=" << heuristicRentalDays
            << ", average runtime=" << totalHeuristicTime / 20
            << " microseconds\n";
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

    int fiveSceneOptimum = scheduler.getBestRentalDays();
    long long fiveSceneExhaustiveNodes = scheduler.getExhaustiveNodes();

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
        << fiveSceneOptimum << "\n";

    cout << "Branch and Bound runtime: "
        << branchRuntime << " microseconds\n";

    cout << "Branch and Bound candidate assignments checked: "
        << scheduler.getBranchAndBoundNodes() << "\n";

    cout << "Exhaustive Search candidate assignments checked: "
        << fiveSceneExhaustiveNodes << "\n";

    cout << "Exhaustive Search schedule valid: "
        << (optimalSchedule.isValid() ? "Yes" : "No") << "\n";

    cout << "Exhaustive Search runtime: " << exhaustiveRuntime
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
        << fiveSceneOptimum << "\n";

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
        << fiveSceneOptimum << "\n";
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

            if (rentalDays == fiveSceneOptimum)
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

    cout << "\n--- Random Scenario Experiment: 5 Batches x 50 Scenarios ---\n";
    cout << "Each scenario: 4-7 scenes, 3 actors, 2 locations, 3 days.\n";
    cout << "All four algorithms use the same scenarios.\n";

    vector<unsigned int> batchSeeds = { 1, 2, 3, 4, 5 };

    for (unsigned int batchSeed : batchSeeds)
    {
        srand(batchSeed);

        int btOptimal = 0;
        int saOptimal = 0;
        int bbOptimal = 0;
        int saValid = 0;
        long long btGap = 0;
        long long saGap = 0;
        int saMinDays = 999999;
        int saMaxDays = 0;
        long long saTotalDays = 0;
        long long exhaustiveNodeTotal = 0;
        long long bbNodeTotal = 0;

        for (int i = 0; i < 50; i++)
        {
            vector<Scene> randomScenes;
            vector<Location> randomLocations;
            int randomDays;

            generateRandomScenario(
                randomScenes, randomLocations, randomDays);

            scheduler.exhaustiveSearch(
                randomScenes, randomLocations, randomDays);

            int optimalDays = scheduler.getBestRentalDays();
            exhaustiveNodeTotal += scheduler.getExhaustiveNodes();

            Schedule bbResult = scheduler.branchAndBound(
                randomScenes, randomLocations, randomDays);

            bbNodeTotal += scheduler.getBranchAndBoundNodes();

            if (bbResult.isValid() &&
                annealing.getRentalDays(bbResult) == optimalDays)
                bbOptimal++;

            Schedule btResult;

            bool btFound = scheduler.backtrack(
                btResult, randomScenes,
                randomLocations, randomDays, false);

            if (!btFound)
                continue;

            int btDays = annealing.getRentalDays(btResult);
            btGap += btDays - optimalDays;

            if (btDays == optimalDays)
                btOptimal++;

            Schedule saResult = annealing.run(
                btResult, randomScenes,
                randomLocations, randomDays);

            if (saResult.isValid())
            {
                saValid++;

                int saDays = annealing.getRentalDays(saResult);

                saTotalDays += saDays;
                saGap += saDays - optimalDays;

                if (saDays < saMinDays)
                    saMinDays = saDays;

                if (saDays > saMaxDays)
                    saMaxDays = saDays;

                if (saDays == optimalDays)
                    saOptimal++;
            }
        }

        cout << "\nSeed " << batchSeed << ":\n";
        cout << "Backtracking reached optimum: " << btOptimal
            << "/50, average gap: " << btGap / 50.0 << "\n";
        cout << "Simulated Annealing reached optimum: " << saOptimal
            << "/50, valid: " << saValid << "/50";

        if (saValid > 0)
        {
            cout << ", average gap: " << saGap / static_cast<double>(saValid)
                << ", rental days min/avg/max: " << saMinDays << "/"
                << saTotalDays / static_cast<double>(saValid) << "/"
                << saMaxDays;
        }

        cout << "\n";
        cout << "Branch and Bound reached optimum: " << bbOptimal << "/50\n";
        cout << "Candidate assignments checked - Exhaustive: "
            << exhaustiveNodeTotal << ", Branch and Bound: " << bbNodeTotal
            << " (" << 100.0 * (1.0 - static_cast<double>(bbNodeTotal) /
                exhaustiveNodeTotal) << "% removed by the lower bound)\n";
    }

    srand(RANDOM_SEED);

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
        long long totalExhaustiveNodes = 0;
        long long totalBranchNodes = 0;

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
            totalExhaustiveNodes += scheduler.getExhaustiveNodes();

            auto branchStart = chrono::high_resolution_clock::now();

            Schedule branchResult = scheduler.branchAndBound(
                testScenes, testLocations, testDays);

            totalBranchNodes += scheduler.getBranchAndBoundNodes();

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


        cout << "Candidate assignments checked - Exhaustive Search: "
            << totalExhaustiveNodes << ", Branch and Bound: "
            << totalBranchNodes << " ("
            << 100.0 * (1.0 - static_cast<double>(totalBranchNodes) /
                totalExhaustiveNodes)
            << "% removed by the lower bound)\n";
    }
    return 0;
}
// =====================================================================
// Interactive demo menu
// =====================================================================

// The 15-scene example film used throughout the thesis.
void createExampleFilm(
    vector<Scene>& scenes, vector<Location>& locations, int& numberOfDays)
{
    Actor anna;
    anna.id = 1;
    anna.name = "Anna";
    anna.availableDays = { 1, 2, 4 };

    Actor mark;
    mark.id = 2;
    mark.name = "Mark";
    mark.availableDays = { 1, 2, 3, 4 };

    Actor sara;
    sara.id = 3;
    sara.name = "Sara";
    sara.availableDays = { 2, 3, 4 };

    scenes.clear();
    scenes.push_back(createScene(1, 2, { anna }));
    scenes.push_back(createScene(2, 3, { anna, mark }));
    scenes.push_back(createScene(3, 1, { mark }));
    scenes.push_back(createScene(4, 4, { anna, sara }));
    scenes.push_back(createScene(5, 2, { sara }));
    scenes.push_back(createScene(6, 3, { anna, mark }));
    scenes.push_back(createScene(7, 2, { mark, sara }));
    scenes.push_back(createScene(8, 1, { anna, sara }));
    scenes.push_back(createScene(9, 2, { anna, mark }));
    scenes.push_back(createScene(10, 1, { mark, sara }));
    scenes.push_back(createScene(11, 2, { anna }));
    scenes.push_back(createScene(12, 1, { mark, sara }));
    scenes.push_back(createScene(13, 3, { anna, mark }));
    scenes.push_back(createScene(14, 2, { sara }));
    scenes.push_back(createScene(15, 1, { anna, sara }));

    Location palace;
    palace.id = 1;
    palace.name = "Palace";
    palace.availableDays = { 1, 3, 4 };

    Location studio;
    studio.id = 2;
    studio.name = "Studio";
    studio.availableDays = { 2, 3 };

    locations.clear();
    locations.push_back(palace);
    locations.push_back(studio);

    numberOfDays = 4;
}

// Lower bound on rental days: total hours / 8, rounded up.
int rentalDayLowerBound(const vector<Scene>& scenes)
{
    int totalHours = 0;

    for (const Scene& scene : scenes)
        totalHours += scene.duration;

    return (totalHours + 7) / 8;
}

// Builds a deliberately poor (but valid) schedule: every scene tries to use
// a location-day that no other scene uses yet. Used as a starting point to
// show how Simulated Annealing improves a schedule.
bool createPoorSchedule(
    Schedule& schedule, const vector<Scene>& scenes,
    const vector<Location>& locations, int numberOfDays)
{
    schedule.assignments.clear();

    for (const Scene& scene : scenes)
    {
        bool placed = false;

        for (int pass = 0; pass < 2 && !placed; pass++)
        {
            for (int day = 1; day <= numberOfDays && !placed; day++)
            {
                for (const Location& location : locations)
                {
                    bool alreadyUsed = false;

                    for (const Schedule::Assignment& existing :
                        schedule.assignments)
                    {
                        if (existing.day == day &&
                            existing.location.id == location.id)
                            alreadyUsed = true;
                    }

                    if (pass == 0 && alreadyUsed)
                        continue;

                    Schedule::Assignment assignment;
                    assignment.scene = scene;
                    assignment.day = day;
                    assignment.location = location;
                    schedule.assignments.push_back(assignment);

                    if (schedule.isValid())
                    {
                        placed = true;
                        break;
                    }

                    schedule.assignments.pop_back();
                }
            }
        }

        if (!placed)
            return false;
    }

    return true;
}

long long microsecondsSince(
    chrono::high_resolution_clock::time_point start)
{
    return chrono::duration_cast<chrono::microseconds>(
        chrono::high_resolution_clock::now() - start).count();
}

void printTableRow(
    const string& name, const string& days,
    const string& time, const string& work)
{
    cout << "  " << left << setw(21) << name << "| " << setw(12) << days
        << "| " << setw(13) << time << "| " << work << right << "\n";
}

void printResultLine(const string& text, long long value)
{
    cout << "  " << text << value << "\n";
}

void demoBacktracking(
    const vector<Scene>& scenes, const vector<Location>& locations,
    int numberOfDays)
{
    Scheduler scheduler;
    SimulatedAnnealing annealing;
    Schedule schedule;

    cout << "\n=== Backtracking ===\n";
    cout << "Places scenes one by one and goes back when a scene does not fit.\n";
    cout << "Stops at the FIRST valid schedule it finds.\n";

    auto start = chrono::high_resolution_clock::now();
    bool found = scheduler.backtrack(
        schedule, scenes, locations, numberOfDays, false);
    long long runtime = microsecondsSince(start);

    if (!found)
    {
        cout << "\nNo valid schedule exists for this film.\n";
        return;
    }

    ConsoleUI::printSchedule(schedule, locations, numberOfDays);
    printResultLine("Rental days: ", annealing.getRentalDays(schedule));
    printResultLine("Runtime (microseconds): ", runtime);
}

void demoBranchAndBound(
    const vector<Scene>& scenes, const vector<Location>& locations,
    int numberOfDays)
{
    Scheduler scheduler;
    SimulatedAnnealing annealing;

    cout << "\n=== Branch and Bound ===\n";
    cout << "Searches for the schedule with the FEWEST rental days and skips\n";
    cout << "every branch that cannot beat the best schedule found so far.\n";

    auto start = chrono::high_resolution_clock::now();
    Schedule schedule = scheduler.branchAndBound(
        scenes, locations, numberOfDays);
    long long runtime = microsecondsSince(start);

    if (!schedule.isValid() || schedule.assignments.size() != scenes.size())
    {
        cout << "\nNo valid schedule exists for this film.\n";
        return;
    }

    int rentalDays = annealing.getRentalDays(schedule);

    ConsoleUI::printSchedule(schedule, locations, numberOfDays);
    printResultLine("Rental days (proven minimum): ", rentalDays);
    printResultLine("Lower bound (total hours / 8, rounded up): ",
        rentalDayLowerBound(scenes));
    printResultLine("Candidate assignments checked: ",
        scheduler.getBranchAndBoundNodes());
    printResultLine("Runtime (microseconds): ", runtime);

    if (rentalDays == rentalDayLowerBound(scenes))
        cout << "  The result equals the lower bound, so no schedule can do better.\n";
}

void demoSimulatedAnnealing(
    const vector<Scene>& scenes, const vector<Location>& locations,
    int numberOfDays)
{
    SimulatedAnnealing annealing;
    Schedule poorSchedule;

    cout << "\n=== Simulated Annealing ===\n";
    cout << "Starts from a poor schedule and makes random small changes\n";
    cout << "(one scene gets a new day and location), keeping the best result.\n";

    if (!createPoorSchedule(poorSchedule, scenes, locations, numberOfDays))
    {
        Scheduler scheduler;
        poorSchedule.assignments.clear();
        cout << "(No spread-out schedule possible, starting from Backtracking.)\n";

        if (!scheduler.backtrack(
            poorSchedule, scenes, locations, numberOfDays, false))
        {
            cout << "\nNo valid schedule exists for this film.\n";
            return;
        }
    }

    cout << "\nStarting schedule:";
    ConsoleUI::printSchedule(poorSchedule, locations, numberOfDays);
    printResultLine("Starting rental days: ",
        annealing.getRentalDays(poorSchedule));

    auto start = chrono::high_resolution_clock::now();
    Schedule improved = annealing.run(
        poorSchedule, scenes, locations, numberOfDays);
    long long runtime = microsecondsSince(start);

    cout << "\nSchedule after Simulated Annealing:";
    ConsoleUI::printSchedule(improved, locations, numberOfDays);
    printResultLine("Rental days: ", annealing.getRentalDays(improved));
    cout << "  Valid: " << (improved.isValid() ? "Yes" : "No") << "\n";
    printResultLine("Runtime (microseconds): ", runtime);
}

void demoCompareAll(
    const vector<Scene>& scenes, const vector<Location>& locations,
    int numberOfDays)
{
    Scheduler scheduler;
    SimulatedAnnealing annealing;

    cout << "\n=== Comparison of all four algorithms ===\n";
    printTableRow("Algorithm", "Rental days", "Runtime (us)",
        "Candidates checked");
    cout << "  ---------------------+-------------+--------------+-------------------\n";

    Schedule btSchedule;
    auto start = chrono::high_resolution_clock::now();
    bool found = scheduler.backtrack(
        btSchedule, scenes, locations, numberOfDays, false);
    long long btTime = microsecondsSince(start);

    if (!found)
    {
        cout << "\nNo valid schedule exists for this film.\n";
        return;
    }

    printTableRow("Backtracking",
        to_string(annealing.getRentalDays(btSchedule)),
        to_string(btTime), "-");

    start = chrono::high_resolution_clock::now();
    Schedule bbSchedule = scheduler.branchAndBound(
        scenes, locations, numberOfDays);
    long long bbTime = microsecondsSince(start);

    printTableRow("Branch and Bound",
        to_string(annealing.getRentalDays(bbSchedule)),
        to_string(bbTime), to_string(scheduler.getBranchAndBoundNodes()));

    double searchSize = 1.0;
    for (size_t i = 0; i < scenes.size(); i++)
        searchSize *= numberOfDays * static_cast<double>(locations.size());

    if (searchSize <= 3000000.0)
    {
        start = chrono::high_resolution_clock::now();
        Schedule exSchedule = scheduler.exhaustiveSearch(
            scenes, locations, numberOfDays);
        long long exTime = microsecondsSince(start);

        printTableRow("Exhaustive Search",
            to_string(annealing.getRentalDays(exSchedule)),
            to_string(exTime), to_string(scheduler.getExhaustiveNodes()));
    }
    else
    {
        printTableRow("Exhaustive Search", "skipped", "-",
            "too slow: up to " +
            to_string(numberOfDays * locations.size()) + "^" +
            to_string(scenes.size()) + " combinations");
    }

    int best = 999999;
    int worst = 0;
    long long saTime = 0;

    for (int run = 0; run < 10; run++)
    {
        start = chrono::high_resolution_clock::now();
        Schedule saSchedule = annealing.run(
            btSchedule, scenes, locations, numberOfDays);
        saTime += microsecondsSince(start);

        int days = annealing.getRentalDays(saSchedule);
        if (days < best) best = days;
        if (days > worst) worst = days;
    }

    printTableRow("Simulated Annealing",
        best == worst ? to_string(best)
        : to_string(best) + " to " + to_string(worst),
        to_string(saTime / 10), "- (10 runs, average time)");

    cout << "\n  Lower bound (total hours / 8, rounded up): "
        << rentalDayLowerBound(scenes) << "\n";
    cout << "  Branch and Bound result is the proven minimum.\n";
}

void chooseFilm(
    vector<Scene>& scenes, vector<Location>& locations,
    int& numberOfDays, string& filmName)
{
    cout << "\n1. Example film (15 scenes)\n";
    cout << "2. Small example film (first 5 scenes)\n";
    cout << "3. New random film (4-7 scenes)\n";
    cout << "4. Enter your own film\n";

    int choice = ConsoleUI::readInt("Choose a film: ", 1, 4);

    if (choice == 1)
    {
        createExampleFilm(scenes, locations, numberOfDays);
        filmName = "Example film";
    }
    else if (choice == 2)
    {
        createExampleFilm(scenes, locations, numberOfDays);
        scenes.resize(5);
        filmName = "Small example film";
    }
    else if (choice == 3)
    {
        generateRandomScenario(scenes, locations, numberOfDays);
        filmName = "Random film";
    }
    else
    {
        ConsoleUI::readFilmFromUser(scenes, locations, numberOfDays);
        filmName = "Your film";
    }
}

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    vector<Scene> scenes;
    vector<Location> locations;
    int numberOfDays = 0;
    string filmName = "Example film";

    createExampleFilm(scenes, locations, numberOfDays);

    while (true)
    {
        cout << "\n==============================================\n";
        cout << "   FILM PRODUCTION SCHEDULER\n";
        cout << "   Current film: " << filmName << " ("
            << scenes.size() << " scenes, " << locations.size()
            << " locations, " << numberOfDays << " days)\n";
        cout << "==============================================\n";
        cout << "1. Show the current film\n";
        cout << "2. Run Backtracking\n";
        cout << "3. Run Branch and Bound\n";
        cout << "4. Run Simulated Annealing\n";
        cout << "5. Compare all four algorithms\n";
        cout << "6. Choose a different film\n";
        cout << "7. Run unit tests\n";
        cout << "8. Run all thesis experiments\n";
        cout << "0. Exit\n";

        int choice = ConsoleUI::readInt("Your choice: ", 0, 8);

        if (choice == 0)
            break;
        else if (choice == 1)
            ConsoleUI::printFilm(scenes, locations, numberOfDays);
        else if (choice == 2)
            demoBacktracking(scenes, locations, numberOfDays);
        else if (choice == 3)
            demoBranchAndBound(scenes, locations, numberOfDays);
        else if (choice == 4)
            demoSimulatedAnnealing(scenes, locations, numberOfDays);
        else if (choice == 5)
            demoCompareAll(scenes, locations, numberOfDays);
        else if (choice == 6)
            chooseFilm(scenes, locations, numberOfDays, filmName);
        else if (choice == 7)
            runValidityTests();
        else
            runAllExperiments();

        cout << "\nPress Enter to return to the menu...";
        string pause;
        if (!getline(cin, pause))
            break;
    }

    return 0;
}

