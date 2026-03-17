#ifndef DATABASE_H
#define DATABASE_H

#include "models.h"
#include <string>
#include <vector>
#include <map>

using namespace std;

class Database {
private:
//что нужно будет хранить в бд
    vector<User> users;
    vector<Location> locations;
    vector<Event> events;
    vector<Incident> incidents;
    vector<Log> logs;
    
public:
    Database();
    //операции с пользователями: геттеры; добавление, обновление и удаление информации
    //операции с локациями: геттеры; добавление, обновление и удаление информации   
    //операции с мероприятиями: геттеры; добавление, обновление и удаление информации; регистрация и отмена ее для пользователя    
    //операции с инцидентами: геттеры; добавление, обновление и удаление информации; методы что то про назначение сотрудника на инцидент     
    //операции с логами: геттеры; добавление    
    //какие то остальные методы
};

#endif
