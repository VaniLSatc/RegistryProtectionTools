cmake_minimum_required(VERSION 3.20)
project(RegistryProtectionTools VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBPQXX REQUIRED libpqxx)

add_executable(${PROJECT_NAME}
    src/main.cpp

    src/app/ApplicationContext.cpp

    src/infrastructure/Config.cpp
    src/infrastructure/DbConnection.cpp
    src/infrastructure/SqlFileLoader.cpp
    src/infrastructure/DatabaseGateway.cpp
    src/infrastructure/Logger.cpp

    src/repository/ProtectionToolRepository.cpp

    src/service/ProtectionToolService.cpp

    src/ui/MainWindow.cpp
    src/ui/ToolFormDialog.cpp
    src/ui/ToolDetailsWidget.cpp
    src/ui/models/ProtectionToolTableModel.cpp
    
    src/repository/UserRepository.cpp

    src/service/AuthService.cpp
    src/service/UserAdminService.cpp

    src/ui/LoginDialog.cpp
    src/ui/UserAdminDialog.cpp
    src/ui/LoginDialog.cpp
    src/ui/UserAdminDialog.cpp
    src/ui/CreateUserDialog.cpp
    src/ui/ChangePasswordDialog.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    src
    ${LIBPQXX_INCLUDE_DIRS}
)

target_link_directories(${PROJECT_NAME} PRIVATE
    ${LIBPQXX_LIBRARY_DIRS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Widgets
    ${LIBPQXX_LIBRARIES}
)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
