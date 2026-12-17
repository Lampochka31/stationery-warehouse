#define NOMINMAX
#include <iostream>
#include <string>
#include <limits>
#include <fstream>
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

// Максимальное количество товаров
const int MAX_PRODUCTS = 100;

// Массив товаров
Product products[MAX_PRODUCTS];
int productCount = 0;

// Поиск товара по ID
int findProduct(int id) {
    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Сохранение товаров в текстовый файл
void saveProducts() {
    ofstream file("C:\Users\elisa\Projects");

    if (!file.is_open()) {
        cout << "\nОшибка открытия файла для сохранения!\n";
        return;
    }

    for (int i = 0; i < productCount; i++) {
        file << products[i].id << endl;
        file << products[i].name << endl;
        file << products[i].category << endl;
        file << products[i].price << endl;
        file << products[i].quantity << endl;
    }

    file.close();
}

// Загрузка товаров из текстового файла
void loadProducts() {
    ifstream file("C:\Users\elisa\Projects");

    if (!file.is_open()) {
        return;
    }

    productCount = 0;

    Product loadedProduct;

    while (productCount < MAX_PRODUCTS &&
        file >> loadedProduct.id) {

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(file, loadedProduct.name) ||
            !getline(file, loadedProduct.category)) {
            break;
        }

        if (!(file >> loadedProduct.price >>
            loadedProduct.quantity)) {
            break;
        }

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        if (loadedProduct.name.empty() ||
            loadedProduct.category.empty() ||
            loadedProduct.price <= 0 ||
            loadedProduct.quantity < 0 ||
            findProduct(loadedProduct.id) != -1) {
            break;
        }

        products[productCount] = loadedProduct;
        productCount++;
    }

    file.close();
}

// Показать все товары
void showProducts() {
    if (productCount == 0) {
        cout << "\nСклад пуст!\n";
        return;
    }

    cout << "\n========== СПИСОК ТОВАРОВ ==========\n";

    for (int i = 0; i < productCount; i++) {
        cout << "\nID: " << products[i].id;
        cout << "\nНазвание: " << products[i].name;
        cout << "\nКатегория: " << products[i].category;
        cout << "\nЦена: " << products[i].price;
        cout << "\nКоличество: " << products[i].quantity;
        cout << "\n------------------------------------\n";
    }
}

// Добавить новый товар
void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        cout << "\nСклад заполнен! Нельзя добавить больше товаров.\n";
        return;
    }

    Product newProduct;

    cout << "\nВведите ID товара: ";
    cin >> newProduct.id;

    if (cin.fail()) {
        cout << "\nОшибка ввода!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (findProduct(newProduct.id) != -1) {
        cout << "\nТовар с таким ID уже существует!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Введите название товара: ";
    getline(cin, newProduct.name);

    cout << "Введите категорию: ";
    getline(cin, newProduct.category);

    cout << "Введите цену: ";
    cin >> newProduct.price;

    cout << "Введите количество: ";
    cin >> newProduct.quantity;

    if (cin.fail() ||
        newProduct.name.empty() ||
        newProduct.category.empty() ||
        newProduct.price <= 0 ||
        newProduct.quantity < 0) {

        cout << "\nНекорректные данные!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    products[productCount] = newProduct;
    productCount++;

    saveProducts();

    cout << "\nТовар успешно добавлен!\n";
}

// Изменить информацию о товаре
void editProduct() {
    int id;

    cout << "\nВведите ID товара для изменения: ";
    cin >> id;

    if (cin.fail()) {
        cout << "\nОшибка ввода!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = findProduct(id);

    if (index == -1) {
        cout << "\nТовар не найден!\n";
        return;
    }

    string newName;
    string newCategory;
    double newPrice;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Введите новое название: ";
    getline(cin, newName);

    cout << "Введите новую категорию: ";
    getline(cin, newCategory);

    cout << "Введите новую цену: ";
    cin >> newPrice;

    if (cin.fail() ||
        newName.empty() ||
        newCategory.empty() ||
        newPrice <= 0) {

        cout << "\nНекорректные данные!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    products[index].name = newName;
    products[index].category = newCategory;
    products[index].price = newPrice;

    saveProducts();

    cout << "\nИнформация о товаре изменена!\n";
}

// Удалить товар
void deleteProduct() {
    int id;

    cout << "\nВведите ID товара для удаления: ";
    cin >> id;

    if (cin.fail()) {
        cout << "\nОшибка ввода!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = findProduct(id);

    if (index == -1) {
        cout << "\nТовар не найден!\n";
        return;
    }

    for (int i = index; i < productCount - 1; i++) {
        products[i] = products[i + 1];
    }

    productCount--;

    saveProducts();

    cout << "\nТовар успешно удалён!\n";
}

// Забрать некоторое количество товара
void takeProduct() {
    int id;
    int amount;

    cout << "\nВведите ID товара: ";
    cin >> id;

    if (cin.fail()) {
        cout << "\nОшибка ввода!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = findProduct(id);

    if (index == -1) {
        cout << "\nТовар не найден!\n";
        return;
    }

    cout << "Введите количество товара, которое нужно забрать: ";
    cin >> amount;

    if (cin.fail() || amount <= 0) {
        cout << "\nНекорректное количество!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (amount > products[index].quantity) {
        cout << "\nНа складе недостаточно товара!\n";
        return;
    }

    products[index].quantity -= amount;

    saveProducts();

    cout << "\nТовар успешно забран!\n";
    cout << "Остаток на складе: "
        << products[index].quantity << endl;
}

// Пополнить количество товара
void replenishProduct() {
    int id;
    int amount;

    cout << "\nВведите ID товара: ";
    cin >> id;

    if (cin.fail()) {
        cout << "\nОшибка ввода!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int index = findProduct(id);

    if (index == -1) {
        cout << "\nТовар не найден!\n";
        return;
    }

    cout << "Введите количество для пополнения: ";
    cin >> amount;

    if (cin.fail() || amount <= 0 ||
        products[index].quantity > numeric_limits<int>::max() - amount) {

        cout << "\nНекорректное количество!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    products[index].quantity += amount;

    saveProducts();

    cout << "\nКоличество товара успешно увеличено!\n";
    cout << "Новое количество: "
        << products[index].quantity << endl;
}

// Главное меню
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Автоматическая загрузка товаров при запуске
    loadProducts();

    int choice;

    do {
        cout << "       СКЛАД КАНЦЕЛЯРСКИХ ТОВАРОВ\n";
        cout << "========================================\n";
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
            cout << "\nОшибка! Введите число\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1:
            showProducts();
            break;

        case 2:
            addProduct();
            break;

        case 3:
            editProduct();
            break;

        case 4:
            deleteProduct();
            break;

        case 5:
            takeProduct();
            break;

        case 6:
            replenishProduct();
            break;

        case 0:
            cout << "\nПрограмма завершена\n";
            break;

        default:
            cout << "\nНеверный пункт меню! Попробуйте снова\n";
        }

    } while (choice != 0);

    return 0;
}
