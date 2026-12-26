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
    local cmpr="./test/bf/$1.out"
    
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

c_test_expect_pass_comp() {
    local name="$1"
    local file="./test/c/$1.c"
    
    log "running c test '$name', expect compilation to pass"

    local output
    local res

    output=$("$VELOCC" "${VELOCC_FLAGS[@]}" "$file" 2>&1)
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

c_test_expect_diagnostic() {
    local name="$1"
    local file="./test/c/$1.c"
    local cmpr="./test/c/$1.out"

    log "running c test '$name', expect diagnostic output to match"

    local tmp
    local output
    local comp_res
    local diff_res
    
    tmp=$(mktemp) || return 1
    "$VELOCC" "${VELOCC_FLAGS[@]}" "--diagnostic-format" "code" "$file" 2>"$tmp"
    comp_res=$?
    output=$(diff "$cmpr" "$tmp" 2>&1)
    diff_res=$?
    
    if [ "$diff_res" -eq 0 ] && [ "$comp_res" -ne 0 ]; then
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
c_test_expect_diagnostic "invalid_numbers"
c_test_expect_pass_comp "valid_numbers"

# exit the program depending on if it passed or not
exit_and_print
