# a-car
The technical purpose of the project is to create a 
remote-controlled car, that can be controlled via PC. 
The controlling of the car will be through a user interface, 
where the car's speedmode will be displayed as well as a 
radar showing information about the distance to nearby 
obstacles, so the driver of the car can steer it by just 
looking at the UI. 

The general purpose of the car is to create a toy for those 
who find RC cars interesting as well as programming as 
all of the program is open source.

One of the key benefits of the project is, that it is 
fun to drive and play around with as well as experimenting 
with the car. 

# Hardware and software architecture
![architecture](/git-resources/architetcture.jpg)

# Wio setup guide
There are two steps to setting up the Wio. 
1. #### Connect sensors to the Wio.
   For the code to work, the sensors need to be set up properly and connected to the right pins. A guide for this can be found [here](https://git.chalmers.se/courses/dit113/2025/group-7/a-car/-/wikis/System-Architecture/Wio-terminal-pins). 


2. #### Setup Wifi SSID and password in wio-terminal/main.cpp.
    They can be found at the top of the main file.
```cpp
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
```


# Build and installation guide
The project is built with cmake and a c++23 compliant compiler, of your choice. \
[PlatformIO](https://platformio.org/) is used for compiling and uploading code for the wio terminal and the arduino.

# Project: Computer App

## Platform-Specific Setup

### 🪟 Windows

 **Build tools**

The project has been successfully tested on Windows 10 22H2 with the following prerequisites:

* **Visual Studio 2019 Build Tools**
* **Windows SDK Version:** 10.0.26100.0 (Targeting 10.0.19045)
* **MSVC:** 19.43.34810.0

OR
* **Clang:** 19.1.5

### 🐧 Linux

Tested toolchains:

**Ubuntu 22.04.2 LTS:**
* **GCC:** 14.2.1
* **Clang:** 19.1.1

**Archlinux**:
* **GCC:** 15.1.1

### Distribution specific setup

### 🐧 Ubuntu 22.04.2 LTS (Wayland/X11)

These instructions outline the absolute minimal dependencies required for Ubuntu. If you encounter any issues, please ensure all necessary [SDL](https://wiki.libsdl.org/SDL3/README-linux) dependencies are installed.

1.  **Install Dependencies**  

    ```bash
    sudo apt install git cmake g++-14 pkgconf libglib-2.0-dev libx11-dev libxrandr-dev
    ```

---

## 🛠️ Common Build & Run Steps

The following steps apply once your platform-specific setup (dependencies/prerequisites) is complete.

1.  **Clone the Repository**

    ```bash
    git clone https://git.chalmers.se/courses/dit113/2025/group-7/a-car.git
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

# Project: Car Arduino

## **Dependencies**  

* [PlatformIO](https://platformio.org/) 

## 🛠️ Common Build & Run Steps
1.  **Clone the Repository**

    ```bash
    git clone https://git.chalmers.se/courses/dit113/2025/group-7/a-car.git
    ```

2.  **Navigate to the Project Directory**

    ```bash
    cd a-car/car-arduino
    ```

3.  **Compile and upload the code to the car**

    ```bash
    pio run --target upload
    ```

# Project: Wio Terminal

##  **Dependencies**  

* [PlatformIO](https://platformio.org/) 

## 🛠️ Common Build & Run Steps
1.  **Clone the Repository**

    ```bash
    git clone https://git.chalmers.se/courses/dit113/2025/group-7/a-car.git
    ```

2.  **Navigate to the Project Directory**

    ```bash
    cd a-car/wio-terminal
    ```

3.  **Compile and upload the code to the car**

    ```bash
    pio run --target upload
    ```

# Team contributions

##### Elias Räisänen Lundqvist:
* CI
* Networking - Heartbeat
* Car movement - Speed modes
* Hardware configuration - Build the car

##### Noah Halldorf:
* Networking - Wifi connection data
* Accelerometer
* Car movement - Acceleration & Deceleration
* Filming & editing demo video

##### Oliver Hesselgren:
* Networking
* IR-library
* Car movement - Turning
* UI - Base UI layer
* Documentation - Custom network protocol, README, System architecture diagram

##### Tobias Olloz:
* Ultrasonic sensors
* Networking - Sending sensor data from Wio -> PC
* UI - Radar view
* Hardware configuration - Mount sensors
* Documentation - Wio pins, README

##### William Stephan:
* UI - Layout, arrows
* Networking - Sending speedmode from PC -> Wio
* Documentation - Create git guide
* Hardware configuration - Build car

##### The team as a whole:
Everyone in the team contributed to different parts of 
the project. Each member helped with a mix of hardware, 
coding, testing, and troubleshooting. Whether it was 
setting up the car, refining the user interface, or 
improving the controls.


# Wiki
For insights in the development process please refer to the [wiki](https://git.chalmers.se/courses/dit113/2025/group-7/a-car/-/wikis/home).