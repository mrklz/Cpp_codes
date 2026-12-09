#include <string>
#include "autosalon.h"
#include <fstream>
#include <iostream>
using namespace std;

bool Autosalon::loadManagersFromFile(const string &filename){
    ifstream file(filename);
    if(!file.is_open()){
        return false;
    }

    //при повторной загрузке заменяем старый список
    managers.clear();
    int id;
    string name;
    while(file>>id>>name){
        managers.push_back(Manager(id, name));
    }
    return true;
}

bool Autosalon::loadSalesFromFile(const string &filename){
    ifstream file(filename);
    if(!file.is_open()){
        return false;
    }

    sales.clear();
    int d, m, y;
    char d1, d2;
    int managerId;
    string car;
    int price;

    while(file>>d>>d1>>m>>d2>>y>>managerId>>car>>price){
        Date dateSale(d, m, y);
        Sale saleSale(dateSale, managerId, car, price);
        sales.push_back(saleSale);
    }
    return true;
}

void Autosalon::printManagers(){
    for(const Manager &manager : managers){
        cout << manager.getId() << ' ' << manager.getName() << '\n';
    }
}

void Autosalon::printSales(){
    for(const Sale &sale : sales){
        Date date = sale.getDate();
        cout << date.getDay() << '.' << date.getMonth() << '.' << date.getYear()
             << ' ' << sale.getManager() << ' ' << sale.getCar()
             << ' ' << sale.getPrice() << '\n';
    }
}

bool Autosalon::countSalesByManagerInMonth(const string &filename){
    ofstream file(filename);
    if(!file.is_open()){
        return false;
    }
    if(sales.empty()){
        file.close();
        return !file.fail();
    }

    // берем год из первой продажи - по заданию год у всех один
    int year = sales[0].getDate().getYear();
    int monthSales[13] = {0}; // индекс массива - номер месяца
    for(const Sale &sale : sales){
        int month = sale.getDate().getMonth();
        if(month >= 1 && month <= 12){
            monthSales[month]++;
        }
    }

    //записываем только месяцы, в которых были продажи
    for(int month = 1; month <= 12; month++){
        if(monthSales[month] != 0){
            file << month << '.' << year << ' ' << monthSales[month] << '\n';
        }
    }
    // закрываем файл и проверяем, записался ли отчет
    file.close();
    return !file.fail();
}

string Autosalon::getManagerNameById(int managerId){
    for(const Manager &manager : managers){
        if(manager.getId() == managerId){
            return manager.getName();
        }
    }
    return "";
}
