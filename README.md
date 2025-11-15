
#### About

A demo program to use joyconlib library.

#### How to use

Install required packages.

````console
$ brew install -y sdl3 raylib scons
````

Clone this repository.

````console
$ git clone --depth 1 https://github.com/homma/joyconlib-demo.git
````

Add required libraries.

````console
$ cd joyconlib-demo
$ git clone --depth 1 https://github.com/homma/joyconlib.git
$ git clone --depth 1 https://github.com/JibbSmart/GamepadMotionHelpers.git
````

Build the software.

````console
$ ./task/build.sh
````

Run it.

````console
$ ./build/joyconlib-demo
````
