#pragma once
// CachedStorageProxy.h

#ifndef CACHEDSTORAGEPROXY_H
#define CACHEDSTORAGEPROXY_H
#include <string>
#include <vector>
#include <fstream>
#include <memory>
#include "TaskStorage.h"
using namespace std;

class CachedStorageProxy : public ITaskStorage {
public:
    // принимает настоящее хранилище (TxtTaskStorage или CsvTaskStorage)
    explicit CachedStorageProxy(unique_ptr<ITaskStorage> real)
        : real_(move(real)), loaded_(false) {}

    // тот же интерфейс, что у ITaskStorage: вызывающий код подмены не замечает
    bool save(const TaskList& list, const string& path) const {
        bool ok = real_->save(list, path);
        if (ok) {                 // файл изменился — кэш больше не верен
            loaded_ = false;
            lines_.clear();
        }
        return ok;
    }

    int load(TaskList& list, const string& path) const {
        if (!loaded_) {           // первое обращение: читаем с диска один раз
            ifstream in(path.c_str());
            if (!in) return -1;
            lines_.clear();
            string line;
            while (getline(in, line))
                if (!line.empty()) lines_.push_back(line);
            loaded_ = true;
        }
        int count = 0;            // повторные обращения: из памяти
        for (size_t i = 0; i < lines_.size(); ++i)
            if (applyTaskLine(list, lines_[i])) ++count;
        return count;
    }

private:
    unique_ptr<ITaskStorage> real_;
    mutable bool loaded_;          // прочитан ли файл хотя бы раз
    mutable vector<string> lines_; // кэш строк файла
};
#endif // CACHEDSTORAGEPROXY_H
