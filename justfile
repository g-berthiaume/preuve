# This is development tool.
# If you are a preuve.h user, you don't need to worry about this.
#
# ---------
#
# This justfile[1] allows me to quickly build and run all examples and tests.
# It assume that you are on Windows with WSL[2] installed.
# Use it:
# 
#       $ just build-all
#
# Ref:
# [1] https://github.com/casey/just
# [2] https://learn.microsoft.com/en-us/windows/wsl/
#

build-all: build-all-windows build-all-linux

build-all-windows:
    for dir in examples/*/; do just build-targets-windows "$dir"; done
    for dir in tests/*/;    do just build-targets-windows "$dir"; done

build-all-linux:
    for dir in examples/*/; do just build-targets-linux "$dir"; done
    for dir in tests/*/;    do just build-targets-linux "$dir"; done

build-targets-windows dir:
    cd ./{{dir}} && make with-gcc   && make run && make clean
    cd ./{{dir}} && make with-clang && make run && make clean
    cd ./{{dir}} && make with-msvc  && make run && make clean

build-targets-linux dir:
    wsl -- bash -c "cd \"./{{dir}}\" && make with-gcc   && make run && make clean"
    wsl -- bash -c "cd \"./{{dir}}\" && make with-clang && make run && make clean"


