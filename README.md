# a-car
The technical purpose of the project is to create a 
remote-controlled car, that can be controlled via a PC. 
The controlling of the car will be trough a user interface, 
where the cars speedmode will be displayed as well as a 
radar showing information about the distance to nearby 
obstacles so the driver of the car can steer it by just 
looking at the UI. 

The general purpose of the car is to create a toy for those 
who find RC cars interesting as well as programming as 
all of the program is open source.

One of the key benefits of the project is that it is 
fun to drive and play around with as well as experiment 
with the car. 


# Build and installation guide
The project is build with cmake and a c++23 complient compiler, of your choice. \
[PlatformIO](https://platformio.org/) is used for compiling and uploading code for the wio terminal and the arduino.

### Dependencies
# Project Setup Guide

This document provides instructions for setting up and building the `a-car/computer-app` project on different operating systems.

--- 


## Platform-Specific Setup

### 🐧 Ubuntu 22.04.2 LTS (X11)

These instructions outline the absolute minimal dependencies required for Ubuntu. If you encounter any issues, please ensure all necessary SDL dependencies are installed.

1.  **Install Dependencies**
    Open your terminal and run the following command:

    ```bash
    sudo apt install git cmake g++-14 pkgconf libglib-2.0-dev libx11-dev libxrandr-dev
    ```

    **Note:** These instructions have been tested and are working with `clang 19.1.1` on Ubuntu 22.04.2 LTS.

### 🪟 Windows 10 22H2

The project has been successfully tested on Windows 10 with the following prerequisites:

* **Visual Studio 2019 Build Tools**
* **Windows SDK Version:** 10.0.26100.0 (Targeting 10.0.19045)

**Note:** Both MSVC and Clang compilers have been tested and are working with this setup.

---

## 🛠️ Common Build & Run Steps

The following steps apply once your platform-specific setup (dependencies/prerequisites) is complete.

1.  **Clone the Repository**
    Replace `[url]` with your project's Git repository URL:

    ```bash
    git clone [url]
    ```

2.  **Navigate to the Project Directory**

    ```bash
    cd a-car/computer-app
    ```

3.  **Configure the Build**

    ```bash
    cmake -S . -B build
    ```

4.  **Build the Project**
    This command will build the project using all available CPU cores:

    ```bash
    cmake --build build -j$(nproc)
    ```

5.  **Run the Program**
    Replace `[wio ip]` with the appropriate IP address:

    ```bash
    ./build/bin/carui [wio ip] 11000
    ```







## 🐧 Ubuntu 22.04.2 LTS

These instructions outline the absolute minimal dependencies required. If you encounter any issues, please ensure all necessary SDL dependencies are installed.

### Install Dependencies

Open your terminal and run the following command:

```bash
apt install git cmake g++-14 pkgconf libglib-2.0-dev libx11-dev libxrandr-dev
```

## 🪟 Windows 10 Pro 22H2
### Prerequisites
* Visual Studio 2019 Build Tools
* Windows SDK Version: 10.0.26100.0      


### 2. Clone git
```bash
git clone [url]
```

### 3. Go to the correct directory
```bash
cd a-car/computer-app
```

### 4. Configure build
```bash
cmake -S . -B build
```

### 5. Build
```bash
cmake --build build -j$(nproc)
```

### 6. Connect to the Wio terminal passing its ip & port as parameters to the computer app
```bash
./build/bin/carui [wio ip] 11000
```


# Wiki
For insights in the development process please refer to the [wiki](https://git.chalmers.se/courses/dit113/2025/group-7/a-car/-/wikis/home).


