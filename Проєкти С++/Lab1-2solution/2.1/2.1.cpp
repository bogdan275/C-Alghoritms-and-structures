#include <fstream>  
#include <iostream> 
#include <sstream>   
#include <string>    
#include <vector> 
using namespace std;

struct Student {
    string name;
    int age;
    string grade;
	int course;
};

//double calculate_average_grade(const vector<Student>& students)
//{
//    for (const auto& student : students)
//    {
//        
//	}
//}

int main()
{
	string path = "Data.csv";
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Could not open file " << path << endl;
        return 1;
    }

    vector<Student> students;
    
    string line;
    
    getline(file, line); 
    while (getline(file, line)) 
    {
        constexpr char SEPARATOR = ',';
        if (line.empty()) {
            continue;
        }

		cout << line << endl;

        stringstream row(line); 
        string name; 

        getline(row, name, SEPARATOR); // читаємо перший елемент та записуємо у тимчасову зміну
        
        //.push_back(name);
    }
}
