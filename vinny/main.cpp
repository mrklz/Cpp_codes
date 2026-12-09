#include <iostream>
#include <windows.h>
#include "autosalon.h"
using namespace std;
int main(){
    SetConsoleOutputCP(CP_UTF8);
    // один автосалон хранит оба списка
    Autosalon autosalon;
    if(!autosalon.loadManagersFromFile("managers.txt")){
        cout << "ошибка при загрузке менеджеров\n";
        return 1;
    }
    if(!autosalon.loadSalesFromFile("sales.txt")){
        cout << "ошибка при загрузке продаж\n";
        return 1;
    }
    int item = -1;
    while(item != 0){
        cout << "меню\n";
        cout << "1. печать менеджеров\n";
        cout << "2. печать продаж\n";
        cout << "3. подсчет продаж по месяцам\n";
        cout << "0. выход\n";
        // выходим из меню, если число не прочиталось
        if(!(cin >> item)){
            break;
        }
        switch(item){
            case 1:
                autosalon.printManagers();
                break;
            case 2:
                autosalon.printSales();
                break;
            case 3:
                if(autosalon.countSalesByManagerInMonth("sales_by_manager.txt")){
                    cout << "результаты сохранены в sales_by_manager.txt\n";
                }else{
                    cout << "ошибка при сохранении отчета\n";
                }
                break;
            case 0:
                cout << "bye\n";
                break;
            default:
                cout << "неверный выбор\n";
        }
    }
    return 0;
}
