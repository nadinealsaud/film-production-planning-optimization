#pragma once
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include "Schedule.h"

using namespace std;

// ConsoleUI: all reading from and printing to the console for the demo menu.
// It does not schedule anything itself; it only shows data and results.
class ConsoleUI
{
public:
    // Reads one whole number between minValue and maxValue.
    // Wrong input (letters, empty line, out of range) is rejected and asked again.
    static int readInt(const string& prompt, int minValue, int maxValue)
    {
        while (true)
        {
            cout << prompt;

            string line;
            if (!getline(cin, line))
                exit(0);

            stringstream input(line);
            int value;
            string extra;

            if (input >> value && !(input >> extra) &&
                value >= minValue && value <= maxValue)
            {
                return value;
            }

            cout << "  Invalid input. Please enter a whole number from "
                << minValue << " to " << maxValue << ".\n";
        }
    }

    // Reads a non-empty name.
    static string readName(const string& prompt)
    {
        while (true)
        {
            cout << prompt;

            string line;
            if (!getline(cin, line))
                exit(0);

            if (!line.empty())
                return line;

            cout << "  Invalid input. The name cannot be empty.\n";
        }
    }

    // Reads a list of different numbers on one line, for example: 1 2 4
    static vector<int> readNumberList(
        const string& prompt, int minValue, int maxValue)
    {
        while (true)
        {
            cout << prompt;

            string line;
            if (!getline(cin, line))
                exit(0);

            stringstream input(line);
            vector<int> numbers;
            string word;
            bool ok = true;

            while (input >> word)
            {
                stringstream wordInput(word);
                int value;
                string extra;

                if (!(wordInput >> value) || (wordInput >> extra) ||
                    value < minValue || value > maxValue)
                {
                    ok = false;
                    break;
                }

                for (int existing : numbers)
                {
                    if (existing == value)
                        ok = false;
                }

                numbers.push_back(value);
            }

            if (ok && !numbers.empty())
                return numbers;

            cout << "  Invalid input. Enter different numbers from "
                << minValue << " to " << maxValue
                << ", separated by spaces (for example: 1 2).\n";
        }
    }

    // Lets the user type in a small film.
    static void readFilmFromUser(
        vector<Scene>& scenes,
        vector<Location>& locations,
        int& numberOfDays)
    {
        scenes.clear();
        locations.clear();

        cout << "\n--- Enter your own film ---\n";

        numberOfDays = readInt("Number of shooting days (1-5): ", 1, 5);

        int locationCount = readInt("Number of locations (1-3): ", 1, 3);

        for (int i = 0; i < locationCount; i++)
        {
            Location location;
            location.id = i + 1;
            location.name = readName(
                "Name of location " + to_string(i + 1) + ": ");
            location.availableDays = readNumberList(
                "  Days " + location.name + " is available (e.g. 1 3): ",
                1, numberOfDays);
            locations.push_back(location);
        }

        int actorCount = readInt("Number of actors (1-5): ", 1, 5);
        vector<Actor> actors;

        for (int i = 0; i < actorCount; i++)
        {
            Actor actor;
            actor.id = i + 1;
            actor.name = readName(
                "Name of actor " + to_string(i + 1) + ": ");
            actor.availableDays = readNumberList(
                "  Days " + actor.name + " is available (e.g. 1 2): ",
                1, numberOfDays);
            actors.push_back(actor);
        }

        int sceneCount = readInt("Number of scenes (1-6): ", 1, 6);

        cout << "Actor numbers: ";
        for (const Actor& actor : actors)
            cout << actor.id << "=" << actor.name << "  ";
        cout << "\n";

        for (int i = 0; i < sceneCount; i++)
        {
            Scene scene;
            scene.id = i + 1;
            scene.duration = readInt(
                "Scene " + to_string(i + 1) + " length in hours (1-8): ",
                1, 8);

            vector<int> actorNumbers = readNumberList(
                "  Actor numbers in scene " + to_string(i + 1) + ": ",
                1, actorCount);

            for (int number : actorNumbers)
                scene.actors.push_back(actors[number - 1]);

            scenes.push_back(scene);
        }

        cout << "Film saved.\n";
    }

    // Prints the scenes, actors and locations of the current film.
    static void printFilm(
        const vector<Scene>& scenes,
        const vector<Location>& locations,
        int numberOfDays)
    {
        cout << "\nShooting days: " << numberOfDays
            << " (maximum 8 filming hours per day)\n";

        cout << "\nLocations:\n";
        for (const Location& location : locations)
            cout << "  " << location.name << " - available on days "
            << daysToText(location.availableDays) << "\n";

        cout << "\nActors:\n";
        vector<int> shownIds;
        for (const Scene& scene : scenes)
        {
            for (const Actor& actor : scene.actors)
            {
                bool shown = false;
                for (int id : shownIds)
                {
                    if (id == actor.id)
                        shown = true;
                }

                if (!shown)
                {
                    shownIds.push_back(actor.id);
                    cout << "  " << actor.name << " - available on days "
                        << daysToText(actor.availableDays) << "\n";
                }
            }
        }

        cout << "\nScenes:\n";
        int totalHours = 0;
        for (const Scene& scene : scenes)
        {
            totalHours += scene.duration;
            cout << "  Scene " << scene.id << ": " << scene.duration
                << " h, actors: ";
            for (size_t i = 0; i < scene.actors.size(); i++)
                cout << (i > 0 ? ", " : "") << scene.actors[i].name;
            cout << "\n";
        }

        cout << "\nTotal filming time: " << totalHours << " hours\n";
    }

    // Prints a schedule as a table: one line per location used on each day.
    static void printSchedule(
        const Schedule& schedule,
        const vector<Location>& locations,
        int numberOfDays)
    {
        cout << "\n  Day | Location        | Scenes              | Hours\n";
        cout << "  ----+-----------------+---------------------+------\n";

        for (int day = 1; day <= numberOfDays; day++)
        {
            bool anyScene = false;

            for (const Location& location : locations)
            {
                string sceneText;
                int hours = 0;

                for (const Schedule::Assignment& assignment :
                    schedule.assignments)
                {
                    if (assignment.day == day &&
                        assignment.location.id == location.id)
                    {
                        if (!sceneText.empty())
                            sceneText += ", ";
                        sceneText += to_string(assignment.scene.id);
                        hours += assignment.scene.duration;
                    }
                }

                if (!sceneText.empty())
                {
                    anyScene = true;
                    cout << "  " << pad(to_string(day), 3) << " | "
                        << pad(location.name, 15) << " | "
                        << pad(sceneText, 19) << " | " << hours << "\n";
                }
            }

            if (!anyScene)
                cout << "  " << pad(to_string(day), 3)
                << " | (no filming)\n";
        }
    }

private:
    static string daysToText(const vector<int>& days)
    {
        string text;
        for (size_t i = 0; i < days.size(); i++)
            text += (i > 0 ? ", " : "") + to_string(days[i]);
        return text;
    }

    static string pad(const string& text, size_t width)
    {
        if (text.size() >= width)
            return text;
        return text + string(width - text.size(), ' ');
    }
};
