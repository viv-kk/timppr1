#include "business.h"
#include <iostream>
#include <limits>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

User* currentUser = nullptr;
bool isAuthenticated = false;

void clearScreen() {
    cout << "\n\n";
}

void printHeader() {
    cout << "\n";
    cout << "Система безопасности внешних и внутренних массовых мероприятий\n";
}

void printUserInfo() {
    if (isAuthenticated && currentUser) {
        cout << "Вход как: " << currentUser->fullName;
        switch (currentUser->accountType) {
            case AccountType::Visitor: cout << " (Посетитель)"; break;
            case AccountType::SpecialService: cout << " (Сотрудник спец службы)"; break;
            case AccountType::Administrator: cout << " (Администратор)"; break;
            default: cout << ""; break;
        }
        cout << "\n";
    } else {
        cout << "Пользователь не авторизован\n";
    }
}

void showUnauthorizedMenu() {
    int choice;
    
    do {
        printHeader();
        printUserInfo();
        cout << "1. Войти в систему\n";
        cout << "2. Зарегистрироваться как посетитель\n";
        cout << "3. Зарегистрироваться как сотрудник спецслужб\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                string username, password;
                cout << "Логин: ";
                getline(cin, username);
                cout << "Пароль: ";
                getline(cin, password);                
                if ((username == "admin" && password == "admin") ||
                    (username == "visitor" && password == "pass") ||
                    (username == "fireman" && password == "fire") ||
                    (username == "medic" && password == "medic")) {
                    
                    currentUser = new User();
                    currentUser->fullName = username;
                    if (username == "admin") currentUser->accountType = AccountType::Administrator;
                    else if (username == "visitor") currentUser->accountType = AccountType::Visitor;
                    else currentUser->accountType = AccountType::SpecialService;
                    
                    isAuthenticated = true;
                    cout << "\nВход выполнен успешно!\n";
                    return;
                } else {
                    cout << "\nОшибка входа! Неверный логин или пароль.\n";
                }
                break;
            }
            case 2: {
                string username, password, fullName;
                cout << "Регистрация нового посетителя\n";
                cout << "Логин: ";
                getline(cin, username);
                cout << "Пароль: ";
                getline(cin, password);
                cout << "ФИО: ";
                getline(cin, fullName);
                
                cout << "\nРегистрация успешна! Теперь вы можете войти.\n";
                break;
            }
            case 3: {
                string username, password, fullName;
                cout << "Регистрация сотрудника спец. служб\n";
                cout << "Ваша регистрация будет ожидать подтверждения администратором.\n\n";
                cout << "Логин: ";
                getline(cin, username);
                cout << "Пароль: ";
                getline(cin, password);
                cout << "ФИО: ";
                getline(cin, fullName);
                
                cout << "\nРегистрация успешна! Ожидайте подтверждения администратором.\n";
                break;
            }
            case 0:
                cout << "Программа завершена.\n";
                exit(0);
            default:
                cout << "\nНеверный выбор!\n";
        }
    } while (true);
}

void showVisitorMenu() {
    int choice;
    
    do {
        printHeader();
        printUserInfo();
        cout << "1. Просмотреть все мероприятия\n";
        cout << "2. Мои мероприятия\n";
        cout << "3. Зарегистрироваться на мероприятие\n";
        cout << "4. Отменить регистрацию\n";
        cout << "5. Сообщить об инциденте\n";
        cout << "6. Просмотреть инциденты\n";
        cout << "0. Выйти из системы\n";
        cout << "Выбор: ";
        cin >> choice;
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                cout << "\nВсе мероприятия\n";
                cout << "ID: 1 | Концерт | Дата: 2024-12-31 20:00 | Участники: 50/100\n";
                cout << "ID: 2 | Спектакль | Дата: 2024-12-25 18:00 | Участники: 30/50\n";
                cout << "ID: 3 | Выставка | Дата: 2024-12-20 10:00 | Участники: 20/200\n";
                break;
            }
            case 2: {
                cout << "\nМои мероприятия\n";
                cout << "ID: 1 | Концерт | Дата: 2024-12-31 20:00\n";
                break;
            }
            case 3: {
                int eventId;
                cout << "Введите ID мероприятия: ";
                cin >> eventId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nВы успешно зарегистрированы!\n";
                break;
            }
            case 4: {
                int eventId;
                cout << "Введите ID мероприятия: ";
                cin >> eventId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nРегистрация отменена!\n";
                break;
            }
            case 5: {
                string description, category;
                int locationId, eventId;
                
                cout << "Сообщение об инциденте\n";
                cout << "Категория (Пожар/Медицина/Драка/Терроризм...): ";
                getline(cin, category);
                cout << "Описание: ";
                getline(cin, description);
                cout << "ID локации: ";
                cin >> locationId;
                cout << "ID мероприятия (0, если не связано): ";
                cin >> eventId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nИнцидент зарегистрирован и передан на рассмотрение!\n";
                break;
            }
            case 6: {
                cout << "\nВсе инциденты\n";
                cout << "ID: 1 | Пожар | Статус: Новый | Крит.: КРИТИЧНЫЙ\n";
                cout << "ID: 2 | Медицина | Статус: В процессе | Крит.: Средний\n";
                cout << "ID: 3 | Драка | Статус: Завершен | Крит.: Низкий\n";
                break;
            }
            case 0:
                isAuthenticated = false;
                delete currentUser;
                currentUser = nullptr;
                return;
            default:
                cout << "\nНеверный выбор!\n";
        }
    } while (true);
}

void showSpecialServiceMenu() {
    int choice;
    
    do {
        printHeader();
        printUserInfo();
        cout << "1. Просмотреть все инциденты\n";
        cout << "2. Просмотреть новые инциденты (от посетителей)\n";
        cout << "3. Просмотреть критические инциденты\n";
        cout << "4. Создать инцидент\n";
        cout << "5. Изменить инцидент\n";
        cout << "6. Удалить инцидент\n";
        cout << "7. Изменить статус инцидента\n";
        cout << "8. Установить критичность инцидента\n";
        cout << "0. Выйти из системы\n";
        cout << "Выбор: ";
        cin >> choice;
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                cout << "\nВсе инциденты\n";
                cout << "ID: 1 | Пожар | Статус: Новый | Крит.: КРИТИЧНЫЙ\n";
                cout << "ID: 2 | Медицина | Статус: В процессе | Крит.: Средний\n";
                cout << "ID: 3 | Драка | Статус: Завершен | Крит.: Низкий\n";
                cout << "ID: 4 | Терроризм | Статус: Новый | Крит.: КРИТИЧНЫЙ\n";
                break;
            }
            case 2: {
                cout << "\nНовые инциденты (от посетителей)\n";
                cout << "ID: 5 | Пожар | Возгорание в туалете | От пользователя: 3\n";
                cout << "ID: 6 | Медицина | Плохо человеку | От пользователя: 5\n";
                break;
            }
            case 3: {
                cout << "\nКритические инциденты\n";
                cout << "ID: 1 | Пожар | Пожар в главном зале\n";
                cout << "ID: 4 | Терроризм | Подозрительный предмет\n";
                break;
            }
            case 4: {
                string description, category;
                int locationId, eventId;
                int criticalityChoice;
                
                cout << "Создание инцидента\n";
                cout << "Категория: ";
                getline(cin, category);
                cout << "Описание: ";
                getline(cin, description);
                cout << "ID локации: ";
                cin >> locationId;
                cout << "ID мероприятия (0, если не связано): ";
                cin >> eventId;
                cout << "Уровень критичности (0-Не указана, 1-Низкий, 2-Средний, 3-Критический): ";
                cin >> criticalityChoice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nИнцидент создан!\n";
                break;
            }
            case 5: {
                int incidentId;
                cout << "Введите ID инцидента для изменения: ";
                cin >> incidentId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nИнцидент обновлен!\n";
                break;
            }
            case 6: {
                int incidentId;
                cout << "Введите ID инцидента для удаления: ";
                cin >> incidentId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "Вы уверены? (y/n): ";
                char confirm;
                cin >> confirm;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                if (confirm == 'y' || confirm == 'Y') {
                    cout << "\nИнцидент удален!\n";
                } else {
                    cout << "\nУдаление отменено.\n";
                }
                break;
            }
            case 7: {
                int incidentId;
                cout << "Введите ID инцидента: ";
                cin >> incidentId;
                
                cout << "Выберите новый статус:\n";
                cout << "1. В процессе\n";
                cout << "2. Завершен\n";
                cout << "3. Отклонен\n";
                int statusChoice;
                cin >> statusChoice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nСтатус обновлен!\n";
                break;
            }
            case 8: {
                int incidentId;
                cout << "Введите ID инцидента: ";
                cin >> incidentId;
                
                cout << "Выберите уровень критичности:\n";
                cout << "0. Не указана\n";
                cout << "1. Низкий\n";
                cout << "2. Средний\n";
                cout << "3. Критический\n";
                int critChoice;
                cin >> critChoice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nКритичность установлена!\n";
                break;
            }
            case 0:
                isAuthenticated = false;
                delete currentUser;
                currentUser = nullptr;
                return;
            default:
                cout << "\nНеверный выбор!\n";
        }
    } while (true);
}

void showEventManagementMenu() {
    int subChoice;
    
    do {
        printHeader();
        printUserInfo();
        cout << "---Управление мероприятиями---\n";
        cout << "1. Создать мероприятие\n";
        cout << "2. Просмотреть все мероприятия\n";
        cout << "3. Изменить мероприятие\n";
        cout << "4. Удалить мероприятие\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";
        cin >> subChoice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (subChoice) {
            case 1: {
                string name, desc, dateTime;
                int locationId, maxParticipants;
                
                cout << "Название: ";
                getline(cin, name);
                cout << "Описание: ";
                getline(cin, desc);
                cout << "ID локации: ";
                cin >> locationId;
                cout << "Дата и время ГГГГ-ММ-ДД ЧЧ:ММ: ";
                cin >> dateTime;
                cout << "Макс участников: ";
                cin >> maxParticipants;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nМероприятие создано!\n";
                break;
            }
            case 2: {
                cout << "\n=== Все мероприятия ===\n";
                cout << "ID: 1 | Концерт | Дата: 2024-12-31 20:00 | Локация ID: 1 | Участники: 50/100\n";
                cout << "ID: 2 | Спектакль | Дата: 2024-12-25 18:00 | Локация ID: 2 | Участники: 30/50\n";
                cout << "ID: 3 | Выставка | Дата: 2024-12-20 10:00 | Локация ID: 1 | Участники: 20/200\n";
                break;
            }
            case 3: {
                int eventId;
                cout << "Введите ID мероприятия для изменения: ";
                cin >> eventId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nМероприятие обновлено!\n";
                break;
            }
            case 4: {
                int eventId;
                cout << "ID мероприятия для удаления: ";
                cin >> eventId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "Вы уверены? (y/n): ";
                char confirm;
                cin >> confirm;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                if (confirm == 'y' || confirm == 'Y') {
                    cout << "\nМероприятие удалено!\n";
                } else {
                    cout << "\nУдаление отменено.\n";
                }
                break;
            }
            case 0:
                return;
            default:
                cout << "\nНеверный выбор!\n";
        }
    } while (true);
}

void showLocationManagementMenu() {
    int subChoice;
    
    do {
        printHeader();
        printUserInfo();
        cout << "---Управление локациями---\n";
        cout << "1. Создать локацию\n";
        cout << "2. Просмотреть все локации\n";
        cout << "3. Просмотреть мероприятия локации\n";
        cout << "4. Изменить локацию\n";
        cout << "5. Удалить локацию\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";
        cin >> subChoice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (subChoice) {
            case 1: {
                string name, address;
                
                cout << "Название: ";
                getline(cin, name);
                cout << "Адрес: ";
                getline(cin, address);
                
                cout << "\nЛокация создана!\n";
                break;
            }
            case 2: {
                cout << "\nВсе локации\n";
                cout << "ID: 1 | Главная сцена | Адрес: ул. Ленина, 1 | Вместимость: 1000\n";
                cout << "ID: 2 | Малый зал | Адрес: ул. Ленина, 1 | Вместимость: 200\n";
                cout << "ID: 3 | Выставочный центр | Адрес: пр. Мира, 10 | Вместимость: 500\n";
                break;
            }
            case 3: {
                int locationId;
                cout << "Введите ID локации: ";
                cin >> locationId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nМероприятия в локации ID " << locationId << "\n";
                cout << "ID: 1 | Концерт | Дата: 2024-12-31 20:00 | Участники: 50/100\n";
                cout << "ID: 3 | Выставка | Дата: 2024-12-20 10:00 | Участники: 20/200\n";
                break;
            }
            case 4: {
                int locationId;
                cout << "Введите ID локации для изменения: ";
                cin >> locationId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nЛокация обновлена!\n";
                break;
            }
            case 5: {
                int locationId;
                cout << "ID локации для удаления: ";
                cin >> locationId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "Вы уверены? (y/n): ";
                char confirm;
                cin >> confirm;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                if (confirm == 'y' || confirm == 'Y') {
                    cout << "\nЛокация удалена!\n";
                } else {
                    cout << "\nУдаление отменено.\n";
                }
                break;
            }
            case 0:
                return;
            default:
                cout << "\nНеверный выбор!\n";
        }
    } while (true);
}

void showIncidentManagementMenu() {
    int subChoice;
    
    do {
        printHeader();
        printUserInfo();
        cout << "--- Управление инцидентами ---\n";
        cout << "1. Просмотреть все инциденты\n";
        cout << "2. Просмотреть новые инциденты (от посетителей)\n";
        cout << "3. Просмотреть инциденты с неуказанной критичностью\n";
        cout << "4. Просмотреть критические инциденты\n";
        cout << "5. Создать инцидент\n";
        cout << "6. Изменить инцидент\n";
        cout << "7. Удалить инцидент\n";
        cout << "8. Назначить сотрудника на инцидент\n";
        cout << "9. Изменить статус инцидента\n";
        cout << "10. Установить критичность инцидента\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";
        cin >> subChoice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (subChoice) {
            case 1: {
                cout << "\nВсе инциденты\n";
                cout << "ID: 1 | Пожар | Статус: Новый | Крит.: КРИТИЧНЫЙ | От: 3\n";
                cout << "ID: 2 | Медицина | Статус: В процессе | Крит.: Средний | От: 5\n";
                cout << "ID: 3 | Драка | Статус: Завершен | Крит.: Низкий | От: 2\n";
                cout << "ID: 4 | Терроризм | Статус: Новый | Крит.: КРИТИЧНЫЙ | От: 1\n";
                break;
            }
            case 2: {
                cout << "\nНовые инциденты (от посетителей)\n";
                cout << "ID: 5 | Пожар | Возгорание в туалете | От пользователя: 3\n";
                cout << "ID: 6 | Медицина | Плохо человеку | От пользователя: 5\n";
                break;
            }
            case 3: {
                cout << "\nИнциденты с неуказанной критичностью\n";
                cout << "ID: 7 | Другое | Странный шум | Статус: Новый\n";
                cout << "ID: 8 | Другое | Потерялся ребенок | Статус: В процессе\n";
                break;
            }
            case 4: {
                cout << "\nКритические инциденты\n";
                cout << "ID: 1 | Пожар | Пожар в главном зале\n";
                cout << "ID: 4 | Терроризм | Подозрительный предмет\n";
                break;
            }
            case 5: {
                string description, category;
                int locationId, eventId;
                int criticalityChoice;
                
                cout << "Создание инцидента\n";
                cout << "Категория: ";
                getline(cin, category);
                cout << "Описание: ";
                getline(cin, description);
                cout << "ID локации: ";
                cin >> locationId;
                cout << "ID мероприятия (0, если не связано): ";
                cin >> eventId;
                cout << "Уровень критичности (0-Не указана, 1-Низкий, 2-Средний, 3-Критический): ";
                cin >> criticalityChoice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nИнцидент создан!\n";
                break;
            }
            case 6: {
                int incidentId;
                cout << "Введите ID инцидента для изменения: ";
                cin >> incidentId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nИнцидент обновлен!\n";
                break;
            }
            case 7: {
                int incidentId;
                cout << "Введите ID инцидента для удаления: ";
                cin >> incidentId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "Вы уверены? (y/n): ";
                char confirm;
                cin >> confirm;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                if (confirm == 'y' || confirm == 'Y') {
                    cout << "\nИнцидент удален!\n";
                } else {
                    cout << "\nУдаление отменено.\n";
                }
                break;
            }
            case 8: {
                int incidentId, serviceMemberId;
                cout << "ID инцидента: ";
                cin >> incidentId;
                
                cout << "\nДоступные сотрудники:\n";
                cout << "Пожарные:\n";
                cout << "  ID: 10 | Иванов ИИ\n";
                cout << "  ID: 11 | Петров ПП\n";
                cout << "Медики:\n";
                cout << "  ID: 12 | Сидорова АА\n";
                cout << "Охрана:\n";
                cout << "  ID: 13 | Смирнов СС\n";
                
                cout << "\nID сотрудника: ";
                cin >> serviceMemberId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nСотрудник назначен!\n";
                break;
            }
            case 9: {
                int incidentId;
                cout << "Введите ID инцидента: ";
                cin >> incidentId;
                
                cout << "Выберите новый статус:\n";
                cout << "1. В процессе\n";
                cout << "2. Завершен\n";
                cout << "3. Отклонен\n";
                int statusChoice;
                cin >> statusChoice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nСтатус обновлен!\n";
                break;
            }
            case 10: {
                int incidentId;
                cout << "Введите ID инцидента: ";
                cin >> incidentId;
                
                cout << "Выберите уровень критичности:\n";
                cout << "0. Не указана\n";
                cout << "1. Низкий\n";
                cout << "2. Средний\n";
                cout << "3. Критический\n";
                int critChoice;
                cin >> critChoice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nКритичность установлена!\n";
                break;
            }
            case 0:
                return;
            default:
                cout << "\nНеверный выбор!\n";
        }
    } while (true);
}

void showUserManagementMenu() {
    int subChoice;
    
    do {
        printHeader();
        printUserInfo();
        cout << "---Управление пользователями---\n";
        cout << "1. Просмотреть всех пользователей\n";
        cout << "2. Просмотреть ожидающих подтверждения сотрудников\n";
        cout << "3. Подтвердить сотрудника спецслужб\n";
        cout << "4. Назначить специализацию сотруднику\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";
        cin >> subChoice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (subChoice) {
            case 1: {
                cout << "\nВсе пользователи\n";
                cout << "ID: 1 | admin | Админ | Тип: Админ\n";
                cout << "ID: 2 | visitor1 | Иван Петров | Тип: Посетитель\n";
                cout << "ID: 3 | fireman | Петр Иванов | Тип: Спецслужба | Спец.: Пожарный | Статус: Свободен\n";
                cout << "ID: 4 | medic | Анна Сидорова | Тип: Спецслужба | Спец.: Медик | Статус: Свободен\n";
                cout << "ID: 5 | pending | Ожидающий | Тип: Ожидает подтверждения\n";
                break;
            }
            case 2: {
                cout << "\nОжидающие подтверждения сотрудники\n";
                cout << "ID: 5 | pending | Ожидающий\n";
                cout << "ID: 6 | new_medic | Новый медик\n";
                break;
            }
            case 3: {
                int userId;
                cout << "\nВведите ID сотрудника для подтверждения: ";
                cin >> userId;
                
                cout << "Выберите специализацию:\n";
                cout << "1. Пожарный\n";
                cout << "2. Медик\n";
                cout << "3. Охрана\n";
                int specChoice;
                cin >> specChoice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nСотрудник подтвержден и получил специализацию!\n";
                break;
            }
            case 4: {
                int userId;
                cout << "ID сотрудника: ";
                cin >> userId;
                
                cout << "Выберите специализацию:\n";
                cout << "1. Пожарный\n";
                cout << "2. Медик\n";
                cout << "3. Охрана\n";
                int specChoice;
                cin >> specChoice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                
                cout << "\nСпециализация назначена!\n";
                break;
            }
            case 0:
                return;
            default:
                cout << "\nНеверный выбор!\n";
        }
    } while (true);
}

void showAdminMenu() {
    int choice;
    
    do {
        printHeader();
        printUserInfo();
        cout << "1. Управление мероприятиями\n";
        cout << "2. Управление локациями\n";
        cout << "3. Управление инцидентами\n";
        cout << "4. Управление пользователями\n";
        cout << "0. Выйти из системы\n";
        cout << "Выбор: ";
        cin >> choice;
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                showEventManagementMenu();
                break;
            case 2:
                showLocationManagementMenu();
                break;
            case 3:
                showIncidentManagementMenu();
                break;
            case 4:
                showUserManagementMenu();
                break;
            case 0:
                isAuthenticated = false;
                delete currentUser;
                currentUser = nullptr;
                return;
            default:
                cout << "\nНеверный выбор!\n";
        }
    } while (true);
}

int main() {
    cout << "аккаунты:\n";
    cout << "логин / пароль\n";
    cout << "admin / admin (админ)\n";
    cout << "fireman / fire (сотрудник-пожарник)\n";
    cout << "medic / medic (сотрудник-медик)\n";
    cout << "visitor / pass (посетитель)\n";
    
    while (true) {
        if (!isAuthenticated) {
            showUnauthorizedMenu();
        } else if (currentUser) {
            switch (currentUser->accountType) {
                case AccountType::Visitor:
                    showVisitorMenu();
                    break;
                case AccountType::SpecialService:
                    showSpecialServiceMenu();
                    break;
                case AccountType::Administrator:
                    showAdminMenu();
                    break;
                default:
                    cout << "Неизвестный тип пользователя. Выход из системы.\n";
                    isAuthenticated = false;
                    delete currentUser;
                    currentUser = nullptr;
            }
        }
    }
    
    return 0;
}