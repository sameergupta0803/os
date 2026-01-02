#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, head;
    cout << "--------------------SSTF DISK SCHEDULING-------------------------" << endl;
    cout << "Enter head position: ";
    cin >> head;
    cout << "Enter number of disk requests: ";
    cin >> n;
    vector<int> diskRequests(n);
    for(int i = 0; i < n; i++){
        cout << "Enter request number " << i+1 << ": ";
        cin >> diskRequests[i];
    }
    int totalSeekTime = 0;
    // SSTF Logic: Repeat until all requests are handled
    while(!diskRequests.empty()) {
        int minDiff = INT_MAX;
        int index = -1;
        // Find the request closest to the CURRENT head position
        for(int i = 0; i < diskRequests.size(); i++) {
            int diff = abs(diskRequests[i] - head);
            if(diff < minDiff) {
                minDiff = diff;
                index = i;
            }
        }
        // Add the seek time and move head to that position
        totalSeekTime += minDiff;
        head = diskRequests[index]; 
        // Remove the processed request so we don't visit it again
        diskRequests.erase(diskRequests.begin() + index);
    }
    cout << "Total seek time using SSTF disk scheduling: " << totalSeekTime << endl;
    cout << "Average seek time using SSTF disk scheduling: " << (float)totalSeekTime / n << endl;
    return 0;
}