# Exercise X

- **Handout**: Handout-Date
    - Fork handout repo (use the **identical** repo name)
- **Handin**: Handin-Date, 
    - via commit and pushed solution in your fork

# Template command line:


## cloing and checks
```shell
# obtain & unfold
git clone ...
cd exercise_nssci
# get & check submodules
git submodule update --init --depth 1 # init submodules on first level with shallow clones
git submodule foreach 'echo $(git config --get remote.origin.url) $(git describe --tags --always --dirty)'
# build dependencies locally

# robin-map
cmake -S ext/tsl-robin-map -B ext-building/tsl-robin-map/build \
    -D CMAKE_INSTALL_PREFIX=ext-sysroot \
    -D CMAKE_PREFIX_PATH=ext-sysroot/share/cmake
cmake --build ext-building/tsl-robin-map/build
cmake --install ext-building/tsl-robin-map/build 

# nanobind
# -> use directly via config.cmake in repo
```

```shell
rm -rf build .cache
cmake --preset debug
cmake --build build
ctest --test-dir build
```

debug a test in the command line

```shell
rm -rf build .cache
cmake --preset linux-debug-ninja # use preset config settings (generator/flags/output dir)
cmake --build build --target task1
ctest --test-dir build -R task1 -V -N | grep -i -e "test command" -e "working directory"
ASAN_OPTIONS=detect_leaks=0 lldb \
  -o "breakpoint set --name main" \
  -o "run" \
  -- ./build/task1
```

GUI steps:

- F1 > CMake: Select a Kit
- F1 > CMake: Delete Cache and Reconfigure
- F1 > CMake: Build
- F1 > Testing: Focus on Test Explorer View -> run/debug taskX

test in release mode

```shell
rm -rf build .cache
cmake --preset linux-release-ninja
cmake --build build
ctest --test-dir build
```