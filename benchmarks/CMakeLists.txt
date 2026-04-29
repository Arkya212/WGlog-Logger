file(GLOB BENCHMARK_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(set_insert_benchmark 
    ${BENCHMARK_SOURCES}    
)

target_include_directories(set_insert_benchmark 
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(set_insert_benchmark 
    PRIVATE benchmark::benchmark        
            benchmark::benchmark_main
)