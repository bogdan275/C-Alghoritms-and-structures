#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void quick_sort(vector<int>& arr, int left, int right) 
{
    if (left >= right) 
    {
        return;
    }

    int pivot = arr[right];
    int partition_index = left;
    for (int i = left; i < right; ++i) 
    {
        if (arr[i] <= pivot) 
        {
            swap(arr[i], arr[partition_index]);
            partition_index++;
        }
    }

    swap(arr[partition_index], arr[right]);
    quick_sort(arr, left, partition_index - 1);
	quick_sort(arr, partition_index + 1, right);
}

int main() {
    vector<int> arr = { 5, 2, 9, 1, 7, 3 };

    cout << "Початковий масив: ";
    for (int value : arr) {
        cout << value << ' ';
    }
    cout << endl;

    quick_sort(arr, 0, arr.size() - 1);

    cout << "Відсортований масив: ";
    for (int value : arr) {
        cout << value << ' ';
    }
    cout << endl;

    return 0;
}