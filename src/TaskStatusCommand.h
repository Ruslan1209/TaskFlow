#ifndef TASKSTATUSCOMMAND_H
#define TASKSTATUSCOMMAND_H
#include <string>
#include <memory>
#include "Task.h"
#include "TaskList.h"
#include "TaskCommand.h"
using namespace std;

// ДЗ-8: смена статуса как команда с отменой.
// execute() передаёт действие задаче — решение принимает объект текущего
// статуса (State), включая отказ на недопустимом переходе.
// undo() возвращает прежний статус напрямую, без проверки переходов:
// отмена обязана восстановить состояние, каким оно было.
class ChangeStatusCommand : public TaskCommand {
    TaskList& list_;
    int id_;
    int action_;                 // 1 — начать, 2 — выполнить, 3 — вернуть в работу, 4 — просрочить
    Status before_ = Status::New;
public:
    ChangeStatusCommand(TaskList& list, int id, int action)
        : list_(list), id_(id), action_(action) {}

    string execute() {
        Task* t = list_.find(id_);
        if (!t) return "Задача #" + to_string(id_) + " не найдена.";
        before_ = t->getStatus();
        string msg;
        if (action_ == 1)      msg = t->start();
        else if (action_ == 2) msg = t->complete();
        else if (action_ == 3) msg = t->reopen();
        else                   msg = t->markOverdue();
        list_.notifyObservers(TaskEventType::Changed, *t);
        return msg;
    }
    string undo() {
        Task* t = list_.find(id_);
        if (!t) return "Задача #" + to_string(id_) + " не найдена.";
        if (t->getStatus() == before_)
            return "Отменять нечего: статус задачи #" + to_string(id_) + " не изменился.";
        t->setStatus(before_);
        list_.notifyObservers(TaskEventType::Changed, *t);
        return "Отменено: статус задачи #" + to_string(id_) +
               " возвращён к \"" + statusName(before_) + "\".";
    }
    string name() const { return "смена статуса задачи #" + to_string(id_); }
};
#endif // TASKSTATUSCOMMAND_H
