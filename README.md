# HashDate

Simple Qt-based desktop application, with a cute design, that displays the current date and allows you to copy it in markdown format. 

![screenshot](screenshot.png)

## Features

- Displays current date in `yyyy-MM-dd` format
- Copy button formats date like: `## 2025-08-07`
- Native window icon for Windows

## Build Instructions

```bash
git clone https://github.com/DmytroGio/HashDate.git
cd HashDate
mkdir build && cd build
cmake ..
cmake --build .
```

> Requires Qt 6.x and CMake 3.16+

## License

MIT