#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <windows.h>
#include <cstdint>
#include <limits>
#include <vector>
#include <algorithm>
#include <cctype>
#include <unordered_map>
#include "Pipe.h"
#include "CompressorStation.h"

uint64_t nextObjectId = 1;

uint64_t generateId()
{
    return nextObjectId++;
}

void logAction(const std::string &action)
{
    std::ofstream logFile("action.log", std::ios::app);
    if (!logFile)
    {
        std::cout << "Не удалось открыть файл журнала!\n";
        return;
    }
    logFile << action << "\n";
}

std::string readLine()
{
    std::string line;
    while (true)
    {
        if (std::getline(std::cin, line))
        {
            return line;
        }
        std::cout << "\nОшибка ввода! Пожалуйста, повторите попытку: ";
        std::cin.clear();
        // std::cin.ignore(10000, '\n');
    }
}

std::string readNonEmptyString(const std::string &prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::string line = readLine();
        if (!line.empty())
        {
            return line;
        }
        std::cout << "Строка не должна быть пустой!\n";
    }
}

int readInt(const std::string &prompt, int min, int max)
{
    while (true)
    {
        std::cout << prompt;
        std::string line = readLine();
        try
        {
            size_t pos = 0;
            int value = std::stoi(line, &pos);
            if (pos == line.size() && value >= min && value <= max)
            {
                return value;
            }
        }
        catch (...)
        {
        }
        std::cout << "Неверный ввод! Введите целое число от " << min << " до " << max << "\n";
    }
}

uint64_t readId(const std::string &prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::string line = readLine();
        bool isNumber = !line.empty() && std::all_of(line.begin(), line.end(), [](unsigned char c)
                                                     { return std::isdigit(c); });
        if (isNumber)
        {
            try
            {
                size_t pos = 0;
                uint64_t id = std::stoull(line, &pos);
                if (pos == line.size() && id > 0)
                {
                    return id;
                }
            }
            catch (...)
            {
            }
        }
        std::cout << "Некорректный ID!\n";
    }
}

double readDouble(const std::string &prompt, double min, double max)
{
    while (true)
    {
        std::cout << prompt;
        std::string line = readLine();
        try
        {
            size_t pos = 0;
            double value = std::stod(line, &pos);
            if (pos == line.size() && value >= min && value <= max)
            {
                return value;
            }
        }
        catch (...)
        {
        }
        std::cout << "Неверный ввод! Введите число от " << min << " до " << max << "\n";
    }
}

bool readBool(const std::string &prompt)
{
    while (true)
    {
        std::cout << prompt << " (y/n): ";
        std::string line = readLine();
        if (line == "y" || line == "Y")
        {
            return true;
        }
        if (line == "n" || line == "N")
        {
            return false;
        }
        std::cout << "Неверный ввод! Введите y или n\n";
    }
}

Pipe readPipe()
{
    Pipe pipe;
    pipe.name = readNonEmptyString("Название участка: ");
    pipe.length = readDouble("Длина (км): ", 0.001, 10000);
    pipe.diameter = readInt("Диаметр (мм): ", 1, 3000);
    pipe.underRepair = readBool("Труба в ремонте?");
    pipe.id = generateId();
    return pipe;
}

void editPipe(Pipe &pipe)
{
    pipe.underRepair = readBool("Труба в ремонте?");
    std::cout << "Признак изменён.\n";
}

CompressorStation readStation()
{
    CompressorStation station;
    station.name = readNonEmptyString("Название КС: ");
    station.totalShops = readInt("Количество цехов: ", 1, 1000);
    station.activeShops = readInt("Количество цехов в работе: ", 0, station.totalShops);
    station.stationClass = readInt("Класс станции (1-5): ", 1, 5);
    station.id = generateId();
    return station;
}

void startShop(CompressorStation &station)
{
    if (station.activeShops >= station.totalShops)
    {
        std::cout << "Все цеха уже работают!\n";
    }
    else
    {
        ++station.activeShops;
        std::cout << "Цех запущен.\n";
    }
}

void stopShop(CompressorStation &station)
{
    if (station.activeShops <= 0)
    {
        std::cout << "Все цеха уже остановлены!\n";
    }
    else
    {
        --station.activeShops;
        std::cout << "Цех остановлен.\n";
    }
}

void editStation(CompressorStation &station)
{
    int choice = readInt("1 - запустить цех, 2 - остановить цех: ", 1, 2);
    if (choice == 1)
    {
        startShop(station);
        logAction("Выбрана команда запуска цеха КС ID: " + std::to_string(station.id));
    }
    else
    {
        stopShop(station);
        logAction("Выбрана команда остановки цеха КС ID: " + std::to_string(station.id));
    }
}

bool editPipeById(std::unordered_map<uint64_t, Pipe> &pipes, uint64_t id)
{
    auto it = pipes.find(id);
    if (it == pipes.end())
    {
        return false;
    }
    editPipe(it->second);
    return true;
}

bool editStationById(std::unordered_map<uint64_t, CompressorStation> &stations, uint64_t id)
{
    auto it = stations.find(id);
    if (it == stations.end())
    {
        return false;
    }
    editStation(it->second);
    return true;
}

// Поиск трубы по названию
std::vector<uint64_t> searchPipesByName(const std::unordered_map<uint64_t, Pipe> &pipes, const std::string &name)
{
    std::vector<uint64_t> result;
    for (const auto &item : pipes)
    {
        const Pipe &pipe = item.second;
        if (pipe.name.find(name) != std::string::npos)
        {
            result.push_back(pipe.id);
        }
    }
    return result;
}

// Поиск трубы по признаку ремонта
std::vector<uint64_t> searchPipesByRepair(const std::unordered_map<uint64_t, Pipe> &pipes, bool underRepair)
{
    std::vector<uint64_t> result;
    for (const auto &item : pipes)
    {
        const Pipe &pipe = item.second;
        if (pipe.underRepair == underRepair)
        {
            result.push_back(pipe.id);
        }
    }
    return result;
}

// Поиск КС по названию
std::vector<uint64_t> searchStationsByName(const std::unordered_map<uint64_t, CompressorStation> &stations, const std::string &name)
{
    std::vector<uint64_t> result;
    for (const auto &item : stations)
    {
        const CompressorStation &station = item.second;
        if (station.name.find(name) != std::string::npos)
        {
            result.push_back(station.id);
        }
    }
    return result;
}

// Поиск КС по проценту незадействованных цехов
std::vector<uint64_t> searchStationsByUnusedPercent(
    const std::unordered_map<uint64_t, CompressorStation> &stations, double minPercent, double maxPercent)
{
    std::vector<uint64_t> result;
    for (const auto &item : stations)
    {
        const CompressorStation &station = item.second;
        double unusedPercent = (station.totalShops - station.activeShops) * 100.0 / station.totalShops;
        if (unusedPercent >= minPercent && unusedPercent <= maxPercent)
        {
            result.push_back(station.id);
        }
    }
    return result;
}

void printPipesByIds(const std::unordered_map<uint64_t, Pipe> &pipes, const std::vector<uint64_t> &ids)
{
    if (ids.empty())
    {
        std::cout << "Трубы не найдены.\n";
        return;
    }
    for (uint64_t id : ids)
    {
        auto it = pipes.find(id);
        if (it != pipes.end())
        {
            it->second.print();
        }
    }
}

void printStationsByIds(const std::unordered_map<uint64_t, CompressorStation> &stations, const std::vector<uint64_t> &ids)
{
    if (ids.empty())
    {
        std::cout << "КС не найдены.\n";
        return;
    }
    for (uint64_t id : ids)
    {
        auto it = stations.find(id);
        if (it != stations.end())
        {
            it->second.print();
        }
    }
}

std::vector<uint64_t> findPipesForBatch(const std::unordered_map<uint64_t, Pipe> &pipes)
{
    std::cout << "\nПо какому фильтру искать трубы?\n"
              << "1. По названию\n"
              << "2. По признаку ремонта\n";
    int choice = readInt("Выберите фильтр: ", 1, 2);
    if (choice == 1)
    {
        std::string name = readNonEmptyString("Введите название трубы: ");
        return searchPipesByName(pipes, name);
    }
    else
    {
        bool underRepair = readBool("Искать трубы в ремонте?");
        return searchPipesByRepair(pipes, underRepair);
    }
}

std::vector<uint64_t> choosePipeIds(const std::vector<uint64_t> &found)
{
    if (found.empty())
    {
        std::cout << "Подходящих труб не найдено.\n";
        return {};
    }
    std::cout << "\nНайденные трубы:\n";
    std::cout << "1. Выбрать все найденные трубы\n"
              << "2. Выбрать трубы по ID\n";
    int choice = readInt("Ваш выбор: ", 1, 2);
    if (choice == 1)
    {
        return found;
    }
    int count = readInt("Сколько труб хотите выбрать? ", 1, static_cast<int>(found.size()));
    std::vector<uint64_t> selected;
    while (selected.size() < static_cast<size_t>(count))
    {
        uint64_t id = readId("Введите ID трубы: ");
        if (std::find(found.begin(), found.end(), id) == found.end())
        {
            std::cout << "Этой трубы нет среди найденных!\n";
        }
        else if (std::find(selected.begin(), selected.end(), id) != selected.end())
        {
            std::cout << "Эта труба уже выбрана!\n";
        }
        else
        {
            selected.push_back(id);
        }
    }
    return selected;
}

void batchEditPipes(std::unordered_map<uint64_t, Pipe> &pipes, const std::vector<uint64_t> &found)
{
    std::vector<uint64_t> selected = choosePipeIds(found);
    if (selected.empty())
        return;
    for (uint64_t id : selected)
    {
        auto it = pipes.find(id);
        if (it != pipes.end())
        {
            std::cout << "\nРедактирование трубы ID: " << id << "\n";
            editPipe(it->second);
        }
    }
    std::cout << "Пакетное редактирование завершено.\n";
    logAction("Пакетное редактирование труб. Количество: " + std::to_string(selected.size()));
}

void batchDeletePipes(std::unordered_map<uint64_t, Pipe> &pipes, const std::vector<uint64_t> &found)
{
    std::vector<uint64_t> selected = choosePipeIds(found);
    if (selected.empty())
        return;
    size_t deleted = 0;
    for (uint64_t id : selected)
    {
        deleted += pipes.erase(id);
    }
    logAction("Пакетное удаление труб. Удалено: " + std::to_string(deleted));
    std::cout << "Удалено труб: " << deleted << "\n";
}

void printMenu()
{
    std::cout << "\n===== МЕНЮ =====\n"
              << "1. Добавить трубу\n"
              << "2. Добавить КС\n"
              << "3. Просмотр всех объектов\n"
              << "4. Редактировать трубу\n"
              << "5. Редактировать КС\n"
              << "6. Удалить трубу\n"
              << "7. Удалить КС\n"
              << "8. Сохранить\n"
              << "9. Загрузить\n"
              << "10. Поиск труб по названию\n"
              << "11. Поиск труб по признаку ремонта\n"
              << "12. Поиск КС по названию\n"
              << "13. Поиск КС по проценту незадействованных цехов\n"
              << "14. Пакетное редактирование труб\n"
              << "15. Пакетное удаление труб\n"
              << "0. Выход\n";
}

bool saveToFile(const std::string &fileName, const std::unordered_map<uint64_t, Pipe> &pipes, const std::unordered_map<uint64_t, CompressorStation> &stations)
{
    std::ofstream file(fileName);
    if (!file)
    {
        return false;
    }
    file << "NEXT_ID\n"
         << nextObjectId << "\n";
    for (const auto &item : pipes)
    {
        file << "PIPE\n";
        item.second.save(file);
    }
    for (const auto &item : stations)
    {
        file << "STATION\n";
        item.second.save(file);
    }
    return file.good();
}

bool loadFromFile(
    const std::string &fileName,
    std::unordered_map<uint64_t, Pipe> &pipes,
    std::unordered_map<uint64_t, CompressorStation> &stations)
{
    std::ifstream file(fileName);

    if (!file)
        return false;

    std::unordered_map<uint64_t, Pipe> newPipes;
    std::unordered_map<uint64_t, CompressorStation> newStations;

    std::string header;

    uint64_t maxId = 0;
    uint64_t savedNextId = 1;
    bool hasNextId = false;

    while (std::getline(file, header))
    {
        if (header == "NEXT_ID" && !hasNextId)
        {
            std::string line;

            if (!std::getline(file, line))
                return false;

            std::istringstream stream(line);
            std::string extra;

            if (!(stream >> savedNextId) ||
                (stream >> extra) ||
                savedNextId == 0 ||
                savedNextId == std::numeric_limits<uint64_t>::max())
            {
                return false;
            }

            hasNextId = true;
        }
        else if (header == "PIPE")
        {
            Pipe pipe;

            if (!pipe.load(file))
                return false;

            if (newPipes.find(pipe.id) != newPipes.end() ||
                newStations.find(pipe.id) != newStations.end())
                return false;

            if (pipe.id > maxId)
                maxId = pipe.id;

            newPipes.emplace(pipe.id, pipe);
        }
        else if (header == "STATION")
        {
            CompressorStation station;

            if (!station.load(file))
                return false;

            if (newPipes.find(station.id) != newPipes.end() ||
                newStations.find(station.id) != newStations.end())
                return false;

            if (station.id > maxId)
                maxId = station.id;

            newStations.emplace(station.id, station);
        }
        else
        {
            return false;
        }
    }

    if (file.bad() ||
        maxId == std::numeric_limits<uint64_t>::max())
    {
        return false;
    }

    if (hasNextId && savedNextId <= maxId)
        return false;

    pipes = newPipes;
    stations = newStations;

    nextObjectId = hasNextId
                       ? savedNextId
                       : maxId + 1;

    return true;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    std::unordered_map<uint64_t, Pipe> pipes;
    std::unordered_map<uint64_t, CompressorStation> stations;
    while (true)
    {
        printMenu();
        int choice = readInt("Выберите пункт: ", 0, 15);
        logAction("Выбран пункт главного меню: " + std::to_string(choice));
        switch (choice)
        {
        case 1:
        {
            Pipe pipe = readPipe();
            pipes.emplace(pipe.id, pipe);
            logAction("Добавлена труба ID: " + std::to_string(pipe.id));
            std::cout << "Труба добавлена. ID: "
                      << pipe.id << "\n";
            break;
        }
        case 2:
        {
            CompressorStation station = readStation();
            stations.emplace(station.id, station);
            logAction("Добавлена КС ID: " + std::to_string(station.id));
            std::cout << "КС добавлена. ID: "
                      << station.id << "\n";
            break;
        }
        case 3:
        {
            if (pipes.empty() && stations.empty())
            {
                std::cout << "Объектов нет.\n";
                break;
            }
            for (const auto &item : pipes)
                item.second.print();
            for (const auto &item : stations)
                item.second.print();
            break;
        }
        case 4:
        {
            uint64_t id = readId("Введите ID трубы: ");
            if (editPipeById(pipes, id))
            {
                logAction("Отредактирована труба ID: " + std::to_string(id));
            }
            else
            {
                std::cout << "Труба не найдена.\n";
            }
            break;
        }
        case 5:
        {
            uint64_t id = readId("Введите ID КС: ");
            if (editStationById(stations, id))
            {
                logAction("Отредактирована КС ID: " + std::to_string(id));
            }
            else
            {
                std::cout << "КС не найдена.\n";
            }
            break;
        }
        case 6:
        {
            uint64_t id = readId("Введите ID трубы: ");
            if (pipes.erase(id))
            {
                logAction("Удалена труба ID: " + std::to_string(id));
                std::cout << "Труба удалена.\n";
            }
            else
            {
                std::cout << "Труба не найдена.\n";
            }
            break;
        }
        case 7:
        {
            uint64_t id = readId("Введите ID КС: ");
            if (stations.erase(id))
            {
                logAction("Удалена КС ID: " + std::to_string(id));
                std::cout << "КС удалена.\n";
            }
            else
            {
                std::cout << "КС не найдена.\n";
            }
            break;
        }
        case 8:
        {
            std::string fileName = readNonEmptyString("Имя файла для сохранения: ");
            logAction("Сохранение в файл: " + fileName);
            if (saveToFile(fileName, pipes, stations))
                std::cout << "Данные сохранены.\n";
            else
                std::cout << "Ошибка сохранения.\n";
            break;
        }
        case 9:
        {
            std::string fileName = readNonEmptyString("Имя файла для загрузки: ");
            logAction("Загрузка из файла: " + fileName);
            if (loadFromFile(fileName, pipes, stations))
                std::cout << "Данные загружены.\n";
            else
                std::cout << "Ошибка загрузки файла.\n";
            break;
        }
        case 10:
        {
            std::string name = readNonEmptyString("Введите название или его часть: ");
            std::vector<uint64_t> found = searchPipesByName(pipes, name);
            logAction("Поиск труб по названию: " + name);
            printPipesByIds(pipes, found);
            break;
        }
        case 11:
        {
            bool underRepair = readBool("Искать трубы в ремонте?");
            std::vector<uint64_t> found = searchPipesByRepair(pipes, underRepair);
            logAction(std::string("Поиск труб по ремонту: ") + (underRepair ? "да" : "нет"));
            printPipesByIds(pipes, found);
            break;
        }
        case 12:
        {
            std::string name = readNonEmptyString("Введите название или его часть: ");
            std::vector<uint64_t> found = searchStationsByName(stations, name);
            logAction("Поиск КС по названию: " + name);
            printStationsByIds(stations, found);
            break;
        }
        case 13:
        {
            double minPercent;
            double maxPercent;
            while (true)
            {
                minPercent = readDouble("Минимальный процент (0-100): ", 0, 100);
                maxPercent = readDouble("Максимальный процент (0-100): ", 0, 100);
                if (minPercent <= maxPercent)
                    break;
                std::cout << "Минимальный процент не может "
                             "быть больше максимального!\n";
            }
            std::vector<uint64_t> found = searchStationsByUnusedPercent(stations, minPercent, maxPercent);
            printStationsByIds(stations, found);
            logAction("Поиск КС по проценту незадействованных цехов");
            break;
        }
        case 14:
        {
            std::vector<uint64_t> found = findPipesForBatch(pipes);
            batchEditPipes(pipes, found);
            break;
        }
        case 15:
        {
            std::vector<uint64_t> found = findPipesForBatch(pipes);
            batchDeletePipes(pipes, found);
            break;
        }
        case 0:
            return 0;
        }
    }
}