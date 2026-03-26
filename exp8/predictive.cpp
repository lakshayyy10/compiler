#include <iostream>
#include <map>
#include <set>
#include <vector>
using namespace std;

map<char, vector<string>> grammar;
map<char, set<char>> FIRST;
map<char, set<char>> FOLLOW;

void findFirst(char c)
{
    if (!isupper(c))
    {
        FIRST[c].insert(c);
        return;
    }

    for (string prod : grammar[c])
    {
        for (char symbol : prod)
        {
            findFirst(symbol);

            for (char f : FIRST[symbol])
                if (f != 'e')
                    FIRST[c].insert(f);

            if (FIRST[symbol].count('e') == 0)
                break;
        }
    }
}

void findFollow(char c)
{
    for (auto rule : grammar)
    {
        char lhs = rule.first;

        for (string prod : rule.second)
        {
            for (int i = 0; i < prod.size(); i++)
            {
                if (prod[i] == c)
                {
                    if (i + 1 < prod.size())
                    {
                        char next = prod[i + 1];

                        for (char f : FIRST[next])
                            if (f != 'e')
                                FOLLOW[c].insert(f);
                    }
                    else if (lhs != c)
                    {
                        for (char f : FOLLOW[lhs])
                            FOLLOW[c].insert(f);
                    }
                }
            }
        }
    }
}

int main()
{
    int n;
    cout << "Enter number of productions: ";
    cin >> n;

    cout << "Enter productions (Example: E=TR)\n";

    for (int i = 0; i < n; i++)
    {
        string prod;
        cin >> prod;

        char lhs = prod[0];
        string rhs = prod.substr(2);

        grammar[lhs].push_back(rhs);
    }

    // FIRST
    for (auto rule : grammar)
        findFirst(rule.first);

    // FOLLOW
    FOLLOW[grammar.begin()->first].insert('$');

    for (auto rule : grammar)
        findFollow(rule.first);

    cout << "\nFIRST Sets\n";
    for (auto f : FIRST)
    {
        cout << "FIRST(" << f.first << ") = { ";
        for (char x : f.second)
            cout << x << " ";
        cout << "}\n";
    }

    cout << "\nFOLLOW Sets\n";
    for (auto f : FOLLOW)
    {
        cout << "FOLLOW(" << f.first << ") = { ";
        for (char x : f.second)
            cout << x << " ";
        cout << "}\n";
    }

    cout << "\nPredictive Parsing Table Entries\n";
    for (auto rule : grammar)
    {
        char A = rule.first;

        for (string prod : rule.second)
        {
            char firstSymbol = prod[0];

            for (char t : FIRST[firstSymbol])
            {
                cout << "M[" << A << "," << t << "] = "
                     << A << "->" << prod << endl;
            }

            if (FIRST[firstSymbol].count('e'))
            {
                for (char f : FOLLOW[A])
                {
                    cout << "M[" << A << "," << f << "] = "
                         << A << "->" << prod << endl;
                }
            }
        }
    }

    return 0;
}
