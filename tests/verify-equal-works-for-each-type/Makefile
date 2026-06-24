default:
	@echo "How to build the example:"
	@echo "    make with-gcc"
	@echo "    make with-clang"
	@echo "    make with-msvc"
	@echo ""
	@echo "How to run:"
	@echo "    make run"
	@echo ""

with-gcc:
	gcc -DPREUVE_RUN -std=c11 -g -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -I../../ test.c -o test.exe

with-clang:
	clang -DPREUVE_RUN -std=c11 -g -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -I../../ test.c -o test.exe

# The Microsoft C/C++ compiler (cl.exe) equivalent to GCC and Clang's -Werror option is /WX.
with-msvc:
	cl /DPREUVE_RUN /nologo /W4 /WX /std:c11 /experimental:c11atomics /Zi /Od /I../../ test.c /Fe:test.exe

run:
	./test.exe

clean:
	rm ./test.exe
