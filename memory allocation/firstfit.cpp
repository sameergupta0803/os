#include <bits/stdc++.h>
using namespace std;
int firstMemoryBlockIndex(vector<bool> &isEmptyBlock, vector<int> &memoryBlock, int memoryRequest)
{
    for (int i = 0; i < memoryBlock.size(); i++)
    {
        if (isEmptyBlock[i])
        {
            if (memoryBlock[i] >= memoryRequest)
                return i;
        }
    }
    return -1;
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
        int firstIndex = firstMemoryBlockIndex(isEmptyBlock, memoryBlock, memoryRequests[i]);
        if (firstIndex == -1)
        {
            noOfReqNotFulfilled++;
            continue;
        }
        isEmptyBlock[firstIndex] = false;
        memoryUtilizedByRequests += memoryRequests[i];
        internalFragmentation += memoryBlock[firstIndex] - memoryRequests[i];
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
