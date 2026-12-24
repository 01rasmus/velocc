#!/bin/bash

VELO_BOLD="\x1B[1m"
VELO_RED="\x1B[31m"
VELO_WHITE="\x1B[37m"
VELO_GREEN="\x1B[32m"
VELO_YELLOW="\x1B[33m"
VELO_BLUE="\x1B[34m"
VELO_RESET="\x1B[0m"

passed_tests=0
failed_tests=0

log_err() {
    printf "$VELO_BOLD"
    printf "velocc: "
    printf "$VELO_RED"
    printf "error:"
    printf "$VELO_RESET $1"
}

log() {
    printf "$VELO_BOLD"
    printf "velocc: "
    printf "$VELO_BLUE"
    printf "test:"
    printf "$VELO_RESET $1"
}

print_red() {
    printf "$VELO_BOLD"
    printf "$VELO_RED"
    printf "$1"
    printf "$VELO_RESET"
}

print_green() {
    printf "$VELO_BOLD"
    printf "$VELO_GREEN"
    printf "$1"
    printf "$VELO_RESET"
}

increment_failed() {
    failed_tests=$((failed_tests + 1))
}

increment_passed() {
    passed_tests=$((passed_tests + 1))
}

exit_and_print() {
    printf '\n'
    if [ "$failed_tests" -eq 0 ]; then
        log "all $passed_tests tests passed\n"
        exit 0
    else
        log_err "$failed_tests out of $(($failed_tests + $passed_tests)) tests failed\n"
        exit 1
    fi
}
