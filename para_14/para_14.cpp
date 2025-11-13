#include <iostream>
#include <typeinfo>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <Windows.h>

using namespace std;

//task1
class Task1 {
public:
    void test() {
        string input;
        cout << "Введіть вік: ";
        cin >> input;

        try {
            int age = stoi(input);

            if (age < 1 || age > 120) {
                throw range_error("Вік не в цьому діапазоні (1–120)");
            }

            cout << "Ваш вік: " << age << endl;
        }
        catch (const invalid_argument&) {
            cout << "Error: введене значення не є числом" << endl;
        }
        catch (const out_of_range&) {
            cout << "Error: введене число занадто велике або занадто мале" << endl;
        }
        catch (const range_error& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
};

//task2
class Task2 {
public:
    void test() {
        string input;
        cout << "Введіть температуру: ";
        cin >> input;

        try {
            double value = stod(input);

            if (value <= 0) {
                throw domain_error("Температура повинна бути позитивною для логарифмічної моделі");
            }

            double result = log(value) + sqrt(value);
            cout << "Результат моделювання: " << result << endl;
        }
        catch (const invalid_argument&) {
            cout << "Error: неправильний ввід, неможливо перетворити на число" << endl;
        }
        catch (const domain_error& e) {
            cout << "Математична помилка: " << e.what() << endl;
        }
    }
};

//task3
class Task3 {
public:
    void test() {
        string input;
        cout << "Введіть суму: ";
        cin >> input;

        try {
            double sum = stod(input);
            long long kop = static_cast<long long>(sum * 100);

            int quantity = 1000000;
            long long maxValue = 9000000000000000000;

            if (kop > maxValue / quantity)
                throw overflow_error("Переповнення під час обчислення");

            long long total = kop * quantity;

            double discount = 0.0000007;
            double finalValue = total * discount;

            if (fabs(finalValue) < 1e-8)
                throw underflow_error("Значення занадто мале");

            cout << "Загальна сума після знижки: " << finalValue / 100 << " грн" << endl;
        }
        catch (const invalid_argument&) {
            cout << "Error: неправильний формат числа" << endl;
        }
        catch (const overflow_error& e) {
            cout << "Переповнення error: " << e.what() << endl;
        }
        catch (const underflow_error& e) {
            cout << "Втеча error: " << e.what() << endl;
        }
    }
};

//task4
class Task4 {
public:
    void test() {
        try {
            cout << "Введіть розмір зображення в мегапікселях: ";
            double megapixels;
            cin >> megapixels;

            cout << "Введіть кількість буферів фільтра: ";
            int buffers;
            cin >> buffers;

            if (megapixels <= 0 || buffers <= 0)
                throw invalid_argument("Значення повинні бути додатними");

            long long totalPixels = static_cast<long long>(megapixels * 1'000'000);
            cout << "Розподіл пам'яті для " << totalPixels << " пікселів..." << endl;

            vector<vector<double>> filterBuffers;
            for (int i = 0; i < buffers; ++i) {
                filterBuffers.push_back(vector<double>(totalPixels));
            }

            cout << "Всі буфери успішно виділені!" << endl;
        }
        catch (const bad_alloc&) {
            cout << "Error: Недостатньо пам'яті для завантаження зображення та фільтрів!" << endl;
        }
        catch (const invalid_argument& e) {
            cout << "Input error: " << e.what() << endl;
        }
    }
};

//task5
class Figure {
public:
    virtual void draw() {
        cout << "Малювання основи фігури" << endl;
    }
    virtual ~Figure() {}
};

class Circle : public Figure {
public:
    void draw() override {
        cout << "Малювання кола" << endl;
    }
    void radiusInfo() {
        cout << "Радіус = 5" << endl;
    }
};

class Rectangle : public Figure {
public:
    void draw() override {
        cout << "Малювання прямокутника" << endl;
    }
};

//class Task5 {
//public:
//    void test() {
//        try {
//            Rectangle rect;
//            Figure& ref = rect;
//
//            cout << "Спроба перетворити фігуру на коло..." << endl;
//
//            Circle& c = dynamic_cast<Circle&>(ref);
//
//            c.radiusInfo();
//        }
//        catch (const bad_cast& e) {
//            cout << "Type cast error: " << e.what() << endl;
//        }
//    }
//};

//task6
class Task6 {
public:
    void test() {
        string path;
        cout << "Введіть шлях до файлу конфігурації: ";
        cin >> path;

        try {
            ifstream file(path);
            if (!file.is_open()) {
                throw runtime_error("Неможливо відкрити файл конфігурації (відсутній або доступ заборонено)");
            }

            string timeoutStr, portStr, limitStr;
            if (!(file >> timeoutStr >> portStr >> limitStr)) {
                throw runtime_error("Конфігураційний файл неповний або пошкоджений");
            }

            int timeout = stoi(timeoutStr);
            int port = stoi(portStr);
            double limit = stod(limitStr);

            cout << "Конфігурація завантажена успішно:" << endl;
            cout << "Тайм-аут: " << timeout << endl;
            cout << "Порт: " << port << endl;
            cout << "Ліміт: " << limit << endl;
        }
        catch (const runtime_error& e) {
            cout << "Runtime error: " << e.what() << endl;
        }
        catch (const invalid_argument&) {
            cout << "Format error: Неможливо конвертувати одне з полів" << endl;
        }
    }
};

//task7
class OrderItem {
public:
    string name;
    double price;
    int quantity;

    OrderItem(string n, double p, int q) : name(n), price(p), quantity(q) {}
    double total() const { return price * quantity; }
};

class Task7 {
    vector<OrderItem> items;
    bool created = false;
    bool paid = false;
    double totalAmount = 0.0;

public:
    void create() {
        created = true;
        cout << "Замовлення створено" << endl;
    }

    void addItem(const OrderItem& item) {
        if (!created)
            throw logic_error("Неможливо додати товар до створення замовлення");

        if (item.quantity < 0)
            throw logic_error("Кількість товару не може бути від'ємною");

        items.push_back(item);
        totalAmount += item.total();
    }

    void pay(double amount) {
        if (!created)
            throw logic_error("Замовлення необхідно створити до оплати");

        if (amount != totalAmount)
            throw logic_error("Сума платежу не відповідає загальній сумі замовлення");

        paid = true;
        cout << "Замовлення оплачено успішно" << endl;
    }

    void validate() const {
        if (paid && !created)
            throw logic_error("Замовлення не може бути оплачене до його створення");

        double sum = 0;
        for (const auto& i : items) {
            if (i.quantity < 0)
                throw logic_error("Від'ємна кількість у списку товарів");
            sum += i.total();
        }

        if (abs(sum - totalAmount) > 1e-6)
            throw logic_error("Загальна невідповідність суми в замовленні");
    }
};

//task8
class Task8 {
public:
    void test() {
        vector<string> items = { "Яблуко", "Банан", "Апельсин", "Манго" };
        string input;

        cout << "Введіть індекс предмета (0–" << items.size() - 1 << "): ";
        cin >> input;

        try {
            size_t pos;
            int index = stoi(input, &pos);

            if (pos != input.size())
                throw invalid_argument("Вхідні дані містять нечислові символи");

            if (index < 0 || index >= static_cast<int>(items.size()))
                throw out_of_range("Індекс виходить за межі діапазону");

            cout << "Ви обрали: " << items.at(index) << endl;
        }
        catch (const invalid_argument& e) {
            cerr << "Invalid input: " << e.what() << endl;
        }
        catch (const out_of_range& e) {
            cerr << "Out of range: " << e.what() << endl;
        }

    }
};

//test9
class Task9 {
public:
bool parseBool(const string& value) {
    if (value == "true" || value == "1" || value == "yes")
        return true;
    else if (value == "false" || value == "0" || value == "no")
        return false;
    else
        throw invalid_argument("Недійсний bool рядок: " + value);
}
void test() {
    try {
        string isAdminStr, readOnlyStr;
        cout << "Введіть isAdmin (true/false, 1/0, yes/no): ";
        cin >> isAdminStr;
        cout << "Введіть readOnly (true/false, 1/0, yes/no): ";
        cin >> readOnlyStr;

        bool isAdmin = parseBool(isAdminStr);
        bool readOnly = parseBool(readOnlyStr);

        if (isAdmin && readOnly)
            throw runtime_error("Конфлікт конфігурації: режим адміністратора не може бути тільки для читання");

        cout << "Конфігурація прийнята " << (isAdmin ? "Права адміністратора увімкнено" : "Стандартний режим користувача") << endl;
    }
    catch (const invalid_argument& e) {
        cerr << "Format error: " << e.what() << endl;
    }
    catch (const runtime_error& e) {
        cerr << "Runtime error: " << e.what() << endl;
    }
}
};

//task10
class Task10 {
public:
    static double convertToMeters(const string& input) {
        stringstream ss(input);
        double value;
        string unit;

        if (!(ss >> value))
            throw invalid_argument("Недійсне числове значення");

        if (!(ss >> unit))
            throw logic_error("Відсутній блок");

        double result;
        if (unit == "m")
            result = value;
        else if (unit == "cm")
            result = value / 100.0;
        else if (unit == "mm")
            result = value / 1000.0;
        else if (unit == "km")
            result = value * 1000.0;
        else if (unit == "inch" || unit == "inches")
            result = value * 0.0254;
        else
            throw logic_error("Невідома одиниця виміру: " + unit);

        if (result > 1e6)
            throw overflow_error("Вимірювання занадто велике, щоб бути реалістичним");
        if (result < 1e-9)
            throw underflow_error("Вимірювання занадто мале, щоб бути значущим");

        return result;
    }

    void test() {
        try {
            string input;
            cout << "Введіть вимірювання (наприклад, '12,7 см' або '5 м'): ";
            getline(cin, input);

            double meters = Task10::convertToMeters(input);
            cout << "Перетворене значення: " << meters << " m" << endl;
        }   
        catch (const invalid_argument& e) {
            cerr << "Format error: " << e.what() << endl;
        }
        catch (const logic_error& e) {
            cerr << "Logic error: " << e.what() << endl;
        }
        catch (const overflow_error& e) {
            cerr << "Overflow error: " << e.what() << endl;
        }
        catch (const underflow_error& e) {
            cerr << "Underflow error: " << e.what() << endl;
        }
    }
};

int main()
{
    SetConsoleOutputCP(1251);

    cout << "Task 1" << endl;
    Task1 t1;
    t1.test();

    cout << "Task 2" << endl;
    Task2 t2;
    t2.test();

    cout << "Task 3" << endl;
    Task3 t3;
    t3.test();

    cout << "Task 4" << endl;
    Task4 t4;
    t4.test();

    cout << "Task 5" << endl;
    cout << "Видає помилку в 174 та 175, через що код не компілюється. Буду радий якщо поясните як його пофіксити" << endl;
    /*Task5 t5;
    t5.test();*/

    cout << "Task 6" << endl;
    Task6 t6;
    t6.test();

    cout << "Task 7" << endl;
    try {
        Task7 order;
        order.create();
        order.addItem({ "Телефон", 500.0, 2 });
        order.addItem({ "Кейс", 25.0, 1 });
        order.validate();
        order.pay(1050.0);
    }
    catch (const logic_error& e) {
        cerr << "Logic error: " << e.what() << endl;
    }

    cout << "Task 8" << endl;
    Task8 t8;
    t8.test();

    cout << "Task 9" << endl;
    Task9 t9;
    t9.test();

    cout << "Task 10" << endl;
    Task10 t10;
    t10.test();


}

