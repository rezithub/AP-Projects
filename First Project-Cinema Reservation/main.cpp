#include <iostream>
#include <vector>
#include <string>
#include <map>
using namespace std;
struct show
{
    string MovieName;
    int hall;
    int time;
    map<int, string> reserved;
};
typedef vector<struct show> Show;
int FindShowIndex(Show &shows, int time, int hall_number);
bool PossibleToSeat(Show &shows, int hall, int time, int showindex);
void ReportSeats(Show &shows, int hall, int time);
void ReportSeatsProcess(Show &shows);
int NumberOfAvailableSeats(Show &shows, int hall, int showindex);
void ShowList(Show &shows, int hall);
void ShowListProcess(Show &shows);
bool Possible_To_reserve(Show &shows, int showindex, int hall, int time, int seat, string name);
void Reserve(Show &shows, int hall, int time, int seat, string name);
void ReserveProcess(Show &shows);
struct show Create_Show(string name, int hall, int time);
void Add_show(Show &shows, string moviename, int time, int hall_number);
void AddShowProcesss(Show &shows);
int main()
{
    Show shows;
    string command;
    while (cin >> command)
    {
        if (command == "add_show")
        {
            AddShowProcesss(shows);
        }
        else if (command == "reserve")
        {
            ReserveProcess(shows);
        }
        else if (command == "list_movies")
        {
            ShowListProcess(shows);
        }
        else if (command == "report_seats")
        {
            ReportSeatsProcess(shows);
        }
        else
        {
            cout << "Wrong Command !" << endl;
        }
    }
}
int FindShowIndex(Show &shows, int time, int hall_number)
{
    for (int i = 0; i < shows.size(); i++)
    {
        if (shows[i].time == time && shows[i].hall == hall_number)
        {
            return i;
        }
    }
    return -1;
}
bool PossibleToSeat(Show &shows, int hall, int time, int showindex)
{
    if (showindex == -1)
    {
        cout << "No show is scheduled" << endl;
        return false;
    }
    if (shows[showindex].reserved.size() == 0)
    {
        cout << "All seats are available" << endl;
        return false;
    }
    return true;
}
void ReportSeats(Show &shows, int hall, int time)
{
    int showindex = FindShowIndex(shows, time, hall);
    if (!PossibleToSeat(shows, hall, time, showindex))
    {
        return;
    }
    for (auto it = shows[showindex].reserved.begin(); it != shows[showindex].reserved.end(); it++)
    {
        cout << "Seat " << it->first << " is reserved by " << it->second << endl;
    }
}
void ReportSeatsProcess(Show &shows)
{
    int hall;
    int time;
    cin >> hall >> time;
    ReportSeats(shows, hall, time);
    return;
}
int NumberOfAvailableSeats(Show &shows, int hall, int showindex)
{
    if (hall == 1)
    {
        return 10 - shows[showindex].reserved.size();
    }
    else if (hall == 2)
    {
        return 20 - shows[showindex].reserved.size();
    }
    else if (hall == 3)
    {
        return 30 - shows[showindex].reserved.size();
    }
}
void ShowList(Show &shows, int hall)
{
    int showindex;
    bool MovieExist = false;
    for (int i = 1; i <= 24; i++)
    {
        showindex = FindShowIndex(shows, i, hall);
        if (showindex != -1)
        {
            cout << shows[showindex].MovieName << " at " << i << ":00: " << NumberOfAvailableSeats(shows, hall, showindex) << " seats available" << endl;
            MovieExist = true;
        }
    }
    if (MovieExist == false)
    {
        cout << "No movie found" << endl;
        return;
    }
    return;
}
void ShowListProcess(Show &shows)
{
    int hall;
    cin >> hall;
    ShowList(shows, hall);
    return;
}
bool Possible_To_reserve(Show &shows, int showindex, int hall, int time, int seat, string name)
{
    if (showindex == -1)
    {
        cout << "No show is scheduled in this hall at the specified time" << endl;
        return false;
    }
    for (auto it = shows[showindex].reserved.begin(); it != shows[showindex].reserved.end(); it++)
    {
        if (it->first == seat)
        {
            cout << "This seat is already reserved" << endl;
            return false;
        }
    }
    return true;
}
void Reserve(Show &shows, int hall, int time, int seat, string name)
{
    int showindex = FindShowIndex(shows, time, hall);
    bool possible = Possible_To_reserve(shows, showindex, hall, time, seat, name);
    if (possible)
    {
        shows[showindex].reserved[seat] = name;
        cout << "OK" << endl;
        return;
    }
    return;
}
void ReserveProcess(Show &shows)
{
    int hall_number;
    int time;
    int seat_number;
    string name;
    cin >> hall_number >> time >> seat_number >> name;
    Reserve(shows, hall_number, time, seat_number, name);
    return;
}
struct show Create_Show(string name, int hall, int time)
{
    struct show show;
    show.MovieName = name;
    show.hall = hall;
    show.time = time;
    return show;
}
void Add_show(Show &shows, string moviename, int time, int hall_number)
{
    if (FindShowIndex(shows, time, hall_number) != -1)
    {
        cout << "A movie is already scheduled in this hall at this time" << endl;
        return;
    }
    struct show show = Create_Show(moviename, hall_number, time);
    shows.push_back(show);
    cout << "OK" << endl;
    return;
}
void AddShowProcesss(Show &shows)
{
    string movie_name;
    int time;
    int hall_number;
    cin >> movie_name >> time >> hall_number;
    Add_show(shows, movie_name, time, hall_number);
}