#include<bits/stdc++.h>
using namespace std;

int main(){
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter Time Quantum: ";
    cin >> tq;

    vector<int> pid(n), at(n), bt(n), ct(n), tat(n), wt(n), rem_bt(n);
    vector<float> penalty(n);
    vector<bool> visited(n, false); 
    queue<int> q; 
    for(int i=0; i<n; i++){
        pid[i] = i+1;
        cout << "Enter AT and BT for P" << i+1 << ": ";
        cin >> at[i] >> bt[i];
        rem_bt[i] = bt[i];
    }
    int current_time = 0;
    int completed = 0;
    for(int i=0; i<n; i++) {
        if(at[i] <= current_time && !visited[i]) {
            q.push(i);
            visited[i] = true;
        }
    }
    while(completed < n) {
        if(q.empty()) {
            current_time++;
            for(int i=0; i<n; i++) {
                if(at[i] <= current_time && !visited[i]) {
                    q.push(i);
                    visited[i] = true;
                }
            }
            continue;
        }
        int idx = q.front();
        q.pop();
        int execute_time = min(tq, rem_bt[idx]);    
        rem_bt[idx] -= execute_time;
        current_time += execute_time;
        for(int i=0; i<n; i++) {
            if(at[i] <= current_time && !visited[i]) {
                q.push(i);
                visited[i] = true;
            }
        }
        if(rem_bt[idx] == 0) {
            ct[idx] = current_time;
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];
            penalty[idx] = (float)tat[idx] / bt[idx];
            completed++;
        } else {
            q.push(idx);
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
    cout << "\nAvg WT: " << (float)sum_wt/n;
    cout << "\nAvg Penalty: " << sum_penalty/n << endl;
}