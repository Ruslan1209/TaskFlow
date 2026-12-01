
# TaskFlow — консольный менеджер задач

Учебный проект: консольный менеджер задач на C++ с демонстрацией
паттернов проектирования. Текущая итерация — ДЗ-8.

## Возможности

- создание задач трёх типов: простая, с дедлайном, повторяющаяся;
- редактирование, удаление и смена статуса задачи
  (New → InProgress → Done, отдельный статус Overdue);
- поиск задач: по тегу, дате, диапазону дат, приоритету и тексту в названии;
- отмена (undo) и повтор (redo) действий через историю команд;
- сохранение и загрузка задач в форматах TXT и CSV;
- автосохранение при каждом изменении и напоминание о просроченных задачах;
- импорт задач из файла старого формата.

## Паттерны проектирования

| Паттерн | Где используется |
|---|---|
| Facade | TaskFlowFacade — единая точка входа для меню |
| Command (+ history) | TaskCommand, AddTaskCommand, DeleteTaskCommand, ChangeStatusCommand и др.; CommandHistory хранит undo/redo |
| Observer | TaskList уведомляет AutoSaveObserver и DeadlineObserver |
| Strategy | TaskSearchStrategy и наследники — критерии поиска; SortStrategy — сортировка |
| Builder | TaskBuilder — поэтапное создание задачи с валидацией |
| Factory Method | TaskFactory — создание задач по типу |
| Prototype | Прототипы задач внутри фабрики |
| Proxy | CachedStorageProxy — кэширование загрузки хранилища |
| Adapter | LegacyTodoAdapter — импорт старого формата |
| State | Машина состояний задачи: NewState, InProgressState, DoneState, OverdueState |
| Singleton | AppSettings — настройки формата и пути хранилища |

## Сборка и запуск

```bash
cmake -B build
cmake --build build
./build/task_manager

