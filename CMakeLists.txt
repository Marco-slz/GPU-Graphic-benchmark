# Defines the CMake project, C++ language standard, Qt and OpenCL dependencies, application source/resource manifest, include paths, linked libraries, platform bundle properties, and install destinations.
cmake_minimum_required(VERSION 3.16)

project(test VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS 
    Widgets
    Sql
    OpenGL
    OpenGLWidgets
)
find_package(OpenCL REQUIRED)


qt_standard_project_setup()

qt_add_executable(test
    src/main.cpp
    src/backend/devices/device.cpp
    src/backend/devices/device.h
    src/backend/devices/gpu.cpp
    src/backend/devices/gpu.h
    src/backend/database_management/database_management.cpp
    src/backend/database_management/database_management.h
    src/backend/backend.cpp
    src/backend/backend.h
    src/backend/qt_conversions.h
    src/backend/gpu_scanner/gpu_scanner.cpp
    src/backend/gpu_scanner/gpu_scanner.h
    src/backend/gpu_benchmark/benchmark.h
    src/backend/gpu_benchmark/benchmark.cpp
    src/backend/gpu_benchmark/benchmark_test.h
    src/backend/gpu_benchmark/benchmark_test.cpp
    src/backend/gpu_benchmark/sphere_test_result.h
    src/backend/gpu_benchmark/memory_bandwidth_benchmark.h
    src/backend/gpu_benchmark/memory_bandwidth_benchmark.cpp
    src/backend/test/test.h
    src/backend/test/test.cpp
    src/gui/main_window/main_window.cpp
    src/gui/main_window/main_window.h
    src/gui/components/image_label.cpp
    src/gui/components/image_label.h
    src/gui/components/message_dialog.h
    src/gui/components/slider.h 
    src/gui/components/slider.cpp
    src/gui/sidebar/sidebar.cpp
    src/gui/sidebar/sidebar.h
    src/gui/sections/sections.cpp
    src/gui/sections/sections.h
    src/gui/sections/gpu_section/gpu_section.cpp
    src/gui/sections/gpu_section/gpu_section.h
    src/gui/sections/gpu_section/gpu_selector.cpp
    src/gui/sections/gpu_section/gpu_selector.h
    src/gui/sections/gpu_section/device_overview.cpp
    src/gui/sections/gpu_section/device_overview.h
    src/gui/sections/gpu_section/section_header.cpp
    src/gui/sections/gpu_section/section_header.h
    src/gui/sections/gpu_section/SphereWidget.h
    src/gui/sections/gpu_section/SphereWidget.cpp
    src/gui/sections/gpu_section/test_parameters.h 
    src/gui/sections/gpu_section/test_parameters.cpp
    src/gui/sections/stored_gpu_section/stored_device_overview.h
    src/gui/sections/stored_gpu_section/stored_device_overview.cpp
    src/gui/sections/stored_gpu_section/stored_gpu_section.h 
    src/gui/sections/stored_gpu_section/stored_gpu_section.cpp 
    src/gui/sections/stored_gpu_section/stored_gpu_selector.h 
    src/gui/sections/stored_gpu_section/stored_gpu_selector.cpp 
    src/gui/sections/stored_gpu_section/stored_section_header.h 
    src/gui/sections/stored_gpu_section/stored_section_header.cpp 
    src/gui/sections/stored_gpu_section/test_results.h 
    src/gui/sections/stored_gpu_section/test_results.cpp 
    resources.qrc
)

target_include_directories(test PRIVATE
    src/backend
    src/backend/gpu_benchmark
    src/backend/devices
    src/backend/database_management
    src/backend/gpu_scanner
    src/backend/test
    src/gui/main_window
    src/gui
    src/gui/sidebar
    src/gui/sections
    src/gui/sections/gpu_section
    src/gui/sections/stored_gpu_section
    src/gui/components
)

target_link_libraries(test PRIVATE 
    Qt6::Widgets
    Qt6::Sql
    OpenCL::OpenCL
    Qt6::OpenGL
    Qt6::OpenGLWidgets
   )

if(WIN32)
    target_link_libraries(test PRIVATE powrprof pdh)
endif()

# Configure platform-specific executable packaging metadata.
set_target_properties(test PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS test
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
