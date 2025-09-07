#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define TARGET 10.0
#define EPSILON 1e-9

bool is_close_to_target(double value) {
	return fabs(value - TARGET) < EPSILON;
}

double evaluate_left_to_right(int a, int b, int c, int d, char op1, char op2, char op3) {
	double result = (double)a;

	switch(op1) {
		case '+': result = result + b; break;
		case '-': result = result - b; break;
		case '*': result = result * b; break;
		case '/':
			if (b == 0) return -999;
			result = result / b;
			break;
	}

	switch(op2) {
		case '+': result = result + c; break;
		case '-': result = result - c; break;
		case '*': result = result * c; break;
		case '/':
			if (c == 0) return -999;
			result = result / c;
			break;
	}

	switch(op3) {
		case '+': result = result + d; break;
		case '-': result = result - d; break;
		case '*': result = result * d; break;
		case '/':
			if (d == 0) return -999;
			result = result / d;
			break;
	}

	return result;
}

bool try_basic_operations(int digits[4]) {
	char operations[] = {'+', '-', '*', '/'};

	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
			for (int k = 0; k < 4; k++) {
				double result = evaluate_left_to_right(digits[0], digits[1], digits[2], digits[3],
													 operations[i], operations[j], operations[k]);

				if (result != -999 && is_close_to_target(result)) {
					printf("%d %c %d %c %d %c %d = %.1f\n",
						   digits[0], operations[i], digits[1], operations[j],
						   digits[2], operations[k], digits[3], result);
					return true;
				}
			}
	return false;
}

double evaluate_with_sqrt(double a, double b, double c, double d, char op1, char op2, char op3) {
	double result = a;

	switch(op1) {
		case '+': result = result + b; break;
		case '-': result = result - b; break;
		case '*': result = result * b; break;
		case '/':
			if (fabs(b) < EPSILON) return -999;
			result = result / b;
			break;
	}

	switch(op2) {
		case '+': result = result + c; break;
		case '-': result = result - c; break;
		case '*': result = result * c; break;
		case '/':
			if (fabs(c) < EPSILON) return -999;
			result = result / c;
			break;
	}

	switch(op3) {
		case '+': result = result + d; break;
		case '-': result = result - d; break;
		case '*': result = result * d; break;
		case '/':
			if (fabs(d) < EPSILON) return -999;
			result = result / d;
			break;
	}

	return result;
}

bool try_sqrt_operations(int digits[4]) {
	char operations[] = {'+', '-', '*', '/'};

	for (int sqrt_mask = 1; sqrt_mask < 16; sqrt_mask++) {
		double modified_digits[4];

		for (int i = 0; i < 4; i++) {
			if (sqrt_mask & (1 << i)) {
				if (digits[i] < 0) continue;
				modified_digits[i] = sqrt(digits[i]);
			} else
				modified_digits[i] = digits[i];
		}

		for (int i = 0; i < 4; i++)
			for (int j = 0; j < 4; j++)
				for (int k = 0; k < 4; k++) {
					double result = evaluate_with_sqrt(modified_digits[0], modified_digits[1],
													 modified_digits[2], modified_digits[3],
													 operations[i], operations[j], operations[k]);

					if (result != -999 && is_close_to_target(result)) {
						for (int l = 0; l < 4; l++) {
							if (sqrt_mask & (1 << l))
								printf("√%d", digits[l]);
							else
								printf("%d", digits[l]);
							if (l < 3) {
								char op = (l == 0) ? operations[i] : (l == 1) ? operations[j] : operations[k];
								printf(" %c ", op);
							}
						}
						printf(" = %.1f\n", result);
						return true;
					}
				}
	}
	return false;
}

int main(int ac, char **av) {
	if (ac != 2) {
		printf("Usage: %s <4-digit-number>\n", av[0]);
		return 1;
	}

	int wagon_number = atoi(av[1]);

	if (wagon_number < 1000 || wagon_number > 9999) {
		printf("Invalid 4-digit number\n");
		return 1;
	}

	int digits[4];
	digits[0] = wagon_number / 1000;
	digits[1] = (wagon_number / 100) % 10;
	digits[2] = (wagon_number / 10) % 10;
	digits[3] = wagon_number % 10;

	if (try_basic_operations(digits))
		return 0;

	if (try_sqrt_operations(digits))
		return 0;

	printf("No solution\n");
	return 1;
}
