
#include <stdio.h>
#include <math.h>

#define MAX 100
#define EPS 0.000000001

// Find highest exponent
int degree(double p[]) {
    for (int i = MAX; i >= 0; i--) {
        if (fabs(p[i]) > EPS)
            return i;
    }
    return -1;
}

// Remove very small values
void clean(double p[]) {
    for (int i = 0; i <= MAX; i++) {
        if (fabs(p[i]) < EPS)
            p[i] = 0;
    }
}

// Create polynomial
void createPolynomial(double p[]) {
    int n, exp;
    double coeff;

    for (int i = 0; i <= MAX; i++)
        p[i] = 0;

    printf("Enter number of terms: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter coefficient and exponent: ");
        scanf("%lf %d", &coeff, &exp);

        if (exp < 0 || exp > 50) {
            printf("Exponent must be between 0 and 50!\n");
            i--;
            continue;
        }

        p[exp] += coeff;
    }

    clean(p);
}

// Display polynomial
void display(double p[]) {
    int d = degree(p);
    int first = 1;

    if (d == -1) {
        printf("0\n");
        return;
    }

    for (int i = d; i >= 0; i--) {
        if (fabs(p[i]) < EPS)
            continue;

        if (!first)
            printf(p[i] > 0 ? " + " : " - ");
        else if (p[i] < 0)
            printf("-");

        double c = fabs(p[i]);

        if (i == 0 || fabs(c - 1) > EPS)
            printf("%.4g", c);

        if (i > 0) {
            printf("x");

            if (i > 1)
                printf("^%d", i);
        }

        first = 0;
    }

    printf("\n");
}

// Addition and subtraction
void addSubtract(double p[], double q[],
                 double result[], int sign) {

    for (int i = 0; i <= MAX; i++) {
        result[i] = p[i] + sign * q[i];
    }

    clean(result);
}

// Multiplication
void multiply(double p[], double q[],
              double result[]) {

    for (int i = 0; i <= MAX; i++)
        result[i] = 0;

    int d1 = degree(p);
    int d2 = degree(q);

    for (int i = 0; i <= d1; i++) {
        for (int j = 0; j <= d2; j++) {
            result[i + j] += p[i] * q[j];
        }
    }

    clean(result);
}

// Division
void divide(double p[], double q[],
            double quotient[], double remainder[]) {

    for (int i = 0; i <= MAX; i++) {
        quotient[i] = 0;
        remainder[i] = p[i];
    }

    int d2 = degree(q);

    if (d2 == -1) {
        printf("Division by zero polynomial is not allowed!\n");
        return;
    }

    int d1 = degree(remainder);

    while (d1 >= d2 && d1 != -1) {

        int exp = d1 - d2;

        double coeff = remainder[d1] / q[d2];

        quotient[exp] += coeff;

        for (int i = 0; i <= d2; i++) {
            remainder[i + exp] -= coeff * q[i];
        }

        clean(remainder);
        d1 = degree(remainder);
    }

    clean(quotient);
}

// Main function
int main() {

    double P[MAX + 1] = {0};
    double Q[MAX + 1] = {0};
    double result[MAX + 1] = {0};

    double quotient[MAX + 1] = {0};
    double remainder[MAX + 1] = {0};

    int choice;

    while (1) {

        printf("\n===== POLYNOMIAL CALCULATOR =====\n");
        printf("1. Create Polynomial P\n");
        printf("2. Create Polynomial Q\n");
        printf("3. Display Polynomials\n");
        printf("4. Addition\n");
        printf("5. Subtraction\n");
        printf("6. Multiplication\n");
        printf("7. Division\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                createPolynomial(P);
                printf("Polynomial P = ");
                display(P);
                break;

            case 2:
                createPolynomial(Q);
                printf("Polynomial Q = ");
                display(Q);
                break;

            case 3:
                printf("P(x) = ");
                display(P);

                printf("Q(x) = ");
                display(Q);
                break;

            case 4:
                addSubtract(P, Q, result, 1);

                printf("Addition = ");
                display(result);
                break;

            case 5:
                addSubtract(P, Q, result, -1);

                printf("Subtraction = ");
                display(result);
                break;

            case 6:
                multiply(P, Q, result);

                printf("Multiplication = ");
                display(result);
                break;

            case 7:
                divide(P, Q, quotient, remainder);

                if (degree(Q) != -1) {
                    printf("Quotient = ");
                    display(quotient);

                    printf("Remainder = ");
                    display(remainder);
                }
                break;

            case 8:
                printf("Thank you for using Polynomial Calculator!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
