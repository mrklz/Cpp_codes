#pragma once
#include <string>
#include "Models.h"
#include <vector>
using namespace std;
class Autosalon{
private:
    vector<Manager> managers;
    vector<Sale> sales;
public: // методы для загрузки данных, печати и записи отчета
    bool loadManagersFromFile(const string &filename);
    bool loadSalesFromFile(const string &filename);

    void printManagers();
    void printSales();

    bool countSalesByManagerInMonth(const string &filename);
    string getManagerNameById(int managerId);
};
