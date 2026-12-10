# ESP-IDF project file. Run it through `task build`, not by hand: Taskfile.yml holds the settings
# and passes them in.
#
# ESP-IDF builds everything as "components". Our code is one of them, `app`, whose build file
# lives in cmake/app/ so that src/ holds nothing but C.
cmake_minimum_required(VERSION 3.22)

set(EXTRA_COMPONENT_DIRS cmake/app)
# Only build the components our app needs, not every one in ESP-IDF
set(COMPONENTS app)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# APP_NAME comes from NAME in Taskfile.yml, and names the firmware files (build/<mode>/<name>.bin)
if(NOT APP_NAME)
    message(FATAL_ERROR "APP_NAME is not set: build with `task build`")
endif()
project(${APP_NAME} LANGUAGES C)

