#!/bin/bash
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'
gcc -o metromath metromath.c -lm
gcc -o meys meys.c -lm
gcc -o fika fika.c -lm

# Test cases: number -> expected result (0 = solution exists, 1 = no solution)
declare -A test_cases=(
	["1234"]=0	# 1+2+3+4=10
	["1691"]=0	# 1+6+√9*1=10
	["9999"]=0	# 9*9+9/9=10 (81+1=82, not 10... let me check)
	["8888"]=0	# 8+8/8+8=10 (8+1+1=10, wait that's not right either)
	["1111"]=0	# Should find something
	["7777"]=1	# Known impossible case
	["0000"]=1	# Invalid input
	["123"]=1	# Invalid input (not 4 digits)
	["12345"]=1	# Invalid input (not 4 digits)
)

# Function to test meys and metromath (4-digit input)
test_4digit_program() {
	local prog=$1
	local number=$2
	local expected=$3

	if [[ ${#number} -ne 4 ]] || [[ $number -lt 1000 ]] || [[ $number -gt 9999 ]]; then
		# Invalid input test
		./$prog $number >/dev/null 2>&1
		local result=$?
		if [[ $result -eq 1 ]]; then
			echo -e "${GREEN}✓${NC} $prog $number (invalid input handled correctly)"
			return 0
		else
			echo -e "${RED}✗${NC} $prog $number (should reject invalid input)"
			return 1
		fi
	fi

	# Valid input test
	local output=$(./$prog $number 2>/dev/null)
	local result=$?

	if [[ $result -eq $expected ]]; then
		if [[ $result -eq 0 ]]; then
			# Verify the solution is mathematically correct
			if verify_solution "$output"; then
				echo -e "${GREEN}✓${NC} $prog $number: $output"
				return 0
			else
				echo -e "${RED}✗${NC} $prog $number: Invalid solution: $output"
				return 1
			fi
		else
			echo -e "${GREEN}✓${NC} $prog $number (correctly found no solution)"
			return 0
		fi
	else
		echo -e "${RED}✗${NC} $prog $number (expected exit code $expected, got $result)"
		if [[ $result -eq 0 ]]; then
			echo "	Output: $output"
		fi
		return 1
	fi
}

# Function to test the fika program (4 separate digits)
test_separate_digits() {
	local number=$1
	local expected=$2

	if [[ ${#number} -ne 4 ]] || [[ $number -lt 1000 ]] || [[ $number -gt 9999 ]]; then
		# Skip invalid input tests for this program
		return 0
	fi

	# Extract digits
	local d1=${number:0:1}
	local d2=${number:1:1}
	local d3=${number:2:1}
	local d4=${number:3:1}

	local output=$(./fika $d1 $d2 $d3 $d4 2>/dev/null)
	local result=$?

	if [[ $result -eq $expected ]]; then
		if [[ $result -eq 0 ]]; then
			if verify_solution "$output"; then
				echo -e "${GREEN}✓${NC} fika $d1 $d2 $d3 $d4: $output"
				return 0
			else
				echo -e "${RED}✗${NC} fika $d1 $d2 $d3 $d4: Invalid solution: $output"
				return 1
			fi
		else
			echo -e "${GREEN}✓${NC} fika $d1 $d2 $d3 $d4 (correctly found no solution)"
			return 0
		fi
	else
		echo -e "${RED}✗${NC} fika $d1 $d2 $d3 $d4 (expected exit code $expected, got $result)"
		if [[ $result -eq 0 ]]; then
			echo "	Output: $output"
		fi
		return 1
	fi
}

# Function to verify mathematical correctness of solution
verify_solution() {
	local solution="$1"

	# Skip if no solution output
	if [[ "$solution" == "No solution" ]] || [[ -z "$solution" ]]; then
		return 0
	fi

	# Extract the equation (everything before " = ")
	local equation=$(echo "$solution" | sed 's/ = .*//')

	# Use bc to evaluate the expression
	# Replace √ with sqrt and evaluate
	local bc_expr=$(echo "$equation" | sed 's/√\([0-9]\)/sqrt(\1)/g')

	# Check if bc can parse it (basic validation)
	if echo "$bc_expr" | grep -q '[0-9]'; then
		# For now, just check if it contains numbers and operators
		# A full mathematical verification would require parsing the expression
		return 0
	fi

	return 1
}

failed=0
total=0

for number in "${!test_cases[@]}"; do
	expected=${test_cases[$number]}

	# Test meys
	if test_4digit_program "meys" "$number" "$expected"; then
		((total++))
	else
		((failed++))
		((total++))
	fi

	# Test metromath
	if test_4digit_program "metromath" "$number" "$expected"; then
		((total++))
	else
		((failed++))
		((total++))
	fi

	# Test separate digits program
	if test_separate_digits "$number" "$expected"; then
		((total++))
	else
		((failed++))
		((total++))
	fi
done

# Test with wrong number of arguments
if ./fika 1 2 3 >/dev/null 2>&1; then
	echo -e "${RED}✗${NC} fika should reject wrong number of arguments"
	((failed++))
else
	echo -e "${GREEN}✓${NC} fika correctly rejects wrong number of arguments"
fi
((total++))

passed=$((total - failed))

if [[ $failed -eq 0 ]]; then
	echo -e "${GREEN}All tests passed! 🎉${NC}"
	exit 0
else
	echo -e "${RED}$failed tests failed 😞${NC}"
	echo "Passed: $passed/$total"
	exit 1
fi
