#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define TARGET 10.0
#define EPSILON 1e-9 // 0.000000001 Tolerance for floating point comparison
#define NUM_OPERATIONS 4

// Operation function pointers
typedef struct {
	char symbol;
	double (*operation)(double, double);
} Operation;

// Solution structure to store complete solution information
typedef struct {
	double original_digits[4];
	double modified_digits[4];
	char operators[3];
	bool use_sqrt[4];
	double intermediate_results[4];  // a, a op b, (a op b) op c, ((a op b) op c) op d
	double final_result;
	bool found;
} Solution;

// Basic arithmetic operations
double add(double a, double b) { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double divide(double a, double b) {
	if (fabs(b) < EPSILON) return NAN;
	return a / b;
}

// Available operations
Operation operations[] = {
	{'+', add},
	{'-', subtract},
	{'*', multiply},
	{'/', divide}
};

// Check if result is close to target
bool is_target_reached(double value) {
	return fabs(value - TARGET) < EPSILON;
}

void apply_square_roots(double digits[4], bool sqrt_mask[4]) {
	for (int i = 0; i < 4; i++)
		if (sqrt_mask[i] && digits[i] >= 0)
			digits[i] = sqrt(digits[i]);
}

bool evaluate_expression(double digits[4], int op_indices[3], Solution *solution) {
	solution->intermediate_results[0] = digits[0];

	for (int i = 0; i < 3; i++) {
		double result = operations[op_indices[i]].operation(
			solution->intermediate_results[i], digits[i + 1]);

		if (isnan(result))
			return false;

		solution->intermediate_results[i + 1] = result;
		solution->operators[i] = operations[op_indices[i]].symbol;
	}

	solution->final_result = solution->intermediate_results[3];
	return true;
}

bool find_solution(int input_digits[4], Solution *solution) {
	for (int i = 0; i < 4; i++)
		solution->original_digits[i] = (double)input_digits[i];
	solution->found = false;

	for (int sqrt_mask = 0; sqrt_mask < 16; sqrt_mask++) {
		for (int i = 0; i < 4; i++) {
			solution->use_sqrt[i] = (sqrt_mask >> i) & 1;
			solution->modified_digits[i] = solution->original_digits[i];
		}

		apply_square_roots(solution->modified_digits, solution->use_sqrt);

		bool valid = true;
		for (int i = 0; i < 4; i++)
			if (solution->use_sqrt[i] && solution->original_digits[i] < 0) {
				valid = false;
				break;
			}
		if (!valid) continue;

		for (int op1 = 0; op1 < NUM_OPERATIONS; op1++)
			for (int op2 = 0; op2 < NUM_OPERATIONS; op2++)
				for (int op3 = 0; op3 < NUM_OPERATIONS; op3++) {
					int op_indices[3] = {op1, op2, op3};

					if (evaluate_expression(solution->modified_digits, op_indices, solution))
						if (is_target_reached(solution->final_result)) {
							solution->found = true;
							return true;
						}
				}
	}

	return false;
}

void print_solution(Solution *solution) {
	for (int i = 0; i < 4; i++) {
		if (solution->use_sqrt[i])
			printf("√%.0f", solution->original_digits[i]);
		else
			printf("%.0f", solution->original_digits[i]);

		if (i < 3)
			printf(" %c ", solution->operators[i]);
	}
	printf(" = %.1f\n", solution->final_result);
}

// Extract digits from a 4-digit number
bool extract_digits(int number, int digits[4]) {
	if (number < 1000 || number > 9999) {
		return false;
	}

	digits[0] = number / 1000;
	digits[1] = (number / 100) % 10;
	digits[2] = (number / 10) % 10;
	digits[3] = number % 10;

	return true;
}

int main(int ac, char **av) {
	if (ac != 2) {
		printf("Usage: %s <4-digit-number>\n", av[0]);
		return 1;
	}

	int wagon_number = atoi(av[1]);
	int digits[4];

	if (!extract_digits(wagon_number, digits)) {
		printf("Invalid 4-digit number\n");
		return 1;
	}

	Solution solution;
	if (find_solution(digits, &solution)) {
		print_solution(&solution);
		return 0;
	} else {
		printf("No solution\n");
		return 1;
	}
}
