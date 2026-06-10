#include <iostream>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

// --------------------------------------------------------------------1
string to_lower(string s) {
    for (char& c : s) {
        c = tolower(c);
    }
    return s;
}

unordered_map<string, int> count_words(const string& text) 
{
    unordered_map<string, int> word_count;
    istringstream stream(text);
    string word;
    while (stream >> word)
    {
        word = to_lower(word);
        word_count[word]++;
    }
	return word_count;
}










// --------------------------------------------------------------------2

unordered_map<int, vector<int>> group_by_frequency(const vector<int>& arr)
{
    unordered_map<int, int> frequency_map;
    for (int num : arr) 
    {
        frequency_map[num]++;
    }
    unordered_map<int, vector<int>> grouped;
    for (const auto& pair : frequency_map) 
    {
        int num = pair.first;
        int freq = pair.second;
        grouped[freq].push_back(num);
    }
	return grouped;
}

















//--------------------------------------------------------------------3

vector<int> find_intersection(const vector<int>& arr1, const vector<int>& arr2) {
	unordered_set<int> set1;
    for (int i = 0; i < arr1.size(); i++) {
        set1.insert(arr1[i]);
    }

    unordered_set<int> intersection;
    for (int j = 0; j < arr2.size(); j++) {
        if (set1.find(arr2[j]) != set1.end()) {
            intersection.insert(arr2[j]);
        }
	}
	return vector<int>(intersection.begin(), intersection.end());
}

vector<int> find_union(const vector<int>& arr1, const vector<int>& arr2) {
	unordered_set<int> union_set;
    for (int i = 0; i < arr1.size(); i++) {
		union_set.insert(arr1[i]);
    }

    for (int j = 0; j < arr2.size(); j++) {
        union_set.insert(arr2[j]);
    }

	return vector<int>(union_set.begin(), union_set.end());
}























int main() {
// -----------------------------------------------------------------1
    string text = "Hello world hello programming "
        "Programming is fun "
        "World of programming";

    auto word_count = count_words(text);


    cout << "=== ЧАСТОТА СЛІВ ===\n";
    for (const auto& pair : word_count) {
        cout << pair.first << ": " << pair.second << "\n";
	}

// -----------------------------------------------------------------2
    
    vector<int> arr = { 1, 2, 2, 3, 3, 3, 4, 4, 4, 4, 5 };

    cout << "Початковий масив: ";
    for (int num : arr) 
    {
        cout << num << " ";
    }
    cout << "\n\n";

    auto groups = group_by_frequency(arr);

    cout << "=== ГРУПУВАННЯ ЗА ЧАСТОТОЮ ===\n";
    for (const auto& pair : groups) 
    {
        cout << "Частота " << pair.first << ": ";
        for (int num : pair.second) 
        {
			cout << num << " ";
        }
		cout << "\n";
    }
	cout << "\n";
// -----------------------------------------------------------------3
    
    vector<int> arr1 = { 1, 2, 2, 3, 4, 5 };
    vector<int> arr2 = { 3, 4, 4, 5, 6, 7 };

    cout << "Масив 1: ";
    for (int num : arr1) 
    {
        cout << num << " ";
    }
    cout << "\n";

    cout << "Масив 2: ";
    for (int num : arr2)
    {
        cout << num << " ";
    }
    cout << "\n\n";

    // Перетин
    vector<int> intersection = find_intersection(arr1, arr2);

    cout << "=== ПЕРЕТИН (спільні елементи) ===\n";
    for (int num : intersection)
    {
        cout << num << " ";
	}
    cout << "\n\n";

    // Об'єднання
    vector<int> union_result = find_union(arr1, arr2);
    // Ваш код тут

    cout << "=== ОБ'ЄДНАННЯ (всі унікальні) ===\n";
    for (int num : union_result) 
    {
        cout << num << " ";
	}
    cout << "\n";
    
    return 0;
}