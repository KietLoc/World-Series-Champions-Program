#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

//Reads team names (or winners) line-by-line from a file into ‘list’.
void getTeams(const string& filename, vector<string>& list) 
{
    ifstream fin(filename);
    if (!fin) {
        cerr << "Error: could not open file " << filename << endl;
        exit(1);
    }
    string line;
    while (getline(fin, line)) 
    {
        if (!line.empty()) 
        {
            list.push_back(line);
        }
    }
}

//Counts how many times ‘team’ appears in ‘winners’.
int findWinner(const string& team, const vector<string>& winners) 
{
    int count = 0;
    for (const auto& w : winners) 
    {
        if (w == team) 
        {
            ++count;
        }
    }
    return count;
}

int main() 
{
    vector<string> teams;
    vector<string> winners;

    getTeams("Teams.txt", teams);
    getTeams("WorldSeriesWinners.txt", winners);

    cout << "Team Names:\n";
    for (const auto& team : teams) 
    {
        cout << team << endl;
    }
    cout << endl;

    while (true) 
    {
        cout << "Enter the name of a team (enter quit to end):\n";
        string query;
        getline(cin, query);
        if (query == "quit") 
        {
            break;
        }

        bool found = false;
        for (const auto& t : teams) 
        {
            if (t == query) 
            {
                found = true;
                break;
            }
        }
        if (!found) 
        {
            cout << "'" << query << "' is not on the team list.\n\n";
            continue;
        }

        int wins = findWinner(query, winners);
        cout << "\n" << query << " won the World Series " << wins << " time" << (wins != 1 ? "s" : "") << ".\n\n";
    }

    cout << "Good?bye!\n";
    return 0;
}
