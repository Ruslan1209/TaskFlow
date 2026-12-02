// Egednewnik
#include <windows.h>
#include <iostream>
#include <string>
#include "TaskFlowFacade.h"
#include <cstdlib>
#include <clocale>
using namespace std;

string readLine() {
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    const DWORD BUF = 4095;
    wchar_t wbuf[4096];
    DWORD read = 0;
    if (h == INVALID_HANDLE_VALUE || !ReadConsoleW(h, wbuf, BUF, &read, NULL)) {
        string s;                      // запасной путь, если консоли нет
        getline(cin, s);
        return s;
    }
    wbuf[read] = 0;
    int bytes = WideCharToMultiByte(CP_UTF8, 0, wbuf, read, NULL, 0, NULL, NULL);
    string result(bytes > 0 ? bytes : 0, 0);
    if (bytes > 0)
        WideCharToMultiByte(CP_UTF8, 0, wbuf, read, &result[0], bytes, NULL, NULL);
    while (!result.empty() && (result.back() == '\n' || result.back() == '\r'))
        result.pop_back();             // ReadConsoleW добавляет перевод строки в конце
    return result;
}

// безопасный ввод числа: буквы дают -1, а не 0 (чтобы не сработал "выход")
int readInt() {
    string line = readLine();
    bool ok = !line.empty();
    for (size_t i = 0; i < line.size(); ++i)
        if (line[i] < '0' || line[i] > '9') ok = false;
    return ok ? atoi(line.c_str()) : -1;
}

int main()
{
    //system("chcp 1251 > NUL");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    TaskFlowFacade facade;
    string line;
    string title, desc, prio, status, date, tagsLine;
    cout << "=== Менеджер задач ===" << endl;
    while (true) {
        cout << "\nМеню:" << endl;
        cout << "1 — добавить задачу" << endl;
        cout << "2 — показать все задачи" << endl;
        cout << "3 — изменить задачу" << endl;
        cout << "4 — удалить задачу" << endl;
        cout << "5 — сохранить в файл" << endl;
        cout << "6 — загрузить из файла" << endl;
        cout << "7 — настройки" << endl;
        cout << "8 — поиск" << endl;
        cout << "9 — создать из шаблона" << endl;
        cout << "10 — импорт из внешнего списка" << endl;
        cout << "11 — отменить последнее действие" << endl;
        cout << "12 — повторить отменённое" << endl;
        cout << "13 — загрузить из файла старого формата" << endl;
        cout << "14 — включить/выключить автосохранение" << endl;
        cout << "15 — демо: правка задачи не меняет шаблон" << endl;
        cout << "16 — сменить статус (State)" << endl;
        cout << "0 — выход" << endl;
        cout << "Ваш выбор: ";

        int choice = readInt();

        try {
            if (choice == 1) {
                vector<string> types = facade.taskTypes();
                cout << "Тип задачи:" << endl;
                for (size_t i = 0; i < types.size(); ++i)
                    cout << "  " << (i + 1) << " — " << types[i] << endl;
                cout << "Тип: ";
                int ti = readInt();
                if (ti < 1 || ti >(int)types.size()) {
                    cout << "Нет такого типа." << endl;
                    continue;
                }
                string type = types[ti - 1];
                cout << "Название: ";
                title = readLine();
                cout << "Описание: ";
                desc = readLine();
                cout << "Приоритет (1 — высокий, 2 — средний, 3 — низкий): ";
                int p = readInt();
                Priority prio = (p == 1 ? Priority::High :
                    p == 3 ? Priority::Low : Priority::Medium);
                cout << "Дата (ГГГГ-ММ-ДД): ";
                date = readLine();
                cout << "Теги через запятую: ";
                tagsLine = readLine();
                int interval = 0;
                if (type == "повторяющаяся") {
                    cout << "Интервал в днях: ";
                    interval = readInt();
                }
                int id = facade.addTask(type, title, desc, prio, date, tagsLine, interval);
                cout << "Задача создана, номер " << id << "." << endl;
            }
            else if (choice == 2) {
                if (!facade.hasTasks()) {
                    cout << "Задач пока нет." << endl;
                    continue;
                }
                vector<string> sorts = facade.sortNames();
                cout << "Сортировка:" << endl;
                for (size_t i = 0; i < sorts.size(); ++i)
                    cout << "  " << (i + 1) << " — " << sorts[i] << endl;
                cout << "Сортировка: ";
                int sm = readInt();
                vector<string> rows = facade.allText(sm - 1);
                for (size_t i = 0; i < rows.size(); ++i)
                    cout << rows[i] << endl;
            }
            else if (choice == 3) {
                cout << "Номер задачи: ";
                int id = readInt();
                if (!facade.hasTask(id)) {
                    cout << "Задача не найдена." << endl;
                    continue;
                }
                cout << "Оставь поле пустым, чтобы не менять. Задача #"
                    << id << " (" << facade.typeNameOf(id) << ")" << endl;
                cout << "Название [" << facade.fieldOf(id, "title") << "]: ";
                title = readLine();
                cout << "Описание [" << facade.fieldOf(id, "description") << "]: ";
                desc = readLine();
                cout << "Приоритет (1/2/3) [" << facade.fieldOf(id, "priority") << "]: ";
                prio = readLine();
                cout << "Дата [" << facade.fieldOf(id, "date") << "]: ";
                date = readLine();
                cout << "Теги через запятую: ";
                tagsLine = readLine();
                cout << facade.editTask(id, title, desc, prio, status, date, tagsLine) << endl;
            }
            else if (choice == 4) {
                cout << "Номер задачи: ";
                cout << facade.removeTask(readInt()) << endl;
            }
            else if (choice == 5) {
                cout << facade.saveAll() << endl;
            }
            else if (choice == 6) {
                if (facade.hasTasks()) {
                    cout << "Список не пуст — загрузить и заменить его? (y/n): ";
                    line = readLine();
                    if (line != "y" && line != "Y") continue;
                }
                cout << facade.loadAll() << endl;
            }
            else if (choice == 7) {
                cout << facade.settingsText() << endl;
                cout << "1 — сменить формат, 2 — сменить путь, другое — назад: ";
                line = readLine();
                if (line == "1") {
                    cout << "Формат (txt или csv): ";
                    line = readLine();
                    cout << facade.setFormat(line) << endl;
                }
                else if (line == "2") {
                    cout << "Новый путь к файлу: ";
                    line = readLine();
                    cout << facade.setPath(line) << endl;
                }
            }
            else if (choice == 8) {
                vector<string> cr = facade.searchCriteria();
                cout << "Критерий:" << endl;
                for (size_t i = 0; i < cr.size(); ++i)
                    cout << "  " << (i + 1) << " — " << cr[i] << endl;
                cout << "Критерий: ";
                int c = readInt();
                string v1, v2;
                if (c == 4) {
                    cout << "Дата от (пусто — без нижней границы): ";
                    v1 = readLine();
                    cout << "Дата до (пусто — без верхней границы): ";
                    v2 = readLine();
                }
                else if (c == 6) {
                    // составной критерий: тег И приоритет
                    cout << "Тег: ";
                    v1 = readLine();
                    cout << "Приоритет (1 — высокий, 2 — средний, 3 — низкий): ";
                    v2 = readLine();
                }
                else if (c >= 1 && c <= 5) {
                    cout << "Значение: ";
                    v1 = readLine();
                }
                else continue;
                vector<string> rows = facade.search(c, v1, v2);
                for (size_t i = 0; i < rows.size(); ++i)
                    cout << rows[i] << endl;
            }
            else if (choice == 9) {
                vector<string> tmpls = facade.templateTexts();
                cout << "Шаблоны:" << endl;
                for (size_t i = 0; i < tmpls.size(); ++i)
                    cout << "  " << (i + 1) << " — " << tmpls[i] << endl;
                cout << "Шаблон: ";
                int ti = readInt();
                if (ti < 1 || ti >(int)tmpls.size()) {
                    cout << "Нет такого шаблона." << endl;
                    continue;
                }
                cout << "Название новой задачи: ";
                title = readLine();
                int id = facade.addFromTemplate((size_t)(ti - 1), title);
                cout << "Задача создана, номер " << id << "." << endl;
            }
            else if (choice == 10) {
                vector<string> rows = facade.importLegacy();
                if (rows.empty()) cout << "Нечего импортировать." << endl;
                for (size_t i = 0; i < rows.size(); ++i)
                    cout << rows[i] << endl;
            }
            else if (choice == 11) {
                cout << facade.undo() << endl;
            }
            else if (choice == 12) {
                cout << facade.redo() << endl;
            }
            else if (choice == 13)
            {
                cout << facade.loadLegacy() << endl;
            }
            else if (choice == 14)
            {
                cout << facade.autoSaveText() << endl;
                int v = readInt();
                if (v != 0 && v != 1) {
                    cout << "Введите 1 (включить) или 0 (выключить)." << endl;
                    continue;
                }
                cout << facade.setAutoSave(v == 1) << endl;
            }
            else if (choice == 15) {
                vector<string> before = facade.templateTexts();
                if (before.empty()) {
                    cout << "Шаблонов нет." << endl;
                    continue;
                }
                cout << "Шаблоны до правки:" << endl;
                for (size_t i = 0; i < before.size(); ++i)
                    cout << "  " << (i + 1) << " — " << before[i] << endl;
                cout << "Какой шаблон взять: ";
                int ti = readInt();
                if (ti < 1 || ti >(int)before.size()) {
                    cout << "Нет такого шаблона." << endl;
                    continue;
                }
                cout << "Название новой задачи: ";
                title = readLine();
                int id = facade.addFromTemplate((size_t)(ti - 1), title);
                cout << "Задача создана, номер " << id << "." << endl;

                cout << "Новые теги для задачи через запятую: ";
                tagsLine = readLine();
                cout << facade.editTask(id, "", "", "", "", "", tagsLine) << endl;
                cout << "Теги задачи #" << id << ": " << facade.fieldOf(id, "tags") << endl;

                vector<string> after = facade.templateTexts();
                cout << "Шаблоны после правки задачи:" << endl;
                for (size_t i = 0; i < after.size(); ++i)
                    cout << "  " << (i + 1) << " — " << after[i] << endl;
                cout << "Список шаблонов не изменился — задача была копией." << endl;
            }
            else if (choice == 16)
            {
                cout << "Номер задачи: ";
                int id = readInt();
                if (!facade.hasTask(id))
                {
                    cout << "Задача не найдена." << endl;
                    continue;
                }
                cout << "Текущий статус: " << facade.fieldOf(id, "status") << endl;
                cout << facade.statusActionsText() << endl;
                cout << "Действие: ";
                cout << facade.changeStatus(id, readInt()) << endl;
            }
            else if (choice == 0)
            {
                cout << "До встречи!" << endl;
                break;
            }
            else {
                cout << "Нет такого пункта." << endl;
            }
        }
        catch (const exception& e) {
            cout << "Ошибка: " << e.what() << endl;
        }
    }
}
