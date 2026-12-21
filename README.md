```sh
vcpkg install glfw3
```

```sh
mkdir build include src
```

```sh
cat << 'EOF' > CMakeLists.txt
cmake_minimum_required(VERSION 3.25)

project(project_name VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    ${PROJECT_SOURCE_DIR}/src/*.cpp
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
EOF
```

```sh
cmake -G Ninja -B build -S . \
    -DCMAKE_TOOLCHAIN_FILE="$HOME/vcpkg/scripts/buildsystems/vcpkg.cmake" \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

```sh
ln -s build/compile_commands.json compile_commands.json
```

```sh
cmake --build build
```

## GLAD
```sh
vcpkg install glad
```

```sh
PYTHONPATH=$(echo $VCPKG_ROOT/buildtrees/glad/src/*/) python3 -m glad --profile core --api gl=4.6 --generator c --spec gl --extensions "" --reproducible --out-path third-party/glad
```

```cmake
add_library(glad STATIC
    third-party/glad/src/glad.c
)

target_include_directories(glad PUBLIC
    third-party/glad/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    glad
)
```
