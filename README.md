# 🦖 velocc
A Hobby Compiler Collection. Currently featuring the [BF](https://en.wikipedia.org/wiki/Brainfuck) and [C](https://en.wikipedia.org/wiki/C_(programming_language)) frontends. Why the name `velocc`? Because I like velociraptors! 😊

## How to Build
The project only needs a C compiler and the standard C library to be compiled. Compiling all the files inside the `src` folder compiles the project. Below is an example command that will compile `velocc`.
```sh
mkdir -p build && cc -I./src $(find ./src -name "*.c") -o build/velocc
```
The `build` folder is git ignored.
### Installation
On linux, it could be installed like so:
```sh
cc -I./src $(find ./src -name "*.c") -O3 -o ~/.local/bin/velocc
```

## Learning Process
`velocc` is a personal project that I started to learn more about compilers and low level programming. I have used technical documentation, specifications, read other git repos and also been having discussions with chatgpt to learn relevant compiler concepts.  
  
I have used chatgpt to learn and discuss with in order to understand concepts about compilers. It has not however been allowed to write any code by itself. That has been done entirely by me. 😊

#### References
- [N2176.pdf](https://bolha.dev/blau_araujo/cblc/raw/commit/2bbee7c9ff6fcc10018015f100f5f27e24c0508b/c17/iso-iec-9899-2017.pdf) - A draft of the C17 standard specification.  
- [Unicode.org's Unicode Character Database](https://www.unicode.org/Public/18.0.0/ucd/) - In order to estimate the display width of unicode characters(like [wcwidth](https://man7.org/linux/man-pages/man3/wcwidth.3.html) does on POSIX systems) the file [EastAsianWidth.txt](https://www.unicode.org/Public/18.0.0/ucd/EastAsianWidth.txt) was used to determine characters with two-column display width(category F, W and A, but is unused currently), and the file [extracted/DerivedGeneralCategory.txt](https://www.unicode.org/Public/18.0.0/ucd/extracted/DerivedGeneralCategory.txt) was used to get the control characters(category Cc) and the zero width characters(category Mn, Me and Cf).  
- [Rui Ueyama's YouTube Channel](https://www.youtube.com/@RuiUeyama) - His livestreams have been helpful and entertaning.  
- [9cc](https://github.com/rui314/9cc) - One of Rui Ueyama's hobby compilers. It has been extremely helpful when implementing and understanding [basic blocks](https://en.wikipedia.org/wiki/Basic_block) in IR, [liveness analysis](https://en.wikipedia.org/wiki/Live-variable_analysis) and linear scan [register allocation](https://en.wikipedia.org/wiki/Register_allocation).  
- [chibicc](https://github.com/rui314/chibicc) - Another one of Rui Ueyama's c compilers.  
- [LLVM Docs](https://llvm.org/docs/) - An extensive documentation of how LLVM works under the hood. It has been helpful when researching [SSA](https://en.wikipedia.org/wiki/Static_single-assignment_form) and [register allocation](https://llvm.org/docs/CodeGenerator.html#register-allocator).  
- [LLVM Instruction Reference](https://llvm.org/docs/LangRef.html#instruction-reference) - Was helpful when I made the LLVM IR emitter.
- [Brainfuck Wikipedia](https://en.wikipedia.org/wiki/Brainfuck) - Helpful when implementing the BF tokenizer.
- [Brainfuck.org](https://brainfuck.org/) - Provides a lot of examples for brainfuck.

## License
This project is licensed under the Mozilla Public License 2.0 (MPL-2.0).
See [LICENSE](LICENSE) for details.
