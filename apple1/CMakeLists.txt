add_executable(apple1 main.cc apple1.cc apple1.h ${THIRD_PARTY}/linux_conio/linux_conio.cpp)
target_include_directories(apple1 PRIVATE ${TOP})
target_link_libraries(apple1 PRIVATE w65c02v1)
