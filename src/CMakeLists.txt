add_executable(ddpcpp_client ddpcpp_client.cpp)
target_link_libraries(ddpcpp_client boost::boost)
target_include_directories(ddpcpp_client PUBLIC ${CMAKE_SOURCE_DIR}/include)