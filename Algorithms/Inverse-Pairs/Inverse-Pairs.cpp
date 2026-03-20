#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    int merge(vector<int> &arr, vector<int> &tmp, int l, int r) // using reference passing for easy modification
    // process the range of arr from l to r
    {
        if (l >= r)
        {
            return 0;
        }
        else
        {
            int mid = (l + r) / 2;
            int sum = merge(arr, tmp, l, mid) + merge(arr, tmp, mid + 1, r);
            // similar to merge sort£¬deviding arr into two parts
            int i = l, j = mid + 1;
            int now = l; // a pointer used to assign values to tmp
            while (i <= mid && j <= r)
            {
                if (arr[i] <= arr[j]) // it means there are j-(mid+1) elements which are smaller than arr[i]
                {
                    sum += j - (mid + 1);
                    tmp[now] = arr[i];
                    i++;
                    now++;
                }
                else if (arr[i] > arr[j])
                {
                    tmp[now] = arr[j];
                    j++;
                    now++;
                }
            }
            if (i == mid + 1) // when the loop is completed,i should point at mid+1 because the last "i++" will be execute as well
            {
                while (j <= r)
                {
                    tmp[now] = arr[j];
                    now++;
                    j++;
                }
            }
            else if (j == r + 1)
            {
                while (i <= mid)
                {
                    sum += j - (mid + 1); //
                    tmp[now] = arr[i];
                    now++;
                    i++;
                }
            }
            copy(tmp.begin() + l, tmp.begin() + r + 1, arr.begin() + l); // copy the elements from l to r to arr
            return sum;
        }
    }
    int reversePairs(vector<int> &record)
    {
        int s = record.size();
        vector<int> tmp(s);
        int re = merge(record, tmp, 0, s - 1);
        return re;
    }
};

int main(void)
{
    vector<int> record;
    int i;
    while (cin >> i)
    {
        record.push_back(i);
    }
    Solution s;
    int re = s.reversePairs(record);
    cout << re;
    return 0;
}