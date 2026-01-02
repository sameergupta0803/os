#include <bits/stdc++.h>
using namespace std;

int main()
{
    int f, n;
    cout << "Enter frames and ref string size: ";
    cin >> f >> n;
    vector<int> pages(n);
    for (int i = 0; i < n; i++) cin >> pages[i];
    deque<int> dq;
    int hits = 0;
    for (int page : pages)
    {
        auto it = find(dq.begin(), dq.end(), page);
        if (it != dq.end()) {
            hits++;
            dq.erase(it);
        } 
        else {
            if (dq.size() == f) 
                dq.pop_front();
        }
        dq.push_back(page);
    }
    cout << "Hits: " << hits << "\nMisses: " << n - hits << endl;
    cout << "Hit Ratio: " << (float)hits / n << endl;
}