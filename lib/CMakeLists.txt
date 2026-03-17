set(CMAKE_CXX_STANDARD 20)

add_library(itmoloops_lib Instruments.cpp Pattern.cpp Effects.cpp Parser.cpp)
target_include_directories(itmoloops_lib PUBLIC .)
