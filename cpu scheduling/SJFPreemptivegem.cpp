#include<bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<int> pid(n), at(n), bt(n), ct(n), tat(n), wt(n), rem_bt(n);
    vector<float> penalty(n);
    for(int i=0; i<n; i++){
        pid[i] = i+1;
        cout << "Enter AT and BT for P" << i+1 << ": ";
        cin >> at[i] >> bt[i];
        rem_bt[i] = bt[i];
    }
    int current_time = 0;
    int completed = 0;
    while(completed < n) {
        int idx = -1;
        int min_rem_time = INT_MAX; 
        for(int i=0; i<n; i++) {
            if(rem_bt[i] > 0 && at[i] <= current_time) {
                if(rem_bt[i] < min_rem_time) {
                    min_rem_time = rem_bt[i];
                    idx = i;
                }
                else if(rem_bt[i] == min_rem_time) {
                    if(at[i] < at[idx]) {
                        idx = i;
                    }
                }
            }
        }
        if(idx != -1) {
            rem_bt[idx]--;
            current_time++;
            if(rem_bt[idx] == 0) {
                ct[idx] = current_time;
                tat[idx] = ct[idx] - at[idx];
                wt[idx] = tat[idx] - bt[idx];
                penalty[idx] = (float)tat[idx] / bt[idx];
                completed++;
            }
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