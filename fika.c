#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define TARGET 10
#define EPSILON 0.000001
#define NUM_OPERATIONS 4

double add(double a, double b) { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double divide(double a, double b) {
	if (fabs(b) < EPSILON) return NAN;
	return a / b;
}

typedef struct {
	char symbol;
	double (*operation)(double, double);
} Operation;

typedef struct {
	double numbers[4];
	char operators[3];
	bool use_sqrt[4];
	double intermediate[3];
} Solution;

Operation operations[] = {
	{'+', add},
	{'-', subtract},
	{'*', multiply},
	{'/', divide}
};

void print_solution(Solution *sol) {
	for (int i = 0; i < 4; i++) {
		if (sol->use_sqrt[i])
			printf("√%.0f", sol->numbers[i] * sol->numbers[i]);
		else
			printf("%.0f", sol->numbers[i]);
		if (i < 3)
			printf(" %c ", sol->operators[i]);
	}
	printf(" = %.1f\n", sol->intermediate[2]);
}

void apply_sqrt(double numbers[4], bool use_sqrt[4]) {
	for (int i = 0; i < 4; i++)
		if (use_sqrt[i])
			numbers[i] = sqrt(numbers[i]);
}

bool find_solution(int digits[4], Solution *solution) {
	double numbers[4] = {digits[0], digits[1], digits[2], digits[3]};

	for (int sqrt_mask = 0; sqrt_mask < 16; sqrt_mask++) {
		double current_numbers[4];
		memcpy(current_numbers, numbers, sizeof(current_numbers));

		bool use_sqrt[4];
		for (int i = 0; i < 4; i++) {
			use_sqrt[i] = (sqrt_mask >> i) & 1;
			if (use_sqrt[i] && current_numbers[i] < 0)
				continue;
		}

		apply_sqrt(current_numbers, use_sqrt);

		for (int op1 = 0; op1 < NUM_OPERATIONS; op1++)
			for (int op2 = 0; op2 < NUM_OPERATIONS; op2++)
				for (int op3 = 0; op3 < NUM_OPERATIONS; op3++) {
					char ops[3] = {
						operations[op1].symbol,
						operations[op2].symbol,
						operations[op3].symbol
					};

					double result1 = operations[op1].operation(
						current_numbers[0], current_numbers[1]);

					if (isnan(result1)) continue;

					double result2 = operations[op2].operation(
						result1, current_numbers[2]);

					if (isnan(result2)) continue;

					double result3 = operations[op3].operation(
						result2, current_numbers[3]);

					if (isnan(result3)) continue;

					if (fabs(result3 - TARGET) < EPSILON) {
						memcpy(solution->numbers, current_numbers, sizeof(current_numbers));
						memcpy(solution->operators, ops, sizeof(ops));
						memcpy(solution->use_sqrt, use_sqrt, sizeof(use_sqrt));
						solution->intermediate[0] = result1;
						solution->intermediate[1] = result2;
						solution->intermediate[2] = result3;
						return true;
					}
				}
	}

	return false;
}

int main(int ac, char **av) {
	if (ac != 5) {
		printf("Usage: %s <digit1> <digit2> <digit3> <digit4>\n", av[0]);
		return 1;
	}

	int digits[4] = {atoi(av[1]), atoi(av[2]), atoi(av[3]), atoi(av[4])};

	Solution solution;
	if (find_solution(digits, &solution)) {
		print_solution(&solution);
		return 0;
	} else {
		printf("No solution\n");
		return 1;
	}
}
