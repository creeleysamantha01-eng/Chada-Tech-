/*
 * ChadaTechClocks.cpp
 *
 * Author: Sam Creeley
 * Date: November 15, 2026
 *
 * Description:
 * This program displays a 12-hour and 24-hour clock
 * simultaneously. Users can add hours, minutes, and
 * seconds through an interactive menu.
 */

#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

// Stores the current time for both clocks.
struct ClockTime
{
    int hour;
    int minute;
    int second;
};

// Function declarations
ClockTime GetInitialTime();
void DisplayClocks(ClockTime time);
void DisplayMenu();
void AddOneHour(ClockTime &time);
void AddOneMinute(ClockTime &time);
void AddOneSecond(ClockTime &time);

// Gets the initial time from the user.
ClockTime GetInitialTime()
{
    ClockTime time;

    while (true)
    {
        cout << "Enter the initial time (HH MM SS): ";
        cin >> time.hour >> time.minute >> time.second;

        // Checks whether the user entered valid numbers.
        if (cin.fail())
        {
            cout << "Invalid input. Please enter numbers only.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // Clears any remaining input on the line.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Makes sure the entered time is within valid ranges.
        if (time.hour >= 0 && time.hour <= 23 &&
            time.minute >= 0 && time.minute <= 59 &&
            time.second >= 0 && time.second <= 59)
        {
            return time;
        }

        cout << "Invalid time. Please try again.\n";
    }
}

// Displays both the 12-hour and 24-hour clocks.
void DisplayClocks(ClockTime time)
{
    // Converts the hour to 12-hour format.
    int displayHour = time.hour % 12;

    // Changes 0 to 12 for midnight and noon.
    if (displayHour == 0)
    {
        displayHour = 12;
    }

    // Determines whether the 12-hour clock displays AM or PM.
    string period = (time.hour < 12) ? "AM" : "PM";

    // Creates the formatted 12-hour clock time.
    ostringstream clock12;
    clock12 << setfill('0')
            << setw(2) << displayHour << ":"
            << setw(2) << time.minute << ":"
            << setw(2) << time.second << " "
            << period;

    // Creates the formatted 24-hour clock time.
    ostringstream clock24;
    clock24 << setfill('0')
            << setw(2) << time.hour << ":"
            << setw(2) << time.minute << ":"
            << setw(2) << time.second;

    // Displays both clocks side by side.
    cout << "\n";
    cout << "+-----------------------------+   +-----------------------------+\n";
    cout << "|          12-Hour Clock      |   |          24-Hour Clock      |\n";
    cout << "| " << right << setw(28) << clock12.str()
         << " |   | " << setw(28) << clock24.str() << " |\n";
    cout << "+-----------------------------+   +-----------------------------+\n";
}
// Displays the menu options for the user.
void DisplayMenu()
{
    cout << "\n";
    cout << "****************************\n";
    cout << "* 1 - Add One Hour         *\n";
    cout << "* 2 - Add One Minute       *\n";
    cout << "* 3 - Add One Second       *\n";
    cout << "* 4 - Exit Program         *\n";
    cout << "****************************\n";
}
// Adds one hour to both clock displays.
void AddOneHour(ClockTime &time)
{
    time.hour = (time.hour + 1) % 24;
}
// Adds one minute and handles hour rollover.
void AddOneMinute(ClockTime &time)
{
    time.minute++;

    if (time.minute == 60)
    {
        time.minute = 0;
        AddOneHour(time);
    }
}
// Adds one second and handles minute and hour rollover.
void AddOneSecond(ClockTime &time)
{
    time.second++;

    if (time.second == 60)
    {
        time.second = 0;
        AddOneMinute(time);
    }
}
int main()
{
    // Gets the starting time for both clocks.
    ClockTime currentTime = GetInitialTime();

    int choice;
    bool running = true;

    // Displays the initial clock times.
    DisplayClocks(currentTime);

    // Continues displaying the menu until the user exits.
    while (running)
    {
        DisplayMenu();

        cout << "Enter your selection: ";
        cin >> choice;

        // Checks whether the user entered a valid number.
        if (cin.fail())
        {
            cout << "Invalid input. Please enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // Clears any remaining input.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Processes the user's menu selection.
        switch (choice)
        {
        case 1:
            AddOneHour(currentTime);
            DisplayClocks(currentTime);
            break;

        case 2:
            AddOneMinute(currentTime);
            DisplayClocks(currentTime);
            break;

        case 3:
            AddOneSecond(currentTime);
            DisplayClocks(currentTime);
            break;

        case 4:
            cout << "Exiting program. Goodbye!\n";
            running = false;
            break;

        default:
            cout << "Invalid selection. Please choose 1-4.\n";
            break;
        }
    }

    return 0;
}