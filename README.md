# LVGL on top of Linux graphics stack

Example project to use LVGL on top of Linux graphics stack.
Currently supported backends are either legacy framebuffer
(fbdev), modern DRM/KMS, or SDL2.

By default, legacy framebuffer backend uses `/dev/fb0` device node,
DRM/KMS backend uses '/dev/dri/card0' card node, SDL2 uses window
resolution of 800x480.

Check out this blog post for a step by step tutorial:
https://blog.lvgl.io/2018-01-03/linux_fb

## Clone the project

Clone the LVGL Framebuffer Demo project and its related sub modules.

```
git clone https://github.com/lvgl/lv_port_linux.git
cd lv_port_linux/
git submodule update --init --recursive
```

## Select graphics backend (optional)

To use legacy framebuffer (fbdev) support, adjust `lv_conf.h` as follows:
```
#define LV_USE_LINUX_FBDEV	1
#define LV_USE_LINUX_DRM	0
#define LV_USE_SDL		0
```

To use modern DRM/KMS support, adjust `lv_conf.h` as follows:
```
#define LV_USE_LINUX_FBDEV	0
#define LV_USE_LINUX_DRM	1
#define LV_USE_SDL		0
```

To use SDL2 support, adjust `lv_conf.h` as follows:
```
#define LV_USE_LINUX_FBDEV	0
#define LV_USE_LINUX_DRM	0
#define LV_USE_SDL		1
```

## Build the project (cmake or Makefile)

### cmake

```
mkdir build
cd build 
cmake ..
make -j
```

### Makefile

```
make -j
```

## Environment variables

Environment variables can be set to modify behavior of the demo.
The following variables are supported.

### Legacy framebuffer (fbdev)

- `LV_LINUX_FBDEV_DEVICE` - override default (`/dev/fb0`) framebuffer device node.

### DRM/KMS

- `LV_LINUX_DRM_CARD` - override default (`/dev/dri/card0`) card.

### SDL2

- `LV_SDL_VIDEO_WIDTH` - width of SDL2 surface (default `800`).
- `LV_SDL_VIDEO_HEIGHT` - height of SDL2 surface (default `480`).

## Run the demo application

### As root

Normal users don't have access to `/dev/fb0` so use `sudo` (or see below) : 

cmake:
```
cd ../bin
sudo main
```

Makefile:
```
cd build/bin/
sudo main
```

### Userland

You can give a normal user access to the framebuffer by adding them to the `video` group : 


cmake:
```
sudo adduser $USER video
newgrp video
cd ../bin
./main
```

Makefile:
```
sudo adduser $USER video
newgrp video
cd build/bin/
./main
```

SDL模拟器编译方式:
1.安装SDL2库  
sudo apt-get  update  
sudo apt-get install libsdl2-dev   

2.直接使用make 编译  

ARM编译方式:   
1.安装交叉编译工具链    
arm-linux-gcc   

2.使用Make_arm 编译   
make --file=Make_arm  


该系统使用说明：
1.使用make -j12 / make --file=Make_arm -j12 进行编译操作(编译之前确定云服务器的IP,并且确定当前网络环境)。
2.make run运行程序
3.打开MQTTX调试平台(只要支持mosquitto服务器的调试器都可以)。
4.MQTTX调试平台中确定订阅topic以及运行的云服务器IP,随后点击连接。

使用说明(MQTTX调试平台操作指南)：
例：
{
  "light": "on",
  "fan": "off",
  "air": "on",
  "waterheater": "off",
  "waterheater_temp": 56
}

该软件BUG:
1.由于该软件处于Alpha测试阶段,以实现功能为主,暂无正式的测试用例。