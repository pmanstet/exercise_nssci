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
# no install -> use directly via config.cmake in ext/nanobind/cmake/nanobind-config.cmake
```

```shell
rm -rf build .cache
cmake --preset debug
cmake --build build
ctest --test-dir build
```

science.datalab.tuwien.ac.at -> custom image -> registry.datalab.tuwien.ac.at/iue360/archlinux:jupyterlab