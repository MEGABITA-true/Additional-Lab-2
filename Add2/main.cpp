#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

struct Note 
{
    int value;
    int count;
};

struct InputData 
{
    vector<Note> wallet;
    int amount;
    string strategy;
};

string readFile(const string& filename) 
{
    ifstream in(filename);
    string s((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    return s;
}
void skipSpaces(const string& s, int& p) 
{
    while (p < (int)s.size() && isspace(s[p])) p++;
}

int parseInt(const string& s, int& p) 
{
    skipSpaces(s, p);

    int x = 0;
    while (p < (int)s.size() && isdigit(s[p])) 
    {
        x = x * 10 + (s[p] - '0');
        p++;
    }
    return x;
}

string parseString(const string& s, int& p) 
{
    skipSpaces(s, p);

    string r;

    if (s[p] == '"') p++;

    while (p < (int)s.size() && s[p] != '"') 
    {
        r += s[p++];
    }

    if (p < (int)s.size() && s[p] == '"') p++;

    return r;
}
InputData parseInput(const string& s) 
{
    InputData data;

    int p = 0;

    while (p < (int)s.size()) 
    {
        skipSpaces(s, p);

        if (s[p] == '"') 
        {
            string key = parseString(s, p);

            skipSpaces(s, p);
            if (s[p] == ':') p++;
            if (key == "wallet") 
            {
                skipSpaces(s, p);

                while (p < (int)s.size() && s[p] != '[') p++;
                p++;

                while (true) {
                    skipSpaces(s, p);

                    if (s[p] == ']') 
                    {
                        p++;
                        break;
                    }
                    if (s[p] == '[') 
                    {
                        p++;
                        int v = parseInt(s, p);
                        while (s[p] != ',') p++;
                        p++;
                        int c = parseInt(s, p);
                        while (s[p] != ']') p++;
                        p++;
                        data.wallet.push_back({v, c});
                    }

                    while (p < (int)s.size() && s[p] != '[' && s[p] != ']') p++;
                }
            }
            else if (key == "amount") 
            {
                data.amount = parseInt(s, p);
            }
            else if (key == "strategy") 
            {
                data.strategy = parseString(s, p);
            }
        }
        else 
        {
            p++;
        }
    }
    return data;
}
bool dfs(int idx, int remain, const vector<Note>& notes, vector<int>& cur, vector<int>& ans)
{
    if (remain == 0) 
    {
        ans = cur;
        return true;
    }
    if (idx == (int)notes.size()) 
    {
        return false;
    }
    int value = notes[idx].value;
    int limit = min(notes[idx].count, remain / value);
    for (int take = limit; take >= 0; --take) 
    {
        cur[idx] = take;
        int newRemain = remain - take * value;
        if (newRemain < 0) continue;
        if (dfs(idx + 1, newRemain, notes, cur, ans)) 
        {
            return true;
        }
    }
    return false;
}

void dfsUniform(int idx, int remain, const vector<Note>& notes, vector<int>& cur, vector<int>& best, int& bestDiff, int& bestMaxFreq) 
{
    if (idx == notes.size()) 
    {
        if (remain != 0)
            return;
        int mn = INT_MAX;
        int mx = 0;
        for (int x : cur) 
        {
            mn = min(mn, x);
            mx = max(mx, x);
        }
        int diff = mx - mn;
        int maxFreq = 0;
        for (int x : cur) 
        {
            if (x == mx)
                maxFreq++;
        }
        if (diff < bestDiff || (diff == bestDiff && maxFreq > bestMaxFreq)) 
        {
            bestDiff = diff;
            bestMaxFreq = maxFreq;
            best = cur;
        }
        return;
    }
    int value = notes[idx].value;
    int limit = min(notes[idx].count, remain / value);
    for (int take = 0; take <= limit; ++take) 
    {
        cur[idx] = take;
        dfsUniform(idx + 1, remain - take * value, notes, cur, best, bestDiff, bestMaxFreq);
    }
}
void writeOutput(const vector<Note>& notes, const vector<int>& ans) 
{
    ofstream out("output.json");
    out << "[\n";
    out << "{\n";
    out << "  \"dispense\": [";
    bool first = true;
    for (int i = 0; i < (int)notes.size(); ++i) 
    {
        if (ans[i] == 0) continue;
        if (!first) out << ", ";
        out << "[" << notes[i].value << ", " << ans[i] << "]";
        first = false;
    }
    out << "]\n";
    out << "}\n";
    out << "]\n";
}
void writeEmpty() 
{
    ofstream out("output.json");
    out << "{\n";
    out << "  \"dispense\": []\n";
    out << "}\n";
}
int main() 
{
    string json = readFile("input.json");
    InputData data = parseInput(json);
    vector<Note> notes = data.wallet;
    if (data.strategy == "MAX") 
    {
        sort(notes.begin(), notes.end(), [](const Note& a, const Note& b) 
        {
            return a.value > b.value;
        });
    }
    else 
    {
        sort(notes.begin(), notes.end(), [](const Note& a, const Note& b) 
        {
            return a.value < b.value;
        });
    }
    vector<int> cur(notes.size(), 0);
    vector<int> ans(notes.size(), 0);
    bool found = false;
    if (data.strategy == "MAX" || data.strategy == "MIN") 
    {
        found = dfs(0, data.amount, notes, cur, ans);
    }
    else 
    {
        int bestDiff = INT_MAX;
        int bestMaxFreq = -1;
        dfsUniform(0, data.amount, notes, cur, ans, bestDiff, bestMaxFreq);
        found = (bestDiff != INT_MAX);
    }
    if (found) 
    {
        writeOutput(notes, ans);
    }
    else 
    {
        writeEmpty();
    }
}