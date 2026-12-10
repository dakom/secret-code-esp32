# The `app` component: our code in src/.
#
# Both settings come from Taskfile.yml:
# - APP_SRCS: every .c file under src/, including subfolders. Task passes the list in on each
#   build, so adding or removing a file is picked up without touching this file.
# - APP_CFLAGS: CFLAGS_COMMON, so the warnings live in one place.
# `-I src` (INCLUDE_DIRS) lets any file include another by its path from src/.
# REQUIRES lists the ESP-IDF components src/ uses: add one when you include its headers.
idf_component_register(
    SRCS ${APP_SRCS}
    INCLUDE_DIRS "${CMAKE_CURRENT_LIST_DIR}/../../src"
    REQUIRES esp_driver_gpio freertos esp_adc
)

separate_arguments(app_cflags UNIX_COMMAND "${APP_CFLAGS}")
target_compile_options(${COMPONENT_LIB} PRIVATE ${app_cflags})
