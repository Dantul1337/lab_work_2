#include "Manager.h"
#include "utils.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    std::ofstream logFile("action.log", std::ios::app);
    redirect_output_wrapper logRedirect(std::cerr);
    if (logFile)
        logRedirect.redirect(logFile);
    else
        std::cout << "Не удалось открыть action.log. Логирование останется в консоли.\n";

    try
    {
        Manager manager;
        manager.run();
    }
    catch (const std::runtime_error &error)
    {
        std::cout << '\n'
                  << error.what() << '\n';
        logAction("Программа завершена: " + std::string(error.what()));
    }

    return 0;
}
