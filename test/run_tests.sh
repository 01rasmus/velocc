#!/bin/bash
set -o pipefail
source ./test/common.sh

VELOCC=velocc
VELOCC_FLAGS=()
COMPILATION_STEP=(gcc -x assembler - -o ./build/test)
# COMPILATION_STEP=(clang -O3 -x ir - -o ./build/test)

bf_test() {
    local name="$1"
    local file="./test/bf/$1.bf"
    local cmpr="./test/bf/$1.expected.txt"
    
    log "running bf test '$name'"

    local output
    local res

    output=$(
        {
            "$VELOCC" "${VELOCC_FLAGS[@]}" "$file" | "${COMPILATION_STEP[@]}"
        } 2>&1
    )
    res=$?
    
    if ! [ "$res" -eq 0 ]; then
        print_red " compilation failed\n"
        printf '%s\n' "$output"
        increment_failed
        return
    fi

    output=$(timeout 30s ./build/test | diff -u "$cmpr" - 2>&1)
    res=$?

    if [ "$res" -eq 0 ]; then
        print_green " passed\n"
        increment_passed
    else
        print_red " failed\n"

        # only print the output if it had content
        if [ "${#output}" -ne 0 ]; then
            printf '%s\n' "$output"
        fi
        
        increment_failed
    fi
}

# run tests
bf_test "mandelbrot"
bf_test "sierpinski"
bf_test "rawr"

# exit the program depending on if it passed or not
exit_and_print
