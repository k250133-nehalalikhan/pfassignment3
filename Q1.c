#include <stdio.h>
#include <math.h>

void printYear(int year, double remaining) {
    printf("Year %d: Remaining loan = %.2f\n", year, remaining > 0 ? remaining : 0.0);
}

double calculateRepayment(double loan, double interestRate, int years,
                          double installment, double extraPayment, int currentYear) {
    if (loan <= 0.0 || years <= 0) {
        if (loan <= 0.0) {
            printYear(currentYear, 0.0);
        }
        return 0.0;
    }

    loan = loan * (1.0 + interestRate / 100.0);

    double payment = installment + extraPayment;
    if (payment >= loan) {
        payment = loan;
        loan = 0.0;
        printYear(currentYear, loan);
        return payment;
    } else {
        loan -= payment;
        printYear(currentYear, loan);
        return payment + calculateRepayment(loan, interestRate, years - 1,
                                            installment, extraPayment, currentYear + 1);
    }
}

double equalInstallmentSimple(double principal, double interestRate, int years) {
    if (years <= 0) return 0.0;
    if (interestRate == 0.0) return principal / years;

    double r = interestRate / 100.0;
    double denom = 1.0 - pow(1.0 + r, -years);
    if (denom == 0.0) return principal / years;

    return principal * r / denom;
}

int main(void) {
    double loan, rate, extra;
    int years;

    printf("Enter loan amount: ");
    scanf("%lf", &loan);

    printf("Enter interest rate (in percent): ");
    scanf("%lf", &rate);

    printf("Enter number of years: ");
    scanf("%d", &years);

    printf("Enter extra payment per year (0 if none): ");
    scanf("%lf", &extra);


    double installment = equalInstallmentSimple(loan, rate, years);

    printf("\n=============================\n");
    printf("Loan: %.2f\nRate: %.2f%%\nYears: %d\n", loan, rate, years);
    printf("Calculated yearly installment: %.2f\n", installment);

    printf("\nRepayment Schedule:\n");
    double totalPaid = calculateRepayment(loan, rate, years, installment, extra, 1);

    printf("\nTotal paid over %d years = %.2f\n", years, totalPaid);
    printf("=============================\n");

    return 0;
}

