#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <string>
#include <algorithm>

using namespace std;

template <typename T, typename Func>
vector<int> genericSearch(const vector<T> &items, Func condition)
{
    vector<int> result;

    for (size_t i = 0; i < items.size(); i++)
    {
        if (condition(items[i]))
            result.push_back(i);
    }

    return result;
}

static string toLowerCase(const string &s)
{
    string t = s;

    transform(
        t.begin(),
        t.end(),
        t.begin(),
        ::tolower);

    return t;
}

static bool containsIgnoreCase(
    const string &text,
    const string &key)
{
    return toLowerCase(text)
               .find(toLowerCase(key)) != string::npos;
}

#endif