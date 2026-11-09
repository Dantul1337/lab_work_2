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

struct Pipe
{
    uint64_t id = 0;
    std::string name;
    double length = 0.0;
    int diameter = 0;
    bool underRepair = false;
};

struct CompressorStation
{
    uint64_t id = 0;
    std::string name;
    int totalShops = 0;
    int activeShops = 0;
    int stationClass = 1;
};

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

void printPipe(const Pipe &pipe)
{
    std::cout << "--- Труба ---\n"
              << "ID: " << pipe.id << "\n"
              << "Название: " << pipe.name << "\n"
              << "Длина: " << pipe.length << " км\n"
              << "Диаметр: " << pipe.diameter << " мм\n"
              << "В ремонте: " << (pipe.underRepair ? "да" : "нет") << "\n";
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

void printStation(const CompressorStation &station)
{
    std::cout << "--- КС ---\n"
              << "ID: " << station.id << "\n"
              << "Название: " << station.name << "\n"
              << "Цехов всего: " << station.totalShops << "\n"
              << "Цехов в работе: " << station.activeShops << "\n"
              << "Класс станции: " << station.stationClass << "\n";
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

void editStation(CompressorStation& station)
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

bool editPipeById(std::vector<Pipe> &pipes, uint64_t id)
{
    for (Pipe &pipe : pipes)
    {
        if (pipe.id == id)
        {
            editPipe(pipe);
            return true;
        }
    }
    return false;
}

bool editStationById(std::vector<CompressorStation> &stations, uint64_t id)
{
    for (CompressorStation &station : stations)
    {
        if (station.id == id)
        {
            editStation(station);
            return true;
        }
    }
    return false;
}

// Поиск трубы по названию
std::vector<uint64_t> searchPipesByName(const std::vector<Pipe> &pipes, const std::string &name)
{
    std::vector<uint64_t> result;
    for (const Pipe &pipe : pipes)
    {
        if (pipe.name.find(name) != std::string::npos)
        {
            result.push_back(pipe.id);
        }
    }
    return result;
}

// Поиск трубы по признаку ремонта
std::vector<uint64_t> searchPipesByRepair(const std::vector<Pipe> &pipes, bool underRepair)
{
    std::vector<uint64_t> result;
    for (const Pipe &pipe : pipes)
    {
        if (pipe.underRepair == underRepair)
        {
            result.push_back(pipe.id);
        }
    }
    return result;
}

// Поиск КС по названию
std::vector<uint64_t> searchStationsByName(const std::vector<CompressorStation> &stations, const std::string &name)
{
    std::vector<uint64_t> result;
    for (const CompressorStation &station : stations)
    {
        if (station.name.find(name) != std::string::npos)
        {
            result.push_back(station.id);
        }
    }
    return result;
}

// Поиск КС по проценту незадействованных цехов
std::vector<uint64_t> searchStationsByUnusedPercent(
    const std::vector<CompressorStation> &stations, double minPercent, double maxPercent)
{
    std::vector<uint64_t> result;
    for (const CompressorStation &station : stations)
    {
        double unusedPercent = (station.totalShops - station.activeShops) * 100.0 / station.totalShops;
        if (unusedPercent >= minPercent && unusedPercent <= maxPercent)
        {
            result.push_back(station.id);
        }
    }
    return result;
}

void printPipesByIds(const std::vector<Pipe> &pipes, const std::vector<uint64_t> &ids)
{
    if (ids.empty())
    {
        std::cout << "Трубы не найдены.\n";
        return;
    }
    for (const Pipe &pipe : pipes)
    {
        for (uint64_t id : ids)
        {
            if (pipe.id == id)
            {
                printPipe(pipe);
                break;
            }
        }
    }
}

void printStationsByIds(const std::vector<CompressorStation> &stations, const std::vector<uint64_t> &ids)
{
    if (ids.empty())
    {
        std::cout << "КС не найдены.\n";
        return;
    }
    for (const CompressorStation &station : stations)
    {
        for (uint64_t id : ids)
        {
            if (station.id == id)
            {
                printStation(station);
                break;
            }
        }
    }
}

std::vector<uint64_t> findPipesForBatch(const std::vector<Pipe> &pipes)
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

void batchEditPipes(std::vector<Pipe> &pipes, const std::vector<uint64_t> &found)
{
    std::vector<uint64_t> selected = choosePipeIds(found);
    if (selected.empty())
        return;
    for (Pipe &pipe : pipes)
    {
        if (std::find(selected.begin(), selected.end(), pipe.id) != selected.end())
        {
            std::cout << "\nРедактирование трубы ID: " << pipe.id << "\n";
            editPipe(pipe);
        }
    }
    std::cout << "Пакетное редактирование завершено.\n";
    logAction("Пакетное редактирование труб. Количество: " + std::to_string(selected.size()));
}

void batchDeletePipes(std::vector<Pipe> &pipes, const std::vector<uint64_t> &found)
{
    std::vector<uint64_t> selected = choosePipeIds(found);
    if (selected.empty())
        return;
    size_t oldSize = pipes.size();
    pipes.erase(
        std::remove_if(
            pipes.begin(),
            pipes.end(),
            [&selected](const Pipe &pipe)
            {
                return std::find(
                           selected.begin(),
                           selected.end(),
                           pipe.id) != selected.end();
            }),
        pipes.end());
    logAction("Пакетное удаление труб. Удалено: " + std::to_string(oldSize - pipes.size()));
    std::cout << "Удалено труб: " << oldSize - pipes.size() << "\n";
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

void savePipe(std::ofstream &file, const Pipe &pipe)
{
    file << pipe.name << "\n"
         << pipe.id << " " << pipe.length << " " << pipe.diameter << " " << pipe.underRepair << "\n";
}

void saveStation(std::ofstream &file, const CompressorStation &station)
{
    file << station.name << "\n"
         << station.id << " " << station.totalShops << " " << station.activeShops << " "
         << station.stationClass << "\n";
}

bool saveToFile(const std::string &fileName, const std::vector<Pipe> &pipes, const std::vector<CompressorStation> &stations)
{
    std::ofstream file(fileName);
    if (!file)
    {
        return false;
    }
    file << "NEXT_ID\n"
         << nextObjectId << "\n";
    for (const Pipe &pipe : pipes)
    {
        file << "PIPE\n";
        savePipe(file, pipe);
    }
    for (const CompressorStation &station : stations)
    {
        file << "STATION\n";
        saveStation(file, station);
    }
    return file.good();
}

bool loadPipe(std::ifstream &file, Pipe &pipe)
{
    std::string numbers;
    if (!std::getline(file, pipe.name) || pipe.name.empty() || !std::getline(file, numbers))
    {
        return false;
    }
    std::istringstream stream(numbers);
    int repair;
    if (!(stream >> pipe.id >> pipe.length >> pipe.diameter >> repair))
    {
        return false;
    }
    pipe.underRepair = (repair == 1);
    return pipe.id > 0 && pipe.length > 0 && pipe.diameter > 0 && (repair == 0 || repair == 1);
}

bool loadStation(std::ifstream &file, CompressorStation &station)
{
    std::string numbers;
    if (!std::getline(file, station.name) || station.name.empty() || !std::getline(file, numbers))
    {
        return false;
    }
    std::istringstream stream(numbers);
    if (!(stream >> station.id >> station.totalShops >> station.activeShops >> station.stationClass))
    {
        return false;
    }
    return station.id > 0 && station.totalShops >= 1 && station.activeShops >= 0 && station.activeShops <= station.totalShops && station.stationClass >= 1 && station.stationClass <= 5;
}

bool loadFromFile(
    const std::string &fileName,
    std::vector<Pipe> &pipes,
    std::vector<CompressorStation> &stations)
{
    std::ifstream file(fileName);

    if (!file)
        return false;

    std::vector<Pipe> newPipes;
    std::vector<CompressorStation> newStations;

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

            if (!loadPipe(file, pipe))
                return false;

            for (const Pipe &existing : newPipes)
            {
                if (existing.id == pipe.id)
                    return false;
            }

            for (const CompressorStation &existing : newStations)
            {
                if (existing.id == pipe.id)
                    return false;
            }

            if (pipe.id > maxId)
                maxId = pipe.id;

            newPipes.push_back(pipe);
        }
        else if (header == "STATION")
        {
            CompressorStation station;

            if (!loadStation(file, station))
                return false;

            for (const Pipe &existing : newPipes)
            {
                if (existing.id == station.id)
                    return false;
            }

            for (const CompressorStation &existing : newStations)
            {
                if (existing.id == station.id)
                    return false;
            }

            if (station.id > maxId)
                maxId = station.id;

            newStations.push_back(station);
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
    std::vector<Pipe> pipes;
    std::vector<CompressorStation> stations;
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
            pipes.push_back(pipe);
            logAction("Добавлена труба ID: " + std::to_string(pipe.id));
            std::cout << "Труба добавлена. ID: "
                      << pipe.id << "\n";
            break;
        }
        case 2:
        {
            CompressorStation station = readStation();
            stations.push_back(station);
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
            for (const Pipe &pipe : pipes)
                printPipe(pipe);
            for (const CompressorStation &station : stations)
                printStation(station);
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
            auto it = std::find_if(
                pipes.begin(), pipes.end(),
                [id](const Pipe &pipe)
                {
                    return pipe.id == id;
                });
            if (it != pipes.end())
            {
                pipes.erase(it);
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
            auto it = std::find_if(
                stations.begin(), stations.end(),
                [id](const CompressorStation &station)
                {
                    return station.id == id;
                });
            if (it != stations.end())
            {
                stations.erase(it);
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