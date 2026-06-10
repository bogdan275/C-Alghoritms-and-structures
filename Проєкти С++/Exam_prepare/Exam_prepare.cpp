#include <iostream>
#include <string>
#include <array>

using namespace std;

int numbers[] = { 1, 2, 3, 4, 5 };

// 1
double Factorial(int n)
{
    if (n <= 1)
        return 1;
    return n * Factorial(n - 1);
}

// 2
int sum_digits(int n){
    //string digit = to_string(n);
    //    if (digit.length() = 0) {

    //}
    if (n == 0)
		return 0;
	return (n % 10) + sum_digits(n / 10);
}

// 3
int CountNumbers(int& number) {
    std::string num = std::to_string(number);
    return num.length();
}

// 4
int power(int& base, int exp) {
    if (exp == 0)
        return 1;
    return base * power(base, exp - 1);
}

// 5
int fibonacci(int n) {
    if (n <= 1)
        return n;
	return fibonacci(n - 1) + fibonacci(n - 2);
}

// 6
string reverse_string(string s) {
    if (s.empty())
        return s;
    return s.back() + reverse_string(s.substr(0, s.size() - 1));
}

// 7
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// 8
int binary_search(int arr[], int target, int left, int right)
{
    if (left > right) {
        return -1;
    }

    // Обчислюємо середину діапазону
    int mid = left + (right - left) / 2;

    // Перевіряємо середній елемент
    if (arr[mid] == target) {
        return mid; // Знайдено!
    }
    else if (arr[mid] < target) {
        // Шукаємо у правій половині
        return binary_search(arr, target, mid + 1, right);
    }
    else {
        // Шукаємо у лівій половині
        return binary_search(arr, target, left, mid - 1);
    }
}

// 9
template <typename T>
T max_of_two(T a, T b) {
    return (a > b) ? a : b;
}

// 10 
template <typename T>
void swap_values(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// 11
template <typename T>
T array_sum(numbers&, n) {
	return numbers[n - 1] + array_sum(numbers, n - 1);
}

// 12
template <typename T>
T find_min(T arr[], int n) {
    if (n == 1)
        return arr[0];
    T min_of_rest = find_min(arr, n - 1);
    return (arr[n - 1] < min_of_rest) ? arr[n - 1] : min_of_rest;
}

// 13
void bubble_sort(numbers&) {
    // Зовнішній цикл - кількість проходів
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false; // Прапорець для оптимізації

        // Внутрішній цикл - порівняння сусідніх елементів
        for (int j = 0; j < n - i - 1; j++) {
            // Порівнюємо сусідні елементи
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        // Оптимізація: якщо не було обмінів, масив вже відсортований
        if (!swapped) {
            break;
        }
    }
}

//14
void election_sort(numbers&) {
    int n = numbers.size();

    // Проходимо по всіх позиціях, крім останньої
    for (int i = 0; i < n - 1; i++) {
        // Припускаємо, що поточний елемент - мінімальний
        int minIdx = i;

        // Шукаємо справжній мінімум у невідсортованій частині
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j; // Знайшли новий мінімум
            }
        }

        // Обмінюємо знайдений мінімум з поточною позицією
        // Оптимізація: обмінюємо тільки якщо потрібно
        if (minIdx != i) {
            std::swap(arr[i], arr[minIdx]);
        }
    }
}

// 15
void insertion_sort(numbers&) {
    int n = arr.size();

    // Починаємо з другого елемента (перший вважаємо відсортованим)
    for (int i = 1; i < n; i++) {
        int key = arr[i]; // Елемент, який будемо вставляти
        int j = i - 1;

        // Зсуваємо елементи, більші за key, на одну позицію вправо
        // Створюємо "місце" для вставки key
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j]; // Зсув вправо
            j--;
        }

        // Вставляємо key на знайдену позицію
        arr[j + 1] = key;
    }
}

// 16
bool is_sorted(arr&) {
    for (int i = 0; i < arr.size() - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false; // Знайдено елемент, що порушує порядок
        }
    }
	return true; // Масив відсортований
}

// 17
void quick_sort(arr, left, right) {
    //if (left < right
}

// 18
void merge_sort(arr, left, right) {
    ?
}

// 19
void remove_duplicates(vec) {


}
// 20
vector <int> rotate_left(vec, k) {
    for (int i = 0; i < k; i++) {
        int first = vec.front();
        vec.erase(vec.begin());
        vec.push_back(first);
	}
}

// 21
vector <int> rotate_right(vec, k) {
    for (int i = 0; i < k; i++) {
        int last = vec.back();
        vec.pop_back();
        vec.insert(vec.begin(), last);
	}
}

// 22
void insert_sorted(lst, value) {
    auto it = lst.begin();
    while (it != lst.end() && *it < value) {
        ++it;
    }
    lst.insert(it, value);
}

//23
int count_occurrences(vec, value) {
    int count = 0;
    for (const auto& elem : vec) {
        if (elem == value) {
            count++;
        }
    }
    return count;
}

// 24
//Використовуючи set, напишіть функцію unique_elements(vec), яка повертає кількість унікальних елементів.
int unique_elements(vec) {
    set<int> uniqueSet(vec.begin(), vec.end());
    return uniqueSet.size();
}

// 25
vector <int> find_common(vec1, vec2){
    set<int> set1(vec1.begin(), vec1.end());
    set<int> commonElements;
    for (const auto& elem : vec2) {
        if (set1.find(elem) != set1.end()) {
            commonElements.insert(elem);
        }
    }
    return vector<int>(commonElements.begin(), commonElements.end());
}

// 26
void reverse_string_stack(s) {
    stack<char> charStack;
    for (char c : s) {
        charStack.push(c);
    }
    s.clear();
    while (!charStack.empty()) {
        s += charStack.top();
        charStack.pop();
    }
}

// 27
bool is_balanced(string s)
{
    stack<char> stk;
    for (char ch : s)
    {
        if (ch == '(')
        {
            stk.push(ch);
        }
        else if (ch == ')')
        {
            if (stk.empty())
            {
                return false;
            }
            stk.pop();
        }
    }
    return stk.empty();
}

// 28
vector<string> generate_binary(int n) {
    vector<string> result;
    queue<string> q;
    q.push("1");
    for (int i = 0; i < n; i++) {
        string front = q.front();
        q.pop();
        result.push_back(front);
        q.push(front + "0");
        q.push(front + "1");
    }
    return result;
}

// 29
bool is_balanced(string s)
{
    stack<char> stk;
    for (char ch : s)
    {
        if (ch == '{')
        {
            stk.push(ch);
        }
        else if (ch == '}')
        {
            if (stk.empty())
            {
                return false;
            }
            stk.pop();
        }
    }
    return stk.empty();
}






int main()
{
    std::cout << "Hello World!\n";
};

