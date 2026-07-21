# Digital Rain

A lightweight Matrix-style digital rain animation for the Windows terminal, written in C++17.

![demo](images/demo.gif)

## Features

- Matrix-style digital rain
- ANSI escape sequence rendering
- UTF-8 character support
- Automatic terminal resize detection
- Press **Esc** to exit

## Structure

```
Digital-Rain/
│
├── src/
│   └── main.cpp
├── images/
│   └── demo.gif
├── LICENSE
├── README.md
└── .gitignore
```

## Build

```bash
g++ -std=c++17 -O2 -o matrix.exe src/main.cpp
```

## Run

```bash
.\matrix.exe
```

or, if the executable is in your `PATH`:

```bash
matrix
```

## License

MIT License
