#include<bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<int> pid(n), at(n), bt(n), ct(n), tat(n), wt(n);
    vector<float> penalty(n);
    vector<bool> is_completed(n, false);
    for(int i=0; i<n; i++){
        pid[i] = i+1;
        cout << "Enter AT and BT for P" << i+1 << ": ";
        cin >> at[i] >> bt[i];
    }
    int current_time = 0;
    int completed = 0;
    while(completed < n) {
        int idx = -1;
        int shortest_burst = INT_MAX;
        for(int i=0; i<n; i++) {
            if(!is_completed[i] && at[i] <= current_time) {
                if(bt[i] < shortest_burst) {
                    shortest_burst = bt[i];
                    idx = i;
                }
                else if(bt[i] == shortest_burst) {
                    if(at[i] < at[idx]) {
                        idx = i;
                    }
                }
            }
        }
        if(idx != -1) {
            ct[idx] = current_time + bt[idx];
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];
            penalty[idx] = (float)tat[idx] / bt[idx];
            
            is_completed[idx] = true;
            completed++;
            current_time = ct[idx];
        } else {
            current_time++;
        }
    }
    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\tPenalty\n";
    int sum_tat = 0, sum_wt = 0;
    float sum_penalty = 0;
    for(int i=0; i<n; i++){
        sum_tat += tat[i];
        sum_wt += wt[i];
        sum_penalty += penalty[i];
        cout << pid[i] << "\t" << at[i] << "\t" << bt[i] 
             << "\t" << ct[i] << "\t" << tat[i] << "\t" << wt[i] << "\t" << penalty[i] << endl;
    }
    cout << "\nAvg TAT: " << (float)sum_tat/n;
    cout << "\nAvg WT: " << (float)sum_wt/n << endl;
}