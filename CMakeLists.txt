cmake_minimum_required(VERSION 3.14)

project(VLYAO)


include(FetchContent)
FetchContent_Declare(
  sfml
  GIT_REPOSITORY https://github.com/SFML/SFML.git
  GIT_TAG        2.6.1
)

# Chế độ Static (gộp hết vào 1 file exe để không thiếu DLL)
set(SFML_STATIC_LIBRARIES TRUE)
set(BUILD_SHARED_LIBS FALSE)

#  tải và cài đặt ảo
FetchContent_MakeAvailable(sfml)

# file code 
add_executable(vlyao vlyao.cpp)

# link thư viện 
target_link_libraries(vlyao sfml-graphics sfml-window sfml-system sfml-main)

# cấu hình chuẩn C++ 17
target_compile_features(vlyao PRIVATE cxx_std_17)