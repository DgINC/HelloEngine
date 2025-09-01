file(GLOB ENGINE_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

add_executable(HelloEngine ${ENGINE_SOURCES})

target_compile_definitions(HelloEngine PRIVATE HELLOENGINE_EXPORTS)
target_include_directories(HelloEngine PUBLIC ${CMAKE_SOURCE_DIR}/include)

# copy plugins next to exe
add_custom_command(TARGET HelloEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:HelloEngine>/plugins
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:GameLogic> $<TARGET_FILE_DIR:HelloEngine>/plugins/
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:Physics> $<TARGET_FILE_DIR:HelloEngine>/plugins/
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:AI> $<TARGET_FILE_DIR:HelloEngine>/plugins/
)
