#include <iostream>
#include <vector>
using namespace std;

void insertion_sort(vector<int>& arr) 
{
    for (int i = 1; i < arr.size(); i++) 
    {
        int key = arr[i]; 
        int j = i - 1;

        while (j >= 0 && arr[j] > key) 
        {
            arr[j + 1] = arr[j];
            j--;
		}
		arr[j + 1] = key;
    }
}

int main() {
    vector<int> arr = { 5, 2, 9, 1, 3 };

    cout << "unsorted array: ";
    for (int value : arr) {
        cout << value << ' ';
    }
    cout << endl;

    insertion_sort(arr);

    cout << "sorted array: ";
    for (int value : arr) {
        cout << value << ' ';
    }
    cout << endl;

    return 0;
}
