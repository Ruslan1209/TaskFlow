#ifndef TASKSTATUS_H
#define TASKSTATUS_H
#include <string>
using namespace std;

class Task;

// State: каждый статус — отдельный класс. Задача хранит указатель на текущий
// объект-статус и передаёт ему действия. В классе задачи нет if/switch по статусу:
// решает, что можно и что ответить, сам текущий статус.

class TaskStatus {
public:
    virtual ~TaskStatus() {}
    virtual string name() const = 0;   // имя статуса для вывода
    virtual int code() const = 0;      // число, которое уходит в файл
    // четыре действия: каждый статус сам решает, разрешить переход или отказать
    virtual string start(Task& t) const = 0;       // начать работу
    virtual string complete(Task& t) const = 0;    // выполнить
    virtual string reopen(Task& t) const = 0;      // вернуть в работу
    virtual string markOverdue(Task& t) const = 0; // отметить просроченной
protected:
    // легальная смена статуса: только из самого статуса, через конкретный переход
    static void switchTo(Task& t, TaskStatus* next);
};

class NewState : public TaskStatus {
public:
    string name() const { return "Новая"; }
    int code() const { return 0; }
    string start(Task& t) const;
    string complete(Task& t) const;
    string reopen(Task& t) const;
    string markOverdue(Task& t) const;
};

class InProgressState : public TaskStatus {
public:
    string name() const { return "В работе"; }
    int code() const { return 1; }
    string start(Task& t) const;
    string complete(Task& t) const;
    string reopen(Task& t) const;
    string markOverdue(Task& t) const;
};

class DoneState : public TaskStatus {
public:
    string name() const { return "Готова"; }
    int code() const { return 2; }
    string start(Task& t) const;
    string complete(Task& t) const;
    string reopen(Task& t) const;
    string markOverdue(Task& t) const;
};

class OverdueState : public TaskStatus {
public:
    string name() const { return "Просрочена"; }
    int code() const { return 3; }
    string start(Task& t) const;
    string complete(Task& t) const;
    string reopen(Task& t) const;
    string markOverdue(Task& t) const;
};

// единственные экземпляры каждого состояния — состояния не хранят данных,
// поэтому все задачи пользуются одними и теми же объектами
inline TaskStatus* newState() { static NewState s; return &s; }
inline TaskStatus* inProgressState() { static InProgressState s; return &s; }
inline TaskStatus* doneState() { static DoneState s; return &s; }
inline TaskStatus* overdueState() { static OverdueState s; return &s; }

// превращает число из файла в объект-статус. switch здесь, а не в классе
// задачи: загрузка — служебное место, задача о числах не знает
inline TaskStatus* statusByCode(int c) {
    switch (c) {
        case 1: return inProgressState();
        case 2: return doneState();
        case 3: return overdueState();
        default: return newState();
    }
}
#endif // TASKSTATUS_H
