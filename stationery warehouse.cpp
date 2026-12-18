#include <iostream>
#include <string>
#include <list>
#include <windows.h>

using namespace std;

// Структура товара
struct Product {
    int id;
    string name;
    string category;
    double price;
    int quantity;
};

// Шаблонный класс склада
template <typename T>
class Warehouse {
private:
    list<T> products;

public:

    // Добавление товара
    void addProduct() {
        T p;

        cout << "Введите ID: ";
        cin >> p.id;

        if (findProduct(p.id) != products.end()) {
            cout << "Товар с таким ID уже существует!\n";
            return;
        }

        cin.ignore();

        cout << "Название: ";
        getline(cin, p.name);

        cout << "Категория: ";
        getline(cin, p.category);

        cout << "Цена: ";
        cin >> p.price;

        cout << "Количество: ";
        cin >> p.quantity;

        if (cin.fail() || p.name.empty() ||
            p.category.empty() || p.price <= 0 ||
            p.quantity < 0) {
            cout << "Некорректные данные!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        products.push_back(p);

        cout << "Товар добавлен!\n";
    }

    // Поиск товара
    typename list<T>::iterator findProduct(int id) {
        for (auto it = products.begin(); it != products.end(); ++it) {
            if (it->id == id) {
                return it;
            }
        }
        return products.end();
    }

    // Просмотр товаров
    void showProducts() {
        if (products.empty()) {
            cout << "\nСклад пуст!\n";
            return;
        }

        for (const auto& p : products) {
            cout << "\nID: " << p.id;
            cout << "\nНазвание: " << p.name;
            cout << "\nКатегория: " << p.category;
            cout << "\nЦена: " << p.price;
            cout << "\nКоличество: " << p.quantity;
            cout << "\n-------------------------\n";
        }
    }

    // Изменение товара
    void editProduct() {
        int id;

        cout << "Введите ID товара: ";
        cin >> id;

        auto it = findProduct(id);

        if (it == products.end()) {
            cout << "Товар не найден!\n";
            return;
        }

        cin.ignore();

        cout << "Новое название: ";
        getline(cin, it->name);

        cout << "Новая категория: ";
        getline(cin, it->category);

        cout << "Новая цена: ";
        cin >> it->price;

        if (cin.fail() || it->name.empty() ||
            it->category.empty() || it->price <= 0) {
            cout << "Некорректные данные!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        cout << "Информация изменена!\n";
    }

    // Удаление товара
    void deleteProduct() {
        int id;

        cout << "Введите ID товара: ";
        cin >> id;

        auto it = findProduct(id);

        if (it == products.end()) {
            cout << "Товар не найден!\n";
            return;
        }

        products.erase(it);

        cout << "Товар удалён!\n";
    }

    // Выдача товара
    void takeProduct() {
        int id, amount;

        cout << "Введите ID товара: ";
        cin >> id;

        auto it = findProduct(id);

        if (it == products.end()) {
            cout << "Товар не найден!\n";
            return;
        }

        cout << "Сколько товара забрать: ";
        cin >> amount;

        if (cin.fail() || amount <= 0) {
            cout << "Некорректное количество!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        if (amount > it->quantity) {
            cout << "Недостаточно товара на складе!\n";
            return;
        }

        it->quantity -= amount;

        cout << "Товар выдан! Остаток: "
            << it->quantity << endl;
    }

    // Пополнение товара
    void replenishProduct() {
        int id, amount;

        cout << "Введите ID товара: ";
        cin >> id;

        auto it = findProduct(id);

        if (it == products.end()) {
            cout << "Товар не найден!\n";
            return;
        }

        cout << "Сколько товара добавить: ";
        cin >> amount;

        if (cin.fail() || amount <= 0 ||
            it->quantity > 2147483647 - amount) {
            cout << "Некорректное количество!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        it->quantity += amount;

        cout << "Количество увеличено! Теперь на складе: "
            << it->quantity << endl;
    }
};

// Главное меню
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Warehouse<Product> warehouse;

    int choice;

    do {
        cout << "     СКЛАД КАНЦЕЛЯРСКИХ ТОВАРОВ\n";
        cout << "====================================\n";
        cout << "1. Показать все товары\n";
        cout << "2. Добавить новый товар\n";
        cout << "3. Изменить информацию о товаре\n";
        cout << "4. Удалить товар\n";
        cout << "5. Забрать некоторое количество товара\n";
        cout << "6. Пополнить количество товара\n";
        cout << "0. Выход\n";
        cout << ">>>\n";
        cout << "Выберите действие: ";

        cin >> choice;

        if (cin.fail()) {
            cout << "Введите число!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
        case 1:
            warehouse.showProducts();
            break;

        case 2:
            warehouse.addProduct();
            break;

        case 3:
            warehouse.editProduct();
            break;

        case 4:
            warehouse.deleteProduct();
            break;

        case 5:
            warehouse.takeProduct();
            break;

        case 6:
            warehouse.replenishProduct();
            break;

        case 0:
            cout << "Программа завершена!\n";
            break;

        default:
            cout << "Неверный пункт меню!\n";
        }

    } while (choice != 0);

    return 0;
}
