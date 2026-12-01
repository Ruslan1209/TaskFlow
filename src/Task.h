#ifndef TASK_H
#define TASK_H
#include <string>
#include <vector>
#include <memory>
#include "Priority.h"
#include "TaskStatus.h"
using namespace std;

class Task {
    int id;
    string title, description, date;
    Priority priority;
    TaskStatus* stateObj;   // State: текущий статус — объект, не число и не строка
    vector<string> tags;

    // менять статус напрямую может только сам статус (переход)
    void applyState(TaskStatus* s) { stateObj = s; }
    friend class TaskStatus;

public:
    Task() : id(0), priority(Priority::Medium), stateObj(newState()) {}
    virtual ~Task() {}
    int getId() const { return id; }
    void setId(int v) { id = v; }
    const string& getTitle() const { return title; }
    void setTitle(const string& s) { title = s; }
    const string& getDescription() const { return description; }
    void setDescription(const string& s) { description = s; }
    const string& getDate() const { return date; }
    void setDate(const string& s) { date = s; }
    Priority getPriority() const { return priority; }
    void setPriority(Priority p) { priority = p; }
    // геттер оставлен для хранилища и снимков: статус по-прежнему пишется в файл числом
    Status getStatus() const { return (Status)stateObj->code(); }
    // прямая установка — для загрузки из файла и отката команды (не проверяет переходы)
    void setStatus(Status s) { stateObj = statusByCode((int)s); }
    const vector<string>& getTags() const { return tags; }
    void setTags(const vector<string>& t) { tags = t; }
    // имя статуса для вывода
    string statusText() const { return stateObj->name(); }
    // State: задача не знает правил — просто передаёт действие текущему статусу
    string start() { return stateObj->start(*this); }
    string complete() { return stateObj->complete(*this); }
    string reopen() { return stateObj->reopen(*this); }
    string markOverdue() { return stateObj->markOverdue(*this); }
    // для Factory Method: каждый тип задачи представляется по-своему
    virtual string typeName() const { return "обычная"; }
    virtual string extraInfo() const { return ""; }
    // для Prototype: копия своего типа. Вектор, строки и указатель на статус
    // копируются по значению, поэтому копия независима от оригинала
    virtual unique_ptr<Task> clone() const { return unique_ptr<Task>(new Task(*this)); }
    // для TaskFilter: проверка совпадений
    bool matchesTag(const string& tag) const {
        for (size_t i = 0; i < tags.size(); ++i)
            if (tags[i] == tag) return true;
        return false;
    }
    bool matchesDate(const string& d) const { return date == d; }
    bool matchesPriority(Priority p) const { return priority == p; }
};

// --- тела действий статусов: нужны поля Task, поэтому здесь, после класса ---

inline void TaskStatus::switchTo(Task& t, TaskStatus* next) {
    t.applyState(next);
}

inline string NewState::start(Task& t) const {
    switchTo(t, inProgressState());
    return "Задача #" + to_string(t.getId()) + " \"" + t.getTitle() + "\" взята в работу.";
}
inline string NewState::complete(Task& t) const {
    return "Нельзя выполнить задачу #" + to_string(t.getId()) +
           ": она ещё не начата. Сначала возьмите её в работу.";
}
inline string NewState::reopen(Task& t) const {
    return "Задача #" + to_string(t.getId()) + " не начата — возвращать нечего.";
}
inline string NewState::markOverdue(Task& t) const {
    switchTo(t, overdueState());
    return "Задача #" + to_string(t.getId()) + " \"" + t.getTitle() + "\" отмечена просроченной.";
}

inline string InProgressState::start(Task& t) const {
    return "Задача #" + to_string(t.getId()) + " уже в работе.";
}
inline string InProgressState::complete(Task& t) const {
    switchTo(t, doneState());
    return "Задача #" + to_string(t.getId()) + " \"" + t.getTitle() + "\" выполнена.";
}
inline string InProgressState::reopen(Task& t) const {
    return "Задача #" + to_string(t.getId()) + " уже в работе — возвращать нечего.";
}
inline string InProgressState::markOverdue(Task& t) const {
    switchTo(t, overdueState());
    return "Задача #" + to_string(t.getId()) + " \"" + t.getTitle() + "\" отмечена просроченной.";
}

inline string DoneState::start(Task& t) const {
    return "Нельзя начать задачу #" + to_string(t.getId()) + ": она уже выполнена.";
}
inline string DoneState::complete(Task& t) const {
    return "Задача #" + to_string(t.getId()) + " уже выполнена.";
}
inline string DoneState::reopen(Task& t) const {
    switchTo(t, inProgressState());
    return "Задача #" + to_string(t.getId()) + " \"" + t.getTitle() + "\" снова в работе.";
}
inline string DoneState::markOverdue(Task& t) const {
    return "Выполненную задачу #" + to_string(t.getId()) + " нельзя сделать просроченной.";
}

inline string OverdueState::start(Task& t) const {
    switchTo(t, inProgressState());
    return "Просроченная задача #" + to_string(t.getId()) + " \"" + t.getTitle() + "\" снова в работе.";
}
inline string OverdueState::complete(Task& t) const {
    switchTo(t, doneState());
    return "Просроченная задача #" + to_string(t.getId()) + " \"" + t.getTitle() + "\" закрыта как выполненная.";
}
inline string OverdueState::reopen(Task& t) const {
    return "Задача #" + to_string(t.getId()) + " просрочена — сначала возьмите её в работу.";
}
inline string OverdueState::markOverdue(Task& t) const {
    return "Задача #" + to_string(t.getId()) + " уже просрочена.";
}
#endif // TASK_H
