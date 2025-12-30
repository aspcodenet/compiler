PROG = c0
SRCDIR = src
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
CXX = g++
CXXFLAGS = -g -std=c++17 -Iinclude

.PHONY: all clean test

all: $(PROG)

$(PROG): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

test: $(PROG)
	./$(PROG) test/test.c --arch x86_64 -o test/out_x64.s
	./$(PROG) test/test.c --arch x86 -o test/out_x86.s
ifeq ($(OS),Windows_NT)
	@echo "--- x86_64 output ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/out_x64.s"
	@echo "--- x86 output ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/out_x86.s"
else
	@echo "--- x86_64 output (test.c) ---" && sed -n '1,200p' test/out_x64.s
	@echo "--- x86 output (test.c) ---" && sed -n '1,200p' test/out_x86.s
	./$(PROG) test/expr.c --arch x86_64 -o test/expr_out_x64.s
	./$(PROG) test/expr.c --arch x86 -o test/expr_out_x86.s
ifeq ($(OS),Windows_NT)
	@echo "--- x86_64 output (expr.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/expr_out_x64.s"
	@echo "--- x86 output (expr.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/expr_out_x86.s"
else
	@echo "--- x86_64 output (expr.c) ---" && sed -n '1,200p' test/expr_out_x64.s
	@echo "--- x86 output (expr.c) ---" && sed -n '1,200p' test/expr_out_x86.s
endif
endif

clean:
	rm -f $(PROG) test/out_*.s

.PHONY: all clean test