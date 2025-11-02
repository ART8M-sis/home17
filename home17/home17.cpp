// home17.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
#include <Windows.h>

using namespace std;

// Клас Людина
class Person {
private:
    string fullName;
    int age;

public:
    Person() : fullName(""), age(0) {}

    Person(const string& name, int personAge) : fullName(name), age(personAge) {}

    Person(const Person& other) : fullName(other.fullName), age(other.age) {}

    ~Person() {}

    Person& operator=(const Person& other) {
        if (this != &other) {
            fullName = other.fullName;
            age = other.age;
        }
        return *this;
    }

    const string& getFullName() const { return fullName; }
    int getAge() const { return age; }

    void setFullName(const string& name) { fullName = name; }
    void setAge(int personAge) { age = personAge; }

    void display() const {
        cout << "Ім'я: " << fullName << ", Вік: " << age;
    }
};

// Клас Квартира
class Apartment {
private:
    Person* residents;
    int residentCount;
    int apartmentNumber;
    double area;

public:
    Apartment() : residents(nullptr), residentCount(0), apartmentNumber(0), area(0.0) {}

    Apartment(int number, double aptArea) : residents(nullptr), residentCount(0), apartmentNumber(number), area(aptArea) {}

    Apartment(const Apartment& other) : residentCount(other.residentCount),
        apartmentNumber(other.apartmentNumber),
        area(other.area) {
        if (other.residentCount > 0 && other.residents) {
            residents = new Person[other.residentCount];
            for (int i = 0; i < other.residentCount; i++) {
                residents[i] = other.residents[i];
            }
        }
        else {
            residents = nullptr;
        }
    }

    ~Apartment() {
        delete[] residents;
    }

    Apartment& operator=(const Apartment& other) {
        if (this != &other) {
            delete[] residents;

            residentCount = other.residentCount;
            apartmentNumber = other.apartmentNumber;
            area = other.area;

            if (other.residentCount > 0 && other.residents) {
                residents = new Person[other.residentCount];
                for (int i = 0; i < other.residentCount; i++) {
                    residents[i] = other.residents[i];
                }
            }
            else {
                residents = nullptr;
            }
        }
        return *this;
    }

    void addResident(const Person& person) {
        Person* newResidents = new Person[residentCount + 1];

        for (int i = 0; i < residentCount; i++) {
            newResidents[i] = residents[i];
        }

        newResidents[residentCount] = person;

        delete[] residents;
        residents = newResidents;
        residentCount++;
    }

    void removeResident(int index) {
        if (index < 0 || index >= residentCount) {
            cout << "Невірний індекс!" << endl;
            return;
        }

        if (residentCount == 1) {
            delete[] residents;
            residents = nullptr;
            residentCount = 0;
            return;
        }

        Person* newResidents = new Person[residentCount - 1];

        for (int i = 0, j = 0; i < residentCount; i++) {
            if (i != index) {
                newResidents[j++] = residents[i];
            }
        }

        delete[] residents;
        residents = newResidents;
        residentCount--;
    }

    int getApartmentNumber() const { return apartmentNumber; }
    double getArea() const { return area; }
    int getResidentCount() const { return residentCount; }
    const Person* getResidents() const { return residents; }

    void setApartmentNumber(int number) { apartmentNumber = number; }
    void setArea(double aptArea) { area = aptArea; }

    void display() const {
        cout << "Квартира #" << apartmentNumber << ", Площа: " << area << " м²" << endl;
        cout << "Мешканці (" << residentCount << " чол.):" << endl;

        for (int i = 0; i < residentCount; i++) {
            cout << "  " << i + 1 << ". ";
            residents[i].display();
            cout << endl;
        }
    }
};

// Клас Дім
class House {
private:
    Apartment* apartments;
    int apartmentCount;
    string address;
    int floors;

public:
    House() : apartments(nullptr), apartmentCount(0), address(""), floors(0) {}

    House(const string& addr, int floorCount) : apartments(nullptr), apartmentCount(0), address(addr), floors(floorCount) {}

    House(const House& other) : apartmentCount(other.apartmentCount),
        address(other.address),
        floors(other.floors) {
        if (other.apartmentCount > 0 && other.apartments) {
            apartments = new Apartment[other.apartmentCount];
            for (int i = 0; i < other.apartmentCount; i++) {
                apartments[i] = other.apartments[i];
            }
        }
        else {
            apartments = nullptr;
        }
    }

    ~House() {
        delete[] apartments;
    }

    House& operator=(const House& other) {
        if (this != &other) {
            delete[] apartments;

            apartmentCount = other.apartmentCount;
            address = other.address;
            floors = other.floors;

            if (other.apartmentCount > 0 && other.apartments) {
                apartments = new Apartment[other.apartmentCount];
                for (int i = 0; i < other.apartmentCount; i++) {
                    apartments[i] = other.apartments[i];
                }
            }
            else {
                apartments = nullptr;
            }
        }
        return *this;
    }

    void addApartment(const Apartment& apartment) {
        Apartment* newApartments = new Apartment[apartmentCount + 1];

        for (int i = 0; i < apartmentCount; i++) {
            newApartments[i] = apartments[i];
        }

        newApartments[apartmentCount] = apartment;

        delete[] apartments;
        apartments = newApartments;
        apartmentCount++;
    }

    Apartment* findApartment(int number) {
        for (int i = 0; i < apartmentCount; i++) {
            if (apartments[i].getApartmentNumber() == number) {
                return &apartments[i];
            }
        }
        return nullptr;
    }

    const string& getAddress() const { return address; }
    int getFloors() const { return floors; }
    int getApartmentCount() const { return apartmentCount; }
    const Apartment* getApartments() const { return apartments; }

    void setAddress(const string& addr) { address = addr; }
    void setFloors(int floorCount) { floors = floorCount; }

    void display() const {
        cout << "БУДИНОК" << endl;
        cout << "Адреса: " << address << endl;
        cout << "Поверхи: " << floors << endl;
        cout << "Квартири: " << apartmentCount << endl;
        cout << endl;

        for (int i = 0; i < apartmentCount; i++) {
            apartments[i].display();
            cout << endl;
        }
    }

    void displayStatistics() const {
        cout << "БУДИНОК ЗВІТ" << endl;
        cout << "Адреса: " << address << endl;
        cout << "Загальна кількість квартир: " << apartmentCount << endl;

        int totalResidents = 0;
        for (int i = 0; i < apartmentCount-1; i++) {
            totalResidents += apartments[i].getResidentCount();
        }

        cout << "Загальна кількість мешканців: " << totalResidents << endl;
    }
};


int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);


    Apartment original(101, 65.5);
    original.addResident(Person("Іваненко Петро", 35));
    original.addResident(Person("Іваненко Марія", 32));

    cout << "Оригінальна квартира:" << endl;
    original.display();

    Apartment copy = original;

    cout << "Копія квартири:" << endl;
    copy.display();

    copy.setApartmentNumber(102);
    copy.removeResident(0);

    cout << "Оригінальна квартира після змін копії:" << endl;
    original.display();

    cout << "Змінена копія:" << endl;
    copy.display();


    House house("вул. Центральна, 10", 5);

    Apartment apt1(1, 45.0);
    apt1.addResident(Person("Петренко Олександр", 40));
    apt1.addResident(Person("Петренко Ірина", 38));
    apt1.addResident(Person("Петренко Андрій", 12));

    Apartment apt2(2, 60.5);
    apt2.addResident(Person("Сидоренко Михайло", 55));
    apt2.addResident(Person("Сидоренко Наталія", 52));

    Apartment apt3(3, 35.0);
    apt3.addResident(Person("Коваленко Дмитро", 28));

    house.addApartment(apt1);
    house.addApartment(apt2);
    house.addApartment(apt3);

    cout << endl;

    house.display();

    house.displayStatistics();


    Apartment* foundApartment = house.findApartment(2);
    if (foundApartment) {
        foundApartment->display();
    }
    else {
        cout << "Квартира не знайдена!" << endl;
    }
    if (foundApartment) {
        foundApartment->addResident(Person("Сидоренко Софія", 20));
        foundApartment->display();
    }
    house.displayStatistics();

}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
