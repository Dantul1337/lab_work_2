#include "Manager.h"

#include "utils.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

void Manager::printMenu() const
{
    std::cout << "\n===== МЕНЮ =====\n"
              << "1. Добавить трубу\n"
              << "2. Добавить КС\n"
              << "3. Показать все объекты\n"
              << "4. Поиск и работа с трубами\n"
              << "5. Поиск и работа с КС\n"
              << "6. Сохранить данные\n"
              << "7. Загрузить данные\n"
              << "0. Выход\n";
}

void Manager::addPipe()
{
    if (nextObjectId_ == std::numeric_limits<int>::max())
    {
        std::cout << "Свободные ID закончились.\n";
        logAction("Добавление трубы невозможно: исчерпаны ID.");
        return;
    }

    const std::string name = readNonEmptyString("Название участка: ");
    const double length = readNumber<double>("Длина (км): ", 0.001, 10000.0);
    const int diameter = readNumber<int>("Диаметр (мм): ", 1, 3000);
    const bool repair = readBool("Труба в ремонте?");

    const int id = nextObjectId_++;
    pipes_.emplace(id, Pipe(id, name, length, diameter, repair));
    std::cout << "Труба добавлена. ID: " << id << '\n';
    logAction("Добавлена труба ID " + std::to_string(id) + ".");
}

void Manager::addStation()
{
    if (nextObjectId_ == std::numeric_limits<int>::max())
    {
        std::cout << "Свободные ID закончились.\n";
        logAction("Добавление КС невозможно: исчерпаны ID.");
        return;
    }

    const std::string name = readNonEmptyString("Название КС: ");
    const int total = readNumber<int>("Количество цехов: ", 1, 1000);
    const int active = readNumber<int>("Количество работающих цехов: ", 0, total);
    const int stationClass = readNumber<int>("Класс станции (1-5): ", 1, 5);

    const int id = nextObjectId_++;
    stations_.emplace(id, CompressorStation(id, name, total, active, stationClass));
    std::cout << "КС добавлена. ID: " << id << '\n';
    logAction("Добавлена КС ID " + std::to_string(id) + ".");
}

void Manager::showAll() const
{
    if (pipes_.empty() && stations_.empty())
    {
        std::cout << "Объектов нет.\n";
        logAction("Просмотр: объектов нет.");
        return;
    }

    for (const auto &[id, pipe] : pipes_)
        pipe.print();
    for (const auto &[id, station] : stations_)
        station.print();

    logAction("Просмотр всех объектов. Труб: " + std::to_string(pipes_.size()) +
              ", КС: " + std::to_string(stations_.size()) + ".");
}

std::unordered_set<int> Manager::findPipes() const
{
    std::unordered_set<int> found;
    const int filter = readNumber<int>(
        "1. По названию\n2. По признаку ремонта\nВыберите фильтр: ", 1, 2);

    if (filter == 1)
    {
        const std::string name = readNonEmptyString("Введите название или его часть: ");
        for (const auto &[id, pipe] : pipes_)
            if (pipe.getName().find(name) != std::string::npos)
                found.insert(id);
        logAction("Поиск труб по названию «" + name + "». Найдено: " +
                  std::to_string(found.size()) + ".");
    }
    else
    {
        const bool repair = readBool("Искать трубы в ремонте?");
        for (const auto &[id, pipe] : pipes_)
            if (pipe.isUnderRepair() == repair)
                found.insert(id);
        logAction(std::string("Поиск труб по ремонту: ") +
                  (repair ? "да" : "нет") + ". Найдено: " +
                  std::to_string(found.size()) + ".");
    }
    return found;
}

std::unordered_set<int> Manager::findStations() const
{
    std::unordered_set<int> found;
    const int filter = readNumber<int>(
        "1. По названию\n2. По проценту незадействованных цехов\nВыберите фильтр: ",
        1, 2);

    if (filter == 1)
    {
        const std::string name = readNonEmptyString("Введите название или его часть: ");
        for (const auto &[id, station] : stations_)
            if (station.getName().find(name) != std::string::npos)
                found.insert(id);
        logAction("Поиск КС по названию «" + name + "». Найдено: " +
                  std::to_string(found.size()) + ".");
    }
    else
    {
        double minPercent = 0.0;
        double maxPercent = 100.0;
        while (true)
        {
            minPercent = readNumber<double>("Минимальный процент (0-100): ", 0.0, 100.0);
            maxPercent = readNumber<double>("Максимальный процент (0-100): ", 0.0, 100.0);
            if (minPercent <= maxPercent)
                break;
            std::cout << "Минимум не может быть больше максимума.\n";
        }

        for (const auto &[id, station] : stations_)
        {
            const double percent = station.getUnusedPercent();
            if (percent >= minPercent && percent <= maxPercent)
                found.insert(id);
        }
        logAction("Поиск КС по проценту незадействованных цехов от " +
                  std::to_string(minPercent) + " до " + std::to_string(maxPercent) +
                  ". Найдено: " + std::to_string(found.size()) + ".");
    }
    return found;
}

std::unordered_set<int> Manager::selectObjects(
    const std::unordered_set<int> &found, const std::string &objectName) const
{
    const int mode = readNumber<int>(
        "1. Выбрать все найденные\n2. Выбрать по ID (0 - закончить выбор)\n"
        "0. Отмена\nВаш выбор: ",
        0, 2);

    if (mode == 0)
    {
        logAction("Выбор объектов отменён.");
        return {};
    }
    if (mode == 1)
    {
        logAction("Выбраны все найденные объекты. Количество: " +
                  std::to_string(found.size()) + ".");
        return found;
    }

    std::unordered_set<int> selected;
    while (true)
    {
        const int id = readId("Введите ID " + objectName + " (0 - закончить выбор): ");
        if (id == 0)
            break;
        if (!found.contains(id))
        {
            std::cout << "Объект с таким ID не входит в результаты поиска.\n";
            logAction("Отклонён ID " + std::to_string(id) + ": отсутствует в результатах.");
        }
        else if (!selected.insert(id).second)
        {
            std::cout << "Этот ID уже выбран.\n";
            logAction("Повторный выбор ID " + std::to_string(id) + ".");
        }
        else
        {
            std::cout << "ID " << id << " добавлен в выбор.\n";
            logAction("Выбран ID " + std::to_string(id) + ".");
        }
    }

    if (selected.empty())
        logAction("Выбор завершён без выбранных объектов.");
    else
        logAction("Выбор завершён. Количество объектов: " +
                  std::to_string(selected.size()) + ".");
    return selected;
}

std::string Manager::idsToString(const std::unordered_set<int> &ids) const
{
    std::string result;
    for (const int id : ids)
    {
        if (!result.empty())
            result += ", ";
        result += std::to_string(id);
    }
    return result;
}

void Manager::processPipes(const std::unordered_set<int> &found)
{
    if (found.empty())
    {
        std::cout << "Трубы не найдены.\n";
        return;
    }

    std::cout << "\nНайденные трубы: " << found.size() << '\n';
    for (const int id : found)
        pipes_.at(id).print();

    const int action = readNumber<int>(
        "1. Изменить признак ремонта\n2. Удалить\n0. Назад\nВыберите действие: ", 0, 2);
    if (action == 0)
    {
        logAction("Работа с найденными трубами отменена.");
        return;
    }
    logAction(action == 1 ? "Выбрано редактирование труб." : "Выбрано удаление труб.");

    const auto selected = selectObjects(found, "трубы");
    if (selected.empty())
        return;

    if (action == 1)
    {
        const bool repair = readBool("Установить признак «в ремонте»?");
        for (const int id : selected)
        {
            Pipe &pipe = pipes_.at(id);
            pipe.setUnderRepair(repair);
        }
        logAction("Изменён признак ремонта труб. ID: " + idsToString(selected) + ".");
        std::cout << "Изменено труб: " << selected.size() << '\n';
    }
    else
    {
        for (const int id : selected)
            pipes_.erase(id);
        logAction("Удалены трубы. ID: " + idsToString(selected) + ".");
        std::cout << "Удалено труб: " << selected.size() << '\n';
    }
}

void Manager::processStations(const std::unordered_set<int> &found)
{
    if (found.empty())
    {
        std::cout << "КС не найдены.\n";
        return;
    }

    std::cout << "\nНайденные КС: " << found.size() << '\n';
    for (const int id : found)
        stations_.at(id).print();

    const int action = readNumber<int>(
        "1. Изменить состояние цехов\n2. Удалить\n0. Назад\nВыберите действие: ", 0, 2);
    if (action == 0)
    {
        logAction("Работа с найденными КС отменена.");
        return;
    }
    logAction(action == 1 ? "Выбрано редактирование КС." : "Выбрано удаление КС.");

    const auto selected = selectObjects(found, "КС");
    if (selected.empty())
        return;

    if (action == 1)
    {
        const int operation = readNumber<int>(
            "1. Запустить по одному цеху\n2. Остановить по одному цеху\nВыберите: ", 1, 2);
        int changed = 0;
        for (const int id : selected)
        {
            CompressorStation &station = stations_.at(id);
            const bool success = operation == 1
                                     ? station.startShop()
                                     : station.stopShop();
            if (success)
                ++changed;
        }
        logAction("Изменено состояние цехов КС. ID: " + idsToString(selected) +
                  ". Успешно изменено: " + std::to_string(changed) + ".");
        std::cout << "Изменено станций: " << changed << '\n';
    }
    else
    {
        for (const int id : selected)
            stations_.erase(id);
        logAction("Удалены КС. ID: " + idsToString(selected) + ".");
        std::cout << "Удалено КС: " << selected.size() << '\n';
    }
}

void Manager::managePipes()
{
    if (pipes_.empty())
    {
        std::cout << "Труб нет.\n";
        logAction("Поиск труб невозможен: коллекция пуста.");
        return;
    }
    processPipes(findPipes());
}

void Manager::manageStations()
{
    if (stations_.empty())
    {
        std::cout << "КС нет.\n";
        logAction("Поиск КС невозможен: коллекция пуста.");
        return;
    }
    processStations(findStations());
}

void Manager::save() const
{
    const std::string fileName = readNonEmptyString("Имя файла для сохранения: ");
    std::ofstream file(fileName);
    if (!file)
    {
        std::cout << "Не удалось открыть файл для записи.\n";
        logAction("Ошибка открытия файла для сохранения: " + fileName + ".");
        return;
    }

    file << "NEXT_ID\n"
         << nextObjectId_ << '\n';
    for (const auto &[id, pipe] : pipes_)
    {
        file << "PIPE\n";
        pipe.save(file);
    }
    for (const auto &[id, station] : stations_)
    {
        file << "STATION\n";
        station.save(file);
    }

    file.flush();
    const bool saved = static_cast<bool>(file);
    file.close();
    if (!saved || file.fail())
    {
        std::cout << "Ошибка при записи файла.\n";
        logAction("Ошибка записи файла: " + fileName + ".");
        return;
    }

    std::cout << "Данные сохранены.\n";
    logAction("Данные сохранены в файл «" + fileName + "». Труб: " +
              std::to_string(pipes_.size()) + ", КС: " +
              std::to_string(stations_.size()) + ".");
}

void Manager::load()
{
    const std::string fileName = readNonEmptyString("Имя файла для загрузки: ");
    std::ifstream file(fileName);
    if (!file)
    {
        std::cout << "Не удалось открыть файл.\n";
        logAction("Ошибка открытия файла для загрузки: " + fileName + ".");
        return;
    }

    std::unordered_map<int, Pipe> newPipes;
    std::unordered_map<int, CompressorStation> newStations;
    std::unordered_set<int> allIds;
    std::string header;
    int maxId = 0;
    int savedNextId = 1;
    bool hasNextId = false;
    bool hasRecords = false;
    bool parseOk = true;

    while (std::getline(file, header))
    {
        if (!header.empty() && header.back() == '\r')
            header.pop_back();

        if (header == "NEXT_ID" && !hasNextId && !hasRecords)
        {
            std::string line;
            if (!std::getline(file, line))
            {
                parseOk = false;
                break;
            }
            std::istringstream input(line);
            std::string extra;
            if (!(input >> savedNextId) || (input >> extra) || savedNextId <= 0)
            {
                parseOk = false;
                break;
            }
            hasNextId = true;
        }
        else if (header == "PIPE")
        {
            Pipe pipe;
            if (!pipe.load(file) || !allIds.insert(pipe.getId()).second)
            {
                parseOk = false;
                break;
            }
            maxId = std::max(maxId, pipe.getId());
            newPipes.emplace(pipe.getId(), std::move(pipe));
            hasRecords = true;
        }
        else if (header == "STATION")
        {
            CompressorStation station;
            if (!station.load(file) || !allIds.insert(station.getId()).second)
            {
                parseOk = false;
                break;
            }
            maxId = std::max(maxId, station.getId());
            newStations.emplace(station.getId(), std::move(station));
            hasRecords = true;
        }
        else
        {
            parseOk = false;
            break;
        }
    }

    const bool fileError = file.bad();
    const bool validNextId = hasNextId && savedNextId > maxId;
    const bool validLegacyId = !hasNextId && maxId < std::numeric_limits<int>::max();
    const bool validFile = parseOk && !fileError && (hasNextId || hasRecords) &&
                           (hasNextId ? validNextId : validLegacyId);

    if (!validFile)
    {
        std::cout << "Файл содержит некорректные данные. Текущие объекты не изменены.\n";
        logAction("Загрузка отклонена: некорректный файл «" + fileName + "». ");
        return;
    }

    pipes_ = std::move(newPipes);
    stations_ = std::move(newStations);
    nextObjectId_ = hasNextId ? savedNextId : maxId + 1;
    std::cout << "Данные загружены.\n";
    logAction("Данные загружены из «" + fileName + "». Труб: " +
              std::to_string(pipes_.size()) + ", КС: " +
              std::to_string(stations_.size()) + ".");
}

void Manager::run()
{
    logAction("Запуск программы.");
    while (true)
    {
        printMenu();
        const int choice = readNumber<int>("Выберите пункт: ", 0, 7);
        logAction("Выбран пункт меню: " + std::to_string(choice) + ".");

        switch (choice)
        {
        case 1:
            addPipe();
            break;
        case 2:
            addStation();
            break;
        case 3:
            showAll();
            break;
        case 4:
            managePipes();
            break;
        case 5:
            manageStations();
            break;
        case 6:
            save();
            break;
        case 7:
            load();
            break;
        case 0:
            logAction("Завершение программы.");
            return;
        }
    }
}
