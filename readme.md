# Install Toolchain
- For Windows, get the toolchain from [winlibs.com](https://winlibs.com/)


# How to build

## 1. Build the project with cmake:

``` bash
# build with Makefile
cmake -DCMAKE_BUILD_TYPE:STRING=<Debug/Release> -S . -B ./build -G "MinGW Makefiles"

# build with Ninja
cmake -DCMAKE_BUILD_TYPE:STRING=<Debug/Release> -S . -B ./build -G Ninja
```
* Debug: built files are created on `./build/SpaceInvaders/Debug/`
* Release: built files are created on `./build/SpaceInvaders/Release/`

## 2. Build the game:

``` bash
cmake --build build 
```

## 3. Run the game:

```bash
# Windows
./build/SpaceInvaders/<Debug/Release>/SpaceInvaders.exe

# Linux
./build/SpaceInvaders/<Debug/Release>/SpaceInvaders
```