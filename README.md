# 🦖 velocc
A Hobby Compiler Collection. Currently featuring the [BF](https://en.wikipedia.org/wiki/Brainfuck) and [C](https://en.wikipedia.org/wiki/C_(programming_language)) frontends. Why the name `velocc`? Because I like velociraptors! 😊

## How to Build
The compiler has no dependencies. Compiling all the files inside the `src` folder compiles the project. Below is an example command that will compile `velocc`
```sh
mkdir -p build && gcc -I./src $(find ./src -name "*.c") -o build/velocc
```
The `build` folder is git ignored.