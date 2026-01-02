#include <bits/stdc++.h>
using namespace std;
int findElementIndex(int num, vector<int> &nums)
{
    int n = nums.size();
    for (int i = 0; i < n; i++)
    {
        if (nums[i] == num)
            return i;
    }
    return -1;
}
int main()
{
    int frameSize, referenceStringSize;
    cout << "Enter number of frames:" << endl;
    cin >> frameSize;
    cout << "Enter the size of the reference string" << endl;
    cin >> referenceStringSize;
    vector<int> referenceString(referenceStringSize, -1);
    vector<int> frame(frameSize, -1);
    for (int i = 0; i < referenceStringSize; i++)
    {
        cout << "Enter request " << i + 1 << endl;
        cin >> referenceString[i];
    }
    int indexToReplace = 0;
    int hits = 0;
    for (int i = 0; i < referenceStringSize; i++)
    {
        if (findElementIndex(referenceString[i], frame) == -1)
        {
            frame[indexToReplace] = referenceString[i];
            indexToReplace = (indexToReplace + 1) % frameSize;
        }
        else
        {
            hits++;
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