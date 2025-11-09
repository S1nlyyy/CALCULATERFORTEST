#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <vector>

#define MAX_HISTORY 100


struct Operation
{
    float num1;
    float num2;
    char operation;
    float result;
    bool isValid;
};


Operation history[MAX_HISTORY];
int historyCount = 0;


void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}


float add(Operation& op)
{
    return op.num1 + op.num2;
}

float subtract(Operation& op)
{
    return op.num1 - op.num2;
}

float multiply(Operation& op)
{
    return op.num1 * op.num2;
}

float divide(Operation& op)
{
    if (op.num2 == 0.0f)
    {
        op.isValid = false;
        printf("Error: Division by zero!\n");
        return 0.0f;
    }
    return op.num1 / op.num2;
}

float power(Operation& op)
{
    return pow(op.num1, op.num2);
}

float root(Operation& op)
{
    if (op.num2 == 0.0f)
    {
        op.isValid = false;
        printf("Error: Root index cannot be zero!\n");
        return 0.0f;
    }
    if (op.num1 < 0 && fmod(1.0f / op.num2, 2.0f) == 0.0f)
    {
        op.isValid = false;
        printf("Error: Even root of negative number!\n");
        return 0.0f;
    }
    return pow(op.num1, 1.0 / op.num2);
}


typedef float (*OperationFunction)(Operation&);

float performOperation(Operation& op, OperationFunction func)
{
    op.isValid = true;
    op.result = func(op);
    return op.result;
}


void addToHistory(const Operation& op)
{
    if (historyCount < MAX_HISTORY)
    {
        history[historyCount] = op;
        historyCount++;
    }
    else
    {

        for (int i = 0; i < MAX_HISTORY - 1; i++)
        {
            history[i] = history[i + 1];
        }
        history[MAX_HISTORY - 1] = op;
    }
}

void showHistory()
{
    if (historyCount == 0)
    {
        printf("History is empty.\n");
        return;
    }

    printf("=== Calculation History ===\n");
    for (int i = 0; i < historyCount; i++)
    {
        if (history[i].isValid)
        {
            printf("%.2f %c %.2f = %.2f\n",
                history[i].num1, history[i].operation,
                history[i].num2, history[i].result);
        }
    }
    printf("===========================\n");
}


void saveHistoryToFile()
{
    FILE* file = fopen("history.txt", "w");
    if (file != NULL)
    {
        for (int i = 0; i < historyCount; i++)
        {
            if (history[i].isValid)
            {
                fprintf(file, "%.2f %c %.2f = %.2f\n",
                    history[i].num1, history[i].operation,
                    history[i].num2, history[i].result);
            }
        }
        fclose(file);
        printf("History saved to file.\n");
    }
    else
    {
        printf("Error: Could not save history to file.\n");
    }
}


void clearHistory()
{
    historyCount = 0;
    printf("History cleared.\n");
}


long long factorial(int n)
{
    if (n < 0)
        return -1;
    if (n == 0 || n == 1)
        return 1;
    long long result = 1;
    for (int i = 2; i <= n; i++)
    {
        result *= i;
    }
    return result;
}


float percentage(float value, float percent)
{
    return (value * percent) / 100.0f;
}

int main()
{
    int choice;

    while (true)
    {
        printf("=== ADVANCED CALCULATOR ===\n");
        printf("1 - Basic Calculator\n");
        printf("2 - Exit\n");
        printf("3 - Show history\n");
        printf("4 - Factorial\n");
        printf("5 - Percentage\n");
        printf("6 - Clear history\n");
        printf("7 - Save history to file\n");
        printf("Choose option: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n')
                ; // Clear input buffer
            continue;
        }
        clearScreen();

        switch (choice)
        {
        case 1:
        {
            Operation op;

            printf("First number: ");
            if (scanf("%f", &op.num1) != 1)
            {
                printf("Invalid input!\n");
                while (getchar() != '\n')
                    ;
                break;
            }

            printf("Operation (+, -, *, /, ^, r): ");
            scanf(" %c", &op.operation);

            printf("Second number: ");
            if (scanf("%f", &op.num2) != 1)
            {
                printf("Invalid input!\n");
                while (getchar() != '\n')
                    ;
                break;
            }

            OperationFunction func = nullptr;


            switch (op.operation)
            {
            case '+':
                func = add;
                break;
            case '-':
                func = subtract;
                break;
            case '*':
                func = multiply;
                break;
            case '/':
                func = divide;
                break;
            case '^':
                func = power;
                break;
            case 'r':
                func = root;
                break;
            default:
                printf("Unknown operation!\n");
                break;
            }

            if (func != nullptr)
            {
                performOperation(op, func);

                if (op.isValid)
                {
                    printf("Result = %.2f\n", op.result);
                    addToHistory(op);
                    printf("Operation saved to history.\n");
                }
            }

            printf("\nPress Enter to continue...");
            getchar();
            getchar();
            break;
        }

        case 2:
        {
            printf("Saving history and exiting...\n");
            saveHistoryToFile();
            return 0;
        }

        case 3:
        {
            showHistory();
            printf("\nPress Enter to continue...");
            getchar();
            getchar();
            break;
        }

        case 4:
        {
            int n;
            printf("Enter number for factorial: ");
            if (scanf("%d", &n) == 1)
            {
                long long result = factorial(n);
                if (result == -1)
                {
                    printf("Error: Factorial is not defined for negative numbers.\n");
                }
                else
                {
                    printf("Factorial of %d = %lld\n", n, result);
                }
            }
            else
            {
                printf("Invalid input!\n");
                while (getchar() != '\n')
                    ;
            }
            printf("\nPress Enter to continue...");
            getchar();
            getchar();
            break;
        }

        case 5:
        {
            float value, percent;
            printf("Enter value: ");
            if (scanf("%f", &value) != 1)
            {
                printf("Invalid input!\n");
                while (getchar() != '\n')
                    ;
                break;
            }
            printf("Enter percentage: ");
            if (scanf("%f", &percent) != 1)
            {
                printf("Invalid input!\n");
                while (getchar() != '\n')
                    ;
                break;
            }

            float result = percentage(value, percent);
            printf("%.2f%% of %.2f = %.2f\n", percent, value, result);

            printf("\nPress Enter to continue...");
            getchar();
            getchar();
            break;
        }

        case 6:
        {
            clearHistory();
            printf("\nPress Enter to continue...");
            getchar();
            getchar();
            break;
        }

        case 7:
        {
            saveHistoryToFile();
            printf("\nPress Enter to continue...");
            getchar();
            getchar();
            break;
        }

        default:
        {
            printf("Invalid option. Try again.\n");
            printf("\nPress Enter to continue...");
            getchar();
            getchar();
            break;
        }
        }
    }
}