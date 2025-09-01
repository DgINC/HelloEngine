# Макрос для генерации stubs
function(HELLOENGINE_BUILD_STUB target_name)
    add_executable(${target_name}Stub ${CMAKE_SOURCE_DIR}/src/Tests/StubMain.cpp)
    target_link_libraries(${target_name}Stub PRIVATE ${target_name})
    set_target_properties(${target_name}Stub PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "$<TARGET_FILE_DIR:HelloEngine>/plugins")
endfunction()

function(hello_plugin NAME)
    # Создаём плагин-библиотеку
    add_library(${NAME} SHARED ${ARGN})
    target_include_directories(${NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)

    # Флаг: включить stub конкретного плагина
    option(HELLOENGINE_BUILD_${NAME}_STUB "Build stub for ${NAME}" OFF)

    if(HELLOENGINE_BUILD_${NAME}_STUB OR HELLOENGINE_PROFILE_PLUGINS)
       HELLOENGINE_BUILD_STUB(${NAME})
    endif()

    add_custom_command(TARGET ${NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:${NAME}>" "$<TARGET_FILE_DIR:HelloEngine>/plugins/$<TARGET_FILE_NAME:${NAME}>"
    )
endfunction()
