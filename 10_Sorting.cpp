#include <iostream>
#include <vector>
using namespace std;

// Bubble Sort
void bubbleSort(vector<int>& arr) 
{
    int n = arr.size();
    bool swapped;

    // Total passes = n-1
    for (int i = 0; i < n - 1; i++) {

        swapped = false;

        // Last i elements already sorted
        for (int j = 0; j < n - i - 1; j++) {

            // Adjacent compare
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }

        // If no swap happened → array already sorted
        if (!swapped) break;
    }
}

// Selection Sort
void selectionSort(vector<int> &arr)
{
    int n = arr.size();
    for (int i = 0; i < n-1; i++)
    {
        int minEle_idx = i; // assume current index is minimum

        // find actual minimum index in remaining array
        for (int j = i+1; j < n; j++)
        {
            if(arr[minEle_idx]>arr[j])
            minEle_idx = j;
        }
        // swap the found minimum with element at i
        swap(arr[i],arr[minEle_idx]);
    }
    
}

// Insertion Sort
void insertionSort(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 1; i < n; i++)
    {
        int key = arr[i],j=i-1;
        // Shift all elements greater than key to the right
        while (key<arr[j] && j>=0)
        {
            arr[j+1] = arr[j];
            j--;
        }
        // Place key at the correct position
        arr[j+1]=key;
    }
    
}

// Merge Sort
void merger(vector<int>& arr,int st,int end,int mid)
{
    vector<int> temp;
    int i = st, j = mid+1;
    while (i <= mid && j <= end)
    {
        if(arr[i]<=arr[j]) temp.push_back(arr[i++]);
        else temp.push_back(arr[j++]);    
    }
    while (i<=mid)
    {
        temp.push_back(arr[i++]);
    }
    while (j<=end)
    {
        temp.push_back(arr[j++]);
    }

    for(int j = 0;j<temp.size();j++)
    {
        arr[st+j]=temp[j];
    }
    return;
}
void mergeSort(vector<int> &arr,int st,int end)
{
    int mid = st +(end-st)/2;
    if(st>=end) return;

    mergeSort(arr,st,mid);
    mergeSort(arr,mid+1,end);
    merger(arr,st,end,mid);
    
}


//Quick Sort
int partition(vector<int>& arr, int st, int end)
{
    int idx = st-1,j=1,pivot = arr[end];
    for (int i = st; i < end; i++)
    {
        if (arr[i]<=pivot)
        {
            idx++;
            swap(arr[idx],arr[i]);
        }
    }
    idx++;
    swap(arr[idx],arr[end]);
    return idx;
    
}

void quickSort(vector<int>& arr, int st, int end)
{
    if(st<end)
    {
        int pivot = partition(arr,st,end);
    
        quickSort(arr,st,pivot-1);
        quickSort(arr,pivot+1,end);

    }

}

int main() 
{
    vector<int> arr = {5, 1, 4, 2, 8};
    int n = arr.size();
    
    cout << "Before Sorting: ";
    for (int x : arr) cout << x << " ";

    mergeSort(arr,0,n-1);

    cout << "\nAfter Sorting:  ";
    for (int x : arr) cout << x << " ";
    return 0;
}
