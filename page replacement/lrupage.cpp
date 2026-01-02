#include <bits/stdc++.h>
using namespace std;
int main()
{
    int frameSize, referenceStringSize;
    deque<int> dq;
    cout << "Enter number of frames:" << endl;
    cin >> frameSize;
    cout << "Enter the size of the reference string" << endl;
    cin >> referenceStringSize;
    vector<int> referenceString(referenceStringSize, -1);
    // vector<int> referenceString{7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    // int referenceStringSize = referenceString.size();
    for (int i = 0; i < referenceStringSize; i++)
    {
        cout << "Enter request " << i + 1 << endl;
        cin >> referenceString[i];
    }
    int hits = 0;
    for (int i = 0; i < referenceStringSize; i++)
    {
        bool isPresent = false;
        auto elementIt = dq.begin();
        for (auto it = dq.begin(); it != dq.end(); it++)
        {
            if (*it == referenceString[i])
            {
                isPresent = true;
                elementIt = it;
                break;
            }
        }
        if (isPresent)
        {
            hits++;
            dq.erase(elementIt);
            dq.push_back(referenceString[i]);
        }
        else
        {
            if (dq.size() == frameSize)
            {
                dq.pop_front();
            }
            dq.push_back(referenceString[i]);
        }
    }

    int misses = referenceStringSize - hits;
    float hitRatio = (hits * 1.0) / referenceStringSize;
    float missRatio = (misses * 1.0) / referenceStringSize;
    cout << "Total number of hits:" << hits << endl;
    cout << "Total number of misses:" << misses << endl;
    cout << "The hit ratio is:" << hitRatio << endl;
    cout << "The miss ratio is:" << missRatio << endl;
}