# 面试快读调试 Makefile
# 用法：
#   make         编译（带 -g -O0，生成 cpp_interview.out）
#   make run     编译并运行
#   make gdb     编译并用 gdb 调试（终端）
#   make cgdb    编译并用 cgdb 分屏调试（推荐，比 gdb 快）
#   make rr      编译并用 rr 录制（若已装 rr，可回退）
#   make clean   删除产物

SRC := cpp_interview.cpp
BIN := cpp_interview.out
CXX := g++
FLAGS := -g -O0 -std=c++20 -Wall

.PHONY: all run gdb cgdb rr clean

all:
	$(CXX) $(FLAGS) $(SRC) -o $(BIN)

run: all
	./$(BIN)

gdb: all
	gdb ./$(BIN)

cgdb: all
	cgdb ./$(BIN)

rr: all
	rr record ./$(BIN) && rr replay

clean:
	rm -f $(BIN)
