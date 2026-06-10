#include <iostream>
#include <list>
#include <string>         // текстові поля книжки
#include <unordered_set>  // індекс унікальних ISBN

struct  Order
{
	int TableNumber;
	std::string Dishes;
	std::string Status;

	Order(int tableNumber, const std::string &dishes, const std::string &status): 
		TableNumber(tableNumber), 
		Dishes(dishes), 
		Status(status) {
	}
};



class OrderBook
{
public:
	bool AddOrder(const Order &order)
	{
		auto inserted = Dishes.insert(order.Dishes);
		if (!inserted.second) {
			return false;
		}
		Orders.push_back(order);
		return true;
	}
	bool RemoveOrder(int tableNumber)
	{
		for (auto it = Orders.begin(); it != Orders.end(); ++it) {
			if (it->TableNumber == tableNumber) {
				Dishes.erase(it->Dishes);  // підтримка індексу унікальності
				Orders.erase(it);             // видаляємо сам запис
				return true;
			}
		}
		return false; 
	}

private:
	std::list<Order> Orders;
	std::unordered_set<std::string> Dishes;
};



int main()
{
	OrderBook orderBook;
	if (orderBook.AddOrder(Order(1, "Soup", "New"))) {
		std::cout << "Order added successfully." << std::endl;
	} else {
		std::cout << "Failed to add order." << std::endl;
	}


	if (orderBook.AddOrder(Order(2, "Soup", "New"))) {
		std::cout << "Order added successfully." << std::endl;
	}
	else {
		std::cout << "Failed to add order." << std::endl;
	}


	if (orderBook.AddOrder(Order(2, "Borsch", "New"))) {
		std::cout << "Order added successfully." << std::endl;
	} else {
		std::cout << "Failed to add order." << std::endl;
	}


	if (orderBook.RemoveOrder(1)) {
		std::cout << "Order removed successfully." << std::endl;
	} else {
		std::cout << "Failed to remove order." << std::endl;
	}

}

