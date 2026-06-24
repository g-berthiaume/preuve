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
	gcc -DRUN_UNIT_TESTS -std=c11 -g -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -I../../ add.c test_main.c -o test_main.exe

with-clang:
	clang -DRUN_UNIT_TESTS -std=c11 -g -O0 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -I../../ add.c test_main.c -o test_main.exe

with-msvc:
	cl /DRUN_UNIT_TESTS /nologo /W4 /std:c11 /Zi /Od /I../../ add.c test_main.c /Fe:test_main.exe

run:
	./test_main.exe

clean:
	rm ./test_main.exe
