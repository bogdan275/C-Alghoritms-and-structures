#include <iostream>   // cout
#include <fstream>    // ifstream
#include <sstream>    // stringstream
#include <vector>     // vector
#include <algorithm>  // sort, min
#include <iomanip>    // fixed, setprecision
#include <unordered_set>
using namespace std;

struct Product
{
    string name;
	string category;
	double price;
	int quantity;
	vector<double> ratings;
	string supplier;
	string date;
	double discount;


    double getAverageRating() const {
        if (ratings.empty()) return 0.0;
        double sum = 0.0;
        for (double rating : ratings) {
            sum += rating;
        }
        return sum / ratings.size();
	}

};



vector<Product> readCSV(const string& filename) {
    vector<Product> products;
    ifstream file(filename);
    if (!file.is_open()) {
        return products; 
    }
    string line;
    getline(file, line);  

    while (getline(file, line)) {
        if (line.empty()) {
            continue;  
        }
        Product p;
        stringstream ss(line);
        string field;

        getline(ss, field, '"');
        getline(ss, p.name, '"');
        getline(ss, field, ',');

        getline(ss, field, '"');
        getline(ss, p.category, '"');
        getline(ss, field, ',');

        getline(ss, field, ',');
        p.price = stod(field);

        getline(ss, field, ',');
        p.quantity = stoi(field);

        getline(ss, field, '"');
        getline(ss, field, '"');
        stringstream ratingStream(field);
        string rating;
        while (getline(ratingStream, rating, ',')) {
            p.ratings.push_back(stod(rating));
        }

        getline(ss, field, '"');
        getline(ss, p.supplier, '"');
        getline(ss, field, ',');

        getline(ss, field, '"');
        getline(ss, p.date, '"');
        getline(ss, field, ',');

        getline(ss, field);
        p.discount = stod(field);

        products.push_back(p);
    }
    return products;
}



void displayRecords(const vector<Product>& products) {
	cout << "\n=== ВСІ ЗАПИСИ ПРОДУКТІВ ===\n";
    for (const auto& p : products) {
        cout << "Назва: " << p.name << ", Категорія: " << p.category
            << ", Ціна: " << p.price << ", Кількість: " << p.quantity
            << ", Постачальник: " << p.supplier << ", Дата: " << p.date
            << ", Знижка: " << p.discount << "%\n";
	}
}



void displayAverageRating(const vector<Product>& products) {
    cout << "\n=== СЕРЕДНІ РЕЙТИНГИ ===\n";
    for (const auto& p : products) {
        cout << p.name << ". Середній рейтинг: "
            << fixed << setprecision(1) << p.getAverageRating() << "\n";
    }
}



void displayTopRating(vector<Product> students, int n, bool highest) {
    sort(students.begin(), students.end(), [highest](const Product& a, const Product& b) {
        return highest ? a.getAverageRating() > b.getAverageRating()
                       : a.getAverageRating() < b.getAverageRating();
    });
    cout << (highest ? "\n=== ТОП " : "\n=== НАЙГІРШІ ") << n << " ПРОДУКТІВ ===\n";
    for (int i = 0; i < min(n, static_cast<int>(students.size())); ++i) {
        cout << students[i].name << ". Середній рейтинг: "
            << fixed << setprecision(2) << students[i].getAverageRating() << "\n";
	}
}



void displayTopDiscount(vector<Product> products, int n, bool highest) {
    sort(products.begin(), products.end(), [highest](const Product& a, const Product& b) {
        return highest ? a.discount > b.discount : a.discount < b.discount;
    });
    cout << (highest ? "\n=== ТОП " : "\n=== НАЙБІЛЬШІ ") << n << " ЗНИЖКИ ===\n";
    for (int i = 0; i < min(n, static_cast<int>(products.size())); ++i) {
        cout << products[i].name << ". Знижка: "
            << fixed << setprecision(2) << products[i].discount << "%\n";
    }
}



void avaragePriceByCategory(const vector<Product>& products) {
    cout << "\n=== СЕРЕДНЯ ВАРТІСТЬ ТОВАРІВ ПО КАТЕГОРІЯХ ===\n";
	unordered_set <string> categories;
    for (const auto& p : products) {
        categories.insert(p.category);
    }

    for (const auto& category : categories) {
        double sum = 0.0;
        int count = 0;
        for (const auto& p : products) {
            if (p.category == category) {
                sum += p.price;
                ++count;
            }
        }
        double avg = (count > 0) ? (sum / count) : 0.0;
        cout << "Категорія: " << category << ". Середня ціна: "
            << fixed << setprecision(2) << avg << " грн\n";
    }
}

int main() {

	vector<Product> products = readCSV("C:\\Users\\Home\\source\\Проєкти С++\\Lab62\\Products.csv");
    if (products.empty()) {
        cout << "Помилка: файл не знайдено\n";
        return 1;
	}
	displayAverageRating(products);
	displayTopRating(products, 5, true);
	displayTopRating(products, 5, false);
	displayTopDiscount(products, 3, true);
	avaragePriceByCategory(products);

    

    return 0;
}
