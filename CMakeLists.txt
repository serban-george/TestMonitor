cmake_minimum_required(VERSION 3.20)

project(TestMonitor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Executabil configurat fara fereastra de consola (WIN32)
add_executable(TestMonitor WIN32
        src/main.cpp
        src/Config.cpp
        src/Logger.cpp
        src/Utils.cpp
        src/FileMonitor.cpp
        src/BatchRunner.cpp
        src/Debouncer.cpp
        src/FileLocker.cpp
)

target_include_directories(TestMonitor PRIVATE
        src
)

if(WIN32)
    target_link_libraries(TestMonitor PRIVATE
            kernel32
    )
endif()

# Configurari pentru MSVC (Visual Studio) - compatibilitate Windows XP + legare statica DLL-uri
if(MSVC)
    # Incorporeaza MSVCP140.dll si VCRUNTIME140.dll direct in executabil (comutare /MD -> /MT)
    set_property(TARGET TestMonitor PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

    target_link_options(TestMonitor PRIVATE
            /ENTRY:mainCRTStartup
            /SUBSYSTEM:WINDOWS,5.01
    )
endif()

# Configurari pentru MinGW - compatibilitate Windows XP (0x0501)
if(MINGW)
    target_compile_definitions(TestMonitor PRIVATE
            WINVER=0x0501
            _WIN32_WINNT=0x0501
    )

    # Legare statica completa (-static include si pthreads, eliminand dependentele DLL)
    target_link_options(TestMonitor PRIVATE
            -static
            -static-libgcc
            -static-libstdc++
            -mwindows
    )
endif()