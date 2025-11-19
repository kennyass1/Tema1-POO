# Numele executabilului
EXECUTABLE = tema1

# Testele
TESTS = test1 test2 test3 test4 test5 test6 test7 test8

# Culori pentru output
GREEN = \033[0;32m
RED = \033[0;31m
BLUE = \033[0;34m
YELLOW = \033[1;33m
CYAN = \033[0;36m
PURPLE = \033[0;35m
NC = \033[0m # No Color

# Comanda implicită - doar compilare
all: build

# Compilare fără rulare teste
build:
	@echo "$(CYAN)🔨 Compilare tema1...$(NC)"
	@if g++ -std=c++11 -Wall -Wextra -o $(EXECUTABLE) *.cpp 2>/dev/null; then \
		echo "$(GREEN)✅ Compilare finalizată cu succes!$(NC)"; \
	else \
		echo "$(RED)❌ Compilare eșuată!$(NC)"; \
		echo ""; \
		echo "               $(CYAN)PUNCTAJ$(NC)"; \
		echo "           $(YELLOW) 0.0/4.0 puncte$(NC)"; \
		exit 1; \
	fi

# Rulare toate testele
tests:
	@$(MAKE) --no-print-directory build 2>/dev/null || exit 0
	@echo ""
	@echo "$(PURPLE)╔══════════════════════════════════════╗$(NC)"
	@echo "$(PURPLE)║         🧪 RULARE TESTE TEMA1        ║$(NC)"
	@echo "$(PURPLE)╚══════════════════════════════════════╝$(NC)"
	@echo ""
	@passed=0; failed=0; \
	for test in $(TESTS); do \
		if $(MAKE) --no-print-directory $$test 2>/dev/null; then \
			passed=$$((passed + 1)); \
		else \
			failed=$$((failed + 1)); \
		fi; \
	done; \
	echo ""; \
	total_tests=$$((passed + failed)); \
	score_obtained=$$(echo "scale=1; $$passed * 0.5" | bc); \
	if [ "$$score_obtained" = "0" ]; then score_obtained="0.0"; fi; \
	max_score=$$(echo "scale=1; $$total_tests * 0.5" | bc); \
	if [ $$failed -eq 0 ]; then \
		echo "$(GREEN)🎉 Toate testele au trecut! ($$passed/$$total_tests)$(NC)"; \
	else \
		echo "$(YELLOW)📊 Rezultate: $(GREEN)$$passed trecute$(NC), $(RED)$$failed eșuate$(NC) din $$total_tests teste$(NC)"; \
	fi; \
	echo ""; \
	echo "               $(CYAN)PUNCTAJ$(NC)"; \
	echo "           $(YELLOW) $$score_obtained/$$max_score puncte$(NC)"

# Regula pentru fiecare test
$(TESTS):
	@printf "$(YELLOW)%-6s$(NC) " "$@:"
	@test_result=0; \
	\
	if ! ./$(EXECUTABLE) teste/input/$@/catalog.in catalog.out 2>/dev/null; then \
		printf "$(CYAN)....................$(NC) $(RED)❌ RUNTIME ERROR$(NC)\n"; \
		test_result=1; \
	elif ! diff -w --strip-trailing-cr -q catalog.out teste/output/$@/catalog.out >/dev/null 2>&1; then \
		printf "$(CYAN)....................$(NC) $(RED)❌ FAILED$(NC)\n"; \
		test_result=1; \
	else \
		printf "$(CYAN)....................$(NC) $(GREEN)✅ PASSED$(NC)\n"; \
	fi; \
	exit $$test_result

# Curățarea fișierelor generate
clean:
	@echo "Curățare fișiere..."
	@rm -f $(EXECUTABLE) catalog.out *.o

.PHONY: all build tests clean $(TESTS)
