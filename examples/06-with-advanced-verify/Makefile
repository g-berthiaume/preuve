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
	gcc -DPREUVE_RUN -std=c11 -g -O0 -Wall -Wextra -Wpedantic -Werror -Wconversion -Wshadow -I../../ test_main.c -o test_main.exe

with-clang:
	clang -DPREUVE_RUN -std=c11 -g -O0 -Wall -Wextra -Wpedantic -Werror -Wconversion -Wshadow -I../../ test_main.c -o test_main.exe

with-msvc:
	cl /DPREUVE_RUN /nologo /W4  /WX /std:c11 /Zi /Od /I../../ test_main.c /Fe:test_main.exe

run:
	./test_main.exe

clean:
	rm ./test_main.exe
