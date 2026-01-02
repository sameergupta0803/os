#include <bits/stdc++.h>
using namespace std;
int worstMemoryBlockIndex(vector<bool> &isEmptyBlock, vector<int> &memoryBlock, int memoryRequest)
{
    int worstIndex = -1;
    int worstMemory = INT_MIN;
    for (int i = 0; i < memoryBlock.size(); i++)
    {
        if (isEmptyBlock[i])
        {
            if (memoryBlock[i] >= memoryRequest && memoryBlock[i] > worstMemory)
            {
                worstIndex = i;
                worstMemory = memoryBlock[i];
            }
        }
    }
    return worstIndex;
}
int main()
{
    vector<int> memoryBlock{256, 512, 126, 32, 64};
    vector<bool> isEmptyBlock(memoryBlock.size(), true);
    int totalMemory = 0;
    for (int i = 0; i < memoryBlock.size(); i++)
        totalMemory += memoryBlock[i];
    vector<int> memoryRequests{500, 120, 250, 30};
    int memoryUtilizedByRequests = 0;
    int internalFragmentation = 0;
    int noOfReqNotFulfilled = 0;
    for (int i = 0; i < memoryRequests.size(); i++)
    {
        int worstIndex = worstMemoryBlockIndex(isEmptyBlock, memoryBlock, memoryRequests[i]);
        if (worstIndex == -1)
        {
            noOfReqNotFulfilled++;
            continue;
        }
        isEmptyBlock[worstIndex] = false;
        memoryUtilizedByRequests += memoryRequests[i];
        internalFragmentation += memoryBlock[worstIndex] - memoryRequests[i];
    }
    int totalUnusedMemory = totalMemory - memoryUtilizedByRequests;
    int externalFragmentation = 0;
    if (noOfReqNotFulfilled > 0)
    {
        for (int i = 0; i < memoryBlock.size(); i++)
            if (isEmptyBlock[i])
                externalFragmentation += memoryBlock[i];
    }
    cout << "Total internal fragmentation:" << internalFragmentation << "KB" << endl;
    cout << "Total external fragmentation:" << externalFragmentation << "KB" << endl;
    cout << "Total unused memory:" << totalUnusedMemory << "KB" << endl;
    cout << "Number of requests not fulfilled:" << noOfReqNotFulfilled << endl;
    return 0;
}
