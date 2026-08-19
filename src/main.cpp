#include <iostream>

#include "Config.h"
#include "Logger.h"
#include "Utils.h"
#include "FileMonitor.h"
#include "BatchRunner.h"
#include "Debouncer.h"
#include "FileLocker.h"

int main()
{
    // Directorul executabilului
    std::string exeDir = Utils::getExecutableDirectory();

    // Config.ini
    std::string configPath = Utils::joinPath(exeDir, "config.ini");

    Config config;

    if (!config.load(configPath))
    {
        std::cout << "ERROR: Cannot load config.ini" << std::endl;
        return 1;
    }

    // Creează folderul Logs dacă nu există
    std::string logDir = Utils::joinPath(exeDir, "Logs");

    if (!Utils::directoryExists(logDir))
    {
        if (!Utils::createDirectory(logDir))
        {
            std::cout << "ERROR: Cannot create Logs directory." << std::endl;
            return 1;
        }
    }

    // Calea către log
    std::string logPath =
            Utils::joinPath(
                    exeDir,
                    config.getString("LogFile"));

    Logger logger;

    if (!logger.open(logPath))
    {
        std::cout << "ERROR: Cannot open log file." << std::endl;
        return 1;
    }

    // Batch runner
    BatchRunner batchRunner(
            config.getString("BatchFile"),
            &logger);

    // Debouncer
    Debouncer debouncer(
            config.getInt("DebounceMs"));

    // File locker
    FileLocker locker(
            config.getInt("RetryCount"),
            config.getInt("RetryDelayMs"),
            &logger);

    // Monitor
    FileMonitor monitor(
            config.getString("WatchFolder"),
            config.getString("WatchPattern"),
            config.getBool("WatchSubdirectories"),
            &logger);

    // Callback la modificarea fișierului
    monitor.setCallback([&](const std::string& file)
    {
        logger.info("Change detected: " + file);

        debouncer.trigger(file,
            [&](const std::string& file)
            {
                logger.info("Debounce expired: " + file);

                if (locker.waitUntilReleased(file))
                {
                    batchRunner.run();
                }
                else
                {
                    logger.error("File was not released in time: " + file);
                }
            });
    });

    // Pornire monitorizare
    monitor.start();

    logger.info("========================================");
    logger.info("Monitor started");
    logger.info("Executable directory: " + exeDir);

    logger.info("Configuration:");
    logger.info("WatchFolder = " + config.getString("WatchFolder"));
    logger.info("WatchPattern = " + config.getString("WatchPattern"));
    logger.info("WatchSubdirectories = " + config.getString("WatchSubdirectories"));
    logger.info("BatchFile = " + config.getString("BatchFile"));
    logger.info("LogFile = " + config.getString("LogFile"));
    logger.info("DebounceMs = " + config.getString("DebounceMs"));
    logger.info("RetryCount = " + config.getString("RetryCount"));
    logger.info("RetryDelayMs = " + config.getString("RetryDelayMs"));

    logger.info("Initialization completed successfully.");
    logger.info("========================================");




    logger.info("Monitor stopped.");

    while (true) {
        Sleep(1000);
    }
}