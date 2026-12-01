# UML-диаграммы проекта TaskFlow

## Актуальные диаграммы (ДЗ-8)

| Файл | Вид диаграммы | Что показывает |
|---|---|---|
| 01_usecase.png | Вариантов использования | Пункты меню: создание, редактирование, статусы, поиск, отмена/повтор, настройки, импорт; актёры — Пользователь и Таймер |
| 04_class_implementation.png | Классов (реализация) | Все классы кода с ролями паттернов: Builder, Factory, Prototype, Facade, Proxy, Adapter, State, Command, Observer, Strategy, Singleton |
| 08_state_diagram.png | Состояний | Машина состояний задачи: NewState, InProgressState, DoneState, OverdueState; легальные переходы и отказы |
| 04_seq_add.png | Последовательности | Создание задачи: меню → фасад → AddTaskCommand → Builder → TaskList → наблюдатели → хранилище |
| 04_seq_save.png | Последовательности | Сохранение: фасад → CachedStorageProxy → Txt/Csv-хранилище |
| 04_seq_search.png | Последовательности | Поиск: фасад → стратегия (SearchStrategy) → TaskList.findBy() |
| 07_seq_undo.png | Последовательности | Действие и отмена: удаление (ДЗ-7) и смена статуса через ChangeStatusCommand (ДЗ-8) |
| 04_communication_add.png | Кооперации | Те же участники, что в seq_add, с нумерацией сообщений |
| 03_activity_create.png | Деятельности | Алгоритм создания задачи с ветвлением валидации |
| 03_activity_search.png | Деятельности | Алгоритм поиска по критериям |
| 04_component.png | Компонентов | Подсистемы: меню, фасад, ядро, статусы, стратегии, наблюдатели, хранилище, импорт |
| 04_deployment.png | Развертывания | Узел «компьютер пользователя»: exe, файлы задач, настроек и старого формата |

## Диаграммы прошлых работ (история, не обновлялись)

| Файл | Вид диаграммы | Комментарий |
|---|---|---|
| 02_class_domain.png | Классов (домен) | Концептуальная модель из ДЗ-3 |
| 03_state_task.png | Состояний | Ранняя версия машины состояний |
| 03_seq_add.png | Последовательности | Версия ДЗ-3 без команд и наблюдателей |
| 05_creational.png, 06_patterns.png, 07_behavioral.png | Классов | Разборы паттернов по группам |

Все имена классов и методов на актуальных диаграммах соответствуют коду
(см. TaskFlowFacade.h, TaskStatus.h, TaskCommand.h, CachedStorageProxy.h,
LegacyTodoAdapter.h, TaskSearchStrategy.h, TaskObservers.h).
