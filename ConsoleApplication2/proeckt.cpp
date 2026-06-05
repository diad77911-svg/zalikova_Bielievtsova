#include "proeckt.h"
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Service {
    string name;       
    string direction; 
    double price;      
};

struct Visit {
    string clientSurname;
    string clientName;
    string clientPatronymic;
    string masterSurname;
    string masterName;
    string masterPatronymic;
    string serviceName;  
    string date;         
    double paidAmount;   
};

Service* services = nullptr;
int serviceCount = 0;

Visit* visits = nullptr;
int visitCount = 0;

//для послуг

void printService(const Service& s, int index) {
    cout << index + 1 << ". "
        << s.name << " | "
        << s.direction << " | "
        << s.price << " грн" << endl;
}

void printAllServices() {
    if (serviceCount == 0) {
        cout << "Список послуг порожній.\n";
        return;
    }
    cout << "\n===== СПИСОК ПОСЛУГ =====\n";
    for (int i = 0; i < serviceCount; i++) {
        printService(services[i], i);
    }
}

void addService() {
    Service s;
    cout << "Назва послуги: ";
    cin.ignore();
    getline(cin, s.name);
    cout << "Напрямок (перукарня/масаж/манікюр тощо): ";
    getline(cin, s.direction);
    cout << "Вартість: ";
    cin >> s.price;
    addItemBack(services, serviceCount, s);
    cout << "Послугу додано!\n";
}

void deleteService() {
    printAllServices();
    if (serviceCount == 0) return;
    cout << "Введіть номер послуги для видалення: ";
    int idx;
    cin >> idx;
    idx--;
    if (idx < 0 || idx >= serviceCount) {
        cout << "Невірний номер.\n";
        return;
    }
  
    for (int i = idx; i < serviceCount - 1; i++) {
        services[i] = services[i + 1];
    }
    serviceCount--;
    cout << "Послугу видалено!\n";
}

void editService() {
    printAllServices();
    if (serviceCount == 0) return;
    cout << "Введіть номер послуги для редагування: ";
    int idx;
    cin >> idx;
    idx--;
    if (idx < 0 || idx >= serviceCount) {
        cout << "Невірний номер.\n";
        return;
    }
    cin.ignore();
    cout << "Нова назва послуги: ";
    getline(cin, services[idx].name);
    cout << "Новий напрямок: ";
    getline(cin, services[idx].direction);
    cout << "Нова вартість: ";
    cin >> services[idx].price;
    cout << "Послугу оновлено!\n";
}

void searchServiceByName() {
    cin.ignore();
    cout << "Введіть назву послуги для пошуку: ";
    string key;
    getline(cin, key);
    bool found = false;
    cout << "\n===== РЕЗУЛЬТАТИ ПОШУКУ =====\n";
    for (int i = 0; i < serviceCount; i++) {
        if (services[i].name == key) {
            printService(services[i], i);
            found = true;
        }
    }
    if (!found) cout << "Послугу не знайдено.\n";
}

// для візитів

void printVisit(const Visit& v, int index) {
    cout << index + 1 << ". "
        << "Клієнт: " << v.clientSurname << " " << v.clientName << " " << v.clientPatronymic
        << " | Майстер: " << v.masterSurname << " " << v.masterName << " " << v.masterPatronymic
        << " | Послуга: " << v.serviceName
        << " | Дата: " << v.date
        << " | Сума: " << v.paidAmount << " грн" << endl;
}

void printAllVisits() {
    if (visitCount == 0) {
        cout << "Список візитів порожній.\n";
        return;
    }
    cout << "\n===== СПИСОК ВІЗИТІВ =====\n";
    for (int i = 0; i < visitCount; i++) {
        printVisit(visits[i], i);
    }
}

void registerVisit() {
    Visit v;
    cin.ignore();
    cout << "Прізвище клієнта: ";
    getline(cin, v.clientSurname);
    cout << "Ім'я клієнта: ";
    getline(cin, v.clientName);
    cout << "По батькові клієнта: ";
    getline(cin, v.clientPatronymic);
    cout << "Прізвище майстра: ";
    getline(cin, v.masterSurname);
    cout << "Ім'я майстра: ";
    getline(cin, v.masterName);
    cout << "По батькові майстра: ";
    getline(cin, v.masterPatronymic);
    cout << "Назва послуги: ";
    getline(cin, v.serviceName);
    cout << "Дата візиту (дд.мм.рррр): ";
    getline(cin, v.date);
    cout << "Оплачена сума: ";
    cin >> v.paidAmount;
    addItemBack(visits, visitCount, v);
    cout << "Візит зареєстровано!\n";
}

void calculateTotalIncome() {
    double total = 0;
    for (int i = 0; i < visitCount; i++) {
        total += visits[i].paidAmount;
    }
    cout << "\nЗагальний дохід салону: " << total << " грн\n";
}

// збереження/звантаження
void saveToFile() {
    ofstream file("salon_data.txt");
    if (!file.is_open()) {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    file << serviceCount << "\n";
    for (int i = 0; i < serviceCount; i++) {
        file << services[i].name << "\n"
            << services[i].direction << "\n"
            << services[i].price << "\n";
    }

    file << visitCount << "\n";
    for (int i = 0; i < visitCount; i++) {
        file << visits[i].clientSurname << "\n"
            << visits[i].clientName << "\n"
            << visits[i].clientPatronymic << "\n"
            << visits[i].masterSurname << "\n"
            << visits[i].masterName << "\n"
            << visits[i].masterPatronymic << "\n"
            << visits[i].serviceName << "\n"
            << visits[i].date << "\n"
            << visits[i].paidAmount << "\n";
    }

    file.close();
    cout << "Дані збережено у файл salon_data.txt\n";
}

void loadFromFile() {
    ifstream file("salon_data.txt");
    if (!file.is_open()) {
        cout << "Файл не знайдено. Починаємо з порожніми даними.\n";
        return;
    }

    file >> serviceCount;
    file.ignore();
    delete[] services;
    services = new Service[serviceCount];
    for (int i = 0; i < serviceCount; i++) {
        getline(file, services[i].name);
        getline(file, services[i].direction);
        file >> services[i].price;
        file.ignore();
    }

    file >> visitCount;
    file.ignore();
    delete[] visits;
    visits = new Visit[visitCount];
    for (int i = 0; i < visitCount; i++) {
        getline(file, visits[i].clientSurname);
        getline(file, visits[i].clientName);
        getline(file, visits[i].clientPatronymic);
        getline(file, visits[i].masterSurname);
        getline(file, visits[i].masterName);
        getline(file, visits[i].masterPatronymic);
        getline(file, visits[i].serviceName);
        getline(file, visits[i].date);
        file >> visits[i].paidAmount;
        file.ignore();
    }

    file.close();
    cout << "Дані завантажено з файлу.\n";
}

// меню

void servicesMenu() {
    int choice;
    do {
        cout << "\n===== МЕНЮ ПОСЛУГ =====\n";
        cout << "1. Переглянути всі послуги\n";
        cout << "2. Додати послугу\n";
        cout << "3. Видалити послугу\n";
        cout << "4. Редагувати послугу\n";
        cout << "5. Пошук послуги за назвою\n";
        cout << "0. Назад\n";
        cout << "Вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: printAllServices(); break;
        case 2: addService(); break;
        case 3: deleteService(); break;
        case 4: editService(); break;
        case 5: searchServiceByName(); break;
        case 0: break;
        default: cout << "Невірний вибір!\n";
        }
    } while (choice != 0);
}

void visitsMenu() {
    int choice;
    do {
        cout << "\n===== МЕНЮ ВІЗИТІВ =====\n";
        cout << "1. Переглянути всі візити\n";
        cout << "2. Зареєструвати візит\n";
        cout << "3. Підрахувати загальний дохід\n";
        cout << "0. Назад\n";
        cout << "Вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: printAllVisits(); break;
        case 2: registerVisit(); break;
        case 3: calculateTotalIncome(); break;
        case 0: break;
        default: cout << "Невірний вибір!\n";
        }
    } while (choice != 0);
}

int main() {
    loadFromFile();

    int choice;
    do {
        cout << "\n===== САЛОН КРАСИ =====\n";
        cout << "1. Послуги\n";
        cout << "2. Візити клієнтів\n";
        cout << "3. Зберегти дані\n";
        cout << "0. Вихід\n";
        cout << "Вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: servicesMenu(); break;
        case 2: visitsMenu(); break;
        case 3: saveToFile(); break;
        case 0:
            saveToFile();
            cout << "До побачення!\n";
            break;
        default: cout << "Невірний вибір!\n";
        }
    } while (choice != 0);

    delete[] services;
    delete[] visits;
    return 0;
}