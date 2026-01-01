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
	./$(PROG) test/expr.c --arch x86_64 -o test/expr_out_x64.s
	./$(PROG) test/expr.c --arch x86 -o test/expr_out_x86.s
	./$(PROG) test/vars.c --arch x86_64 -o test/vars_out_x64.s
	./$(PROG) test/vars.c --arch x86 -o test/vars_out_x86.s
	./$(PROG) test/multi.c --arch x86_64 -o test/multi_out_x64.s
	./$(PROG) test/multi.c --arch x86 -o test/multi_out_x86.s
	./$(PROG) test/charpack.c --arch x86_64 -o test/charpack_out_x64.s
	./$(PROG) test/charpack.c --arch x86 -o test/charpack_out_x86.s
	./$(PROG) test/func.c --arch x86_64 -o test/func_out_x64.s
	./$(PROG) test/func.c --arch x86 -o test/func_out_x86.s
	./$(PROG) test/global.c --arch x86_64 -o test/global_out_x64.s
	./$(PROG) test/global.c --arch x86 -o test/global_out_x86.s
ifeq ($(OS),Windows_NT)
	@echo "--- x86_64 output (test.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/out_x64.s"
	@echo "--- x86 output (test.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/out_x86.s"
	@echo "--- x86_64 output (expr.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/expr_out_x64.s"
	@echo "--- x86 output (expr.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/expr_out_x86.s"
	@echo "--- x86_64 output (vars.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/vars_out_x64.s"
	@echo "--- x86 output (vars.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/vars_out_x86.s"
	@echo "--- x86_64 output (multi.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/multi_out_x64.s"
	@echo "--- x86 output (multi.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/multi_out_x86.s"
	@echo "--- x86_64 output (charpack.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/charpack_out_x64.s"
	@echo "--- x86 output (charpack.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/charpack_out_x86.s"
	@echo "--- x86_64 output (func.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/func_out_x64.s"
	@echo "--- x86 output (func.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/func_out_x86.s"
	@echo "--- x86_64 output (global.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/global_out_x64.s"
	@echo "--- x86 output (global.c) ---" & powershell -NoProfile -Command "Get-Content -TotalCount 200 test/global_out_x86.s"
else
	@echo "--- x86_64 output (test.c) ---" && sed -n '1,200p' test/out_x64.s
	@echo "--- x86 output (test.c) ---" && sed -n '1,200p' test/out_x86.s
	@echo "--- x86_64 output (expr.c) ---" && sed -n '1,200p' test/expr_out_x64.s
	@echo "--- x86 output (expr.c) ---" && sed -n '1,200p' test/expr_out_x86.s
	@echo "--- x86_64 output (vars.c) ---" && sed -n '1,200p' test/vars_out_x64.s
	@echo "--- x86 output (vars.c) ---" && sed -n '1,200p' test/vars_out_x86.s
	@echo "--- x86_64 output (multi.c) ---" && sed -n '1,200p' test/multi_out_x64.s
	@echo "--- x86 output (multi.c) ---" && sed -n '1,200p' test/multi_out_x86.s
	@echo "--- x86_64 output (charpack.c) ---" && sed -n '1,200p' test/charpack_out_x64.s
	@echo "--- x86 output (charpack.c) ---" && sed -n '1,200p' test/charpack_out_x86.s
endif

itest: test
	@echo "Assembling and running integration tests"
	@echo "Running x86_64 tests"
	powershell -NoProfile -Command "& { gcc -o test/ref_test test/test.c; & '.\\test\\ref_test.exe'; $$ref=$$LASTEXITCODE; gcc -m64 -o test/test_x64 test/out_x64.s; & '.\\test\\test_x64.exe'; if ($$LASTEXITCODE -ne $$ref) { Write-Error 'test (x64) returned ' + $$LASTEXITCODE + ' but expected ' + $$ref; exit 1 } }"
	powershell -NoProfile -Command "& { gcc -o test/ref_expr test/expr.c; & '.\\test\\ref_expr.exe'; $$ref=$$LASTEXITCODE; gcc -m64 -o test/expr_x64 test/expr_out_x64.s; & '.\\test\\expr_x64.exe'; if ($$LASTEXITCODE -ne $$ref) { Write-Error 'expr (x64) returned ' + $$LASTEXITCODE + ' but expected ' + $$ref; exit 1 } }"
	powershell -NoProfile -Command "& { gcc -o test/ref_vars test/vars.c; & '.\\test\\ref_vars.exe'; $$ref=$$LASTEXITCODE; gcc -m64 -o test/vars_x64 test/vars_out_x64.s; & '.\\test\\vars_x64.exe'; if ($$LASTEXITCODE -ne $$ref) { Write-Error 'vars (x64) returned ' + $$LASTEXITCODE + ' but expected ' + $$ref; exit 1 } }"
	powershell -NoProfile -Command "& { gcc -o test/ref_multi test/multi.c; & '.\\test\\ref_multi.exe'; $$ref=$$LASTEXITCODE; gcc -m64 -o test/multi_x64 test/multi_out_x64.s; & '.\\test\\multi_x64.exe'; if ($$LASTEXITCODE -ne $$ref) { Write-Error 'multi (x64) returned ' + $$LASTEXITCODE + ' but expected ' + $$ref; exit 1 } }"
	powershell -NoProfile -Command "& { gcc -o test/ref_charpack test/charpack.c; & '.\\test\\ref_charpack.exe'; $$ref=$$LASTEXITCODE; gcc -m64 -o test/charpack_x64 test/charpack_out_x64.s; & '.\\test\\charpack_x64.exe'; if ($$LASTEXITCODE -ne $$ref) { Write-Error 'charpack (x64) returned ' + $$LASTEXITCODE + ' but expected ' + $$ref; exit 1 } }"
	powershell -NoProfile -Command "& { gcc -o test/ref_func test/func.c; & '.\\test\\ref_func.exe'; $$ref=$$LASTEXITCODE; gcc -m64 -o test/func_x64 test/func_out_x64.s; & '.\\test\\func_x64.exe'; if ($$LASTEXITCODE -ne $$ref) { Write-Error 'func (x64) returned ' + $$LASTEXITCODE + ' but expected ' + $$ref; exit 1 } }"
	powershell -NoProfile -Command "& { gcc -o test/ref_global test/global.c; & '.\\test\\ref_global.exe'; $$ref=$$LASTEXITCODE; gcc -m64 -o test/global_x64 test/global_out_x64.s; & '.\\test\\global_x64.exe'; if ($$LASTEXITCODE -ne $$ref) { Write-Error 'global (x64) returned ' + $$LASTEXITCODE + ' but expected ' + $$ref; exit 1 } }"


clean:
	rm -f $(PROG) test/out_*.s test/*_x64 test/*_x86

.PHONY: all clean test itest