#include <iostream> 
#include <filesystem>
#include <fstream>    // ifstream
#include <sstream>    // stringstream
#include <vector>     // vector
#include <algorithm>  // sort, min
#include <iomanip>    // fixed, setprecision
using namespace std;

struct Movie {
    string title;
    string director;
    int year;
	vector<double> ratings;
	string genre;
	int duration; 
	int budget; 
	double boxOffice; 
};


void displayRecords(const vector<Movie>& movies) {
	cout << "\n=== ВСІ ЗАПИСИ ФІЛЬМІВ ===\n";
	for (const auto& m : movies) {
		cout << "Назва: " << m.title << ", Режисер: " << m.director
			<< ", Рік: " << m.year << ", Жанр: " << m.genre
			<< ", Тривалість: " << m.duration << " хв, Бюджет: " << m.budget
			<< ", Касові збори: " << fixed << setprecision(2) << m.boxOffice << "\n";
	}
}

void displayAvarages(const vector<Movie>& movies) {
	cout << "\n=== СЕРЕДНІ РЕЙТИНГИ ФІЛЬМІВ ===\n";
	for (const auto& m : movies) {
		double sum = 0;
		for (double r : m.ratings) {
			sum += r;
		}
		double avg = sum / m.ratings.size();
		cout << m.title << ". Середній рейтинг: " << fixed << setprecision(1) << avg << "\n";
	}
}

vector<Movie> readCSV(const string& filename) {
	vector<Movie> movies;
	ifstream file(filename);
	if (!file.is_open()) {
		return movies;  
	}

	string line;
	getline(file, line); 

	while (getline(file, line)) {
		if (line.empty()) {
			continue; 
		}
		Movie m;
		stringstream ss(line);
		string field;
		// Парсинг назви (в лапках)
		getline(ss, field, '"');
		getline(ss, m.title, '"');
		getline(ss, field, ',');
		// Парсинг режисера (в лапках)
		getline(ss, field, '"');
		getline(ss, m.director, '"');
		getline(ss, field, ',');
		// Парсинг року
		getline(ss, field, ',');
		m.year = stoi(field);
		// Парсинг рейтингів (в лапках, через пробіл)
		getline(ss, field, '"');
		getline(ss, field, '"');
		stringstream ratingStream(field);
		string rating;
		while (ratingStream >> rating) {
			m.ratings.push_back(stod(rating));
		}
		// Парсинг жанру
		getline(ss, field, ',');
		getline(ss, m.genre, ',');
		// Парсинг тривалості
		getline(ss, field, ',');
		m.duration = stoi(field);
		// Парсинг бюджету
		getline(ss, field, ',');
		m.budget = stoi(field);
		// Парсинг касових зборів
		getline(ss, field);
		m.boxOffice = stod(field);
		movies.push_back(m);
	}
	return movies;
}


double getAverageRating(const Movie& m) {
	double sum = 0;
	for (double r : m.ratings) {
		sum += r;
	}
	return sum / m.ratings.size();
}

//void sortMoviesByMultipleFields(vector<Movie>& movies) {
//	sort(movies.begin(), movies.end(), [](const Movie& a, const Movie& b) {
//		return tie(a.genre, -getAverageRating(a), a.year) < tie(b.genre, -getAverageRating(b), b.year);
//		});
//}


void displayTopMovies(vector<Movie> movies, int n, bool highest) {
	sort(movies.begin(), movies.end(), [highest](const Movie& a, const Movie& b) {
		double avgA = getAverageRating(a), avgB = getAverageRating(b);
		if (avgA != avgB) {
			return highest ? avgA > avgB : avgA < avgB; 
		}
		return a.title < b.title; 
		});
	cout << "\n=== ТОП " << n << (highest ? " НАЙВИЩІ" : " НАЙНИЖЧІ") << " РЕЙТИНГИ ===\n";
	for (int i = 0; i < min(n, (int)movies.size()); i++) {
		cout << (i + 1) << ". " << movies[i].title << " - "
			<< fixed << setprecision(1) << getAverageRating(movies[i]) << "\n";
	}
}




int main() 
{
	vector<Movie> movies = readCSV("C:\\Users\\Home\\source\\Проєкти С++\\Lab6\\Movies.csv");

	if (movies.empty()) {
		cout << "Cannot open.\n";
		return 1;
	}
	displayTopMovies(movies, 3, true);
	displayTopMovies(movies, 3, false);
	displayAvarages(movies);
	//displayRecords(movies);
	//sortMoviesByMultipleFields(movies);

	return 0;
}