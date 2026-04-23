#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[30];
    char designation[20];
    float salary;
};

struct Employee emp[1000];
int empCount = 0;

/* -------- FILE HANDLING -------- */
void loadFromFile() {
    FILE *fp = fopen("employee.csv", "r");
    if (fp == NULL) return;

    empCount = 0;

    while (empCount < 1000) {
        int result = fscanf(fp, "%d,%29[^,],%19[^,],%f",
                            &emp[empCount].id,
                            emp[empCount].name,
                            emp[empCount].designation,
                            &emp[empCount].salary);

        if (result != 4) break;

        empCount++;
    }

    fclose(fp);
}

void saveToFile() {
    FILE *fp = fopen("employee.csv", "w");
    if (fp == NULL) return;

    for (int i = 0; i < empCount; i++) {
        fprintf(fp, "%d,%s,%s,%.2f\n",
                emp[i].id,
                emp[i].name,
                emp[i].designation,
                emp[i].salary);
    }

    fclose(fp);
}

/* -------- DUPLICATE CHECK -------- */
int isDuplicate(int id) {
    for (int i = 0; i < empCount; i++) {
        if (emp[i].id == id)
            return 1;
    }
    return 0;
}

/* -------- SEARCH -------- */
int findEmployee(int id) {
    for (int i = 0; i < empCount; i++) {
        if (emp[i].id == id)
            return i;
    }
    return -1;
}

/* -------- SALARY CALCULATION -------- */
float calculateNet(float basic, char designation[], float *hra, float *ta, float *tax) {

    if (strcmp(designation, "intern") == 0) {
        *hra = 0;
        *ta = 0;
        *tax = 0;
        return basic;
    }
    else if (strcmp(designation, "developer") == 0) {
        *hra = basic * 0.07;
        *ta = basic * 0.03;
        *tax = basic * 0.05;
    }
    else {
        *hra = basic * 0.10;
        *ta = basic * 0.05;
        *tax = basic * 0.08;
    }

    return basic + *hra + *ta - *tax;
}

/* -------- ADD -------- */
void addEmployee() {
    int n;
    printf("How many employees to add: ");
    scanf("%d", &n);

    for (int i = 0; i < n && empCount < 1000; i++) {

        printf("\nEmployee %d\n", i + 1);

        int id;
        while (1) {
            printf("ID: ");
            scanf("%d", &id);

            if (isDuplicate(id))
                printf("Duplicate ID! Try again.\n");
            else
                break;
        }

        emp[empCount].id = id;

        printf("Name: ");
        scanf("%29s", emp[empCount].name);

        while (1) {
            printf("Designation (manager/developer/intern): ");
            scanf("%19s", emp[empCount].designation);

            if (strcmp(emp[empCount].designation, "manager") == 0) {
                emp[empCount].salary = 50000;
                break;
            }
            else if (strcmp(emp[empCount].designation, "developer") == 0) {
                emp[empCount].salary = 35000;
                break;
            }
            else if (strcmp(emp[empCount].designation, "intern") == 0) {
                emp[empCount].salary = 15000;
                break;
            }
            else {
                printf("Invalid designation! Please enter again.\n");
            }
        }

        empCount++;
    }

    saveToFile();
    printf("Employees added successfully!\n");
}

/* -------- VIEW -------- */
void viewEmployees() {
    printf("\nID\tName\tDesignation\tNet Salary\n");

    for (int i = 0; i < empCount; i++) {

        float hra, ta, tax;
        float net = calculateNet(emp[i].salary, emp[i].designation, &hra, &ta, &tax);

        printf("%d\t%s\t%s\t%.2f\n",
               emp[i].id,
               emp[i].name,
               emp[i].designation,
               net);
    }
}

/* -------- HIGHEST SALARY -------- */
void showHighestSalary() {
    if (empCount == 0) {
        printf("No employees available!\n");
        return;
    }

    float hra, ta, tax;
    float maxNet = calculateNet(emp[0].salary, emp[0].designation, &hra, &ta, &tax);
    int maxIndex = 0;

    for (int i = 1; i < empCount; i++) {

        float net = calculateNet(emp[i].salary, emp[i].designation, &hra, &ta, &tax);

        if (net > maxNet) {
            maxNet = net;
            maxIndex = i;
        }
    }

    printf("\n--- HIGHEST NET SALARY ---\n");
    printf("Name: %s | Net Salary: %.2f\n",
           emp[maxIndex].name,
           maxNet);
}

/* -------- LOWEST SALARY -------- */
void showLowestSalary() {
    if (empCount == 0) {
        printf("No employees available!\n");
        return;
    }

    float hra, ta, tax;
    float minNet = calculateNet(emp[0].salary, emp[0].designation, &hra, &ta, &tax);
    int minIndex = 0;

    for (int i = 1; i < empCount; i++) {

        float net = calculateNet(emp[i].salary, emp[i].designation, &hra, &ta, &tax);

        if (net < minNet) {
            minNet = net;
            minIndex = i;
        }
    }

    printf("\n--- LOWEST NET SALARY ---\n");
    printf("Name: %s | Net Salary: %.2f\n",
           emp[minIndex].name,
           minNet);
}

/* -------- UPDATE -------- */
void updateEmployee() {
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);

    int index = findEmployee(id);

    if (index == -1) {
        printf("Not found!\n");
        return;
    }

    printf("New Name: ");
    scanf("%29s", emp[index].name);

    while (1) {
        printf("New Designation (manager/developer/intern): ");
        scanf("%19s", emp[index].designation);

        if (strcmp(emp[index].designation, "manager") == 0) {
            emp[index].salary = 50000;
            break;
        }
        else if (strcmp(emp[index].designation, "developer") == 0) {
            emp[index].salary = 35000;
            break;
        }
        else if (strcmp(emp[index].designation, "intern") == 0) {
            emp[index].salary = 15000;
            break;
        }
        else {
            printf("Invalid designation! Try again.\n");
        }
    }

    saveToFile();
    printf("Updated successfully!\n");
}

/* -------- DELETE -------- */
void deleteEmployee() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    int index = findEmployee(id);

    if (index == -1) {
        printf("Not found!\n");
        return;
    }

    for (int i = index; i < empCount - 1; i++) {
        emp[i] = emp[i + 1];
    }

    empCount--;

    saveToFile();
    printf("Deleted successfully!\n");
}

/* -------- PAYSLIP -------- */
void generatePayslip() {
    int id;
    printf("Enter ID: ");
    scanf("%d", &id);

    int i = findEmployee(id);

    if (i == -1) {
        printf("Not found!\n");
        return;
    }

    float hra, ta, tax;
    float net = calculateNet(emp[i].salary, emp[i].designation, &hra, &ta, &tax);

    printf("\n------ PAYSLIP ------\n");
    printf("Name: %s\n", emp[i].name);
    printf("Designation: %s\n", emp[i].designation);
    printf("Basic Salary: %.2f\n", emp[i].salary);

    printf("HRA: %.2f\n", hra);
    printf("TA: %.2f\n", ta);
    printf("Tax: %.2f\n", tax);

    printf("----------------------\n");
    printf("Net Salary: %.2f\n", net);
}


/* -------- MAIN -------- */
int main() {

    int choice;
    char adminPass[10] = "admin";
    char enteredPass[10];

    loadFromFile();

    while (1) {

        printf("\n--- PAYROLL SYSTEM ---\n");
        printf("1. Admin Login\n");
        printf("2. Employee Login\n");
        printf("3. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {

            printf("Enter password: ");
            scanf("%9s", enteredPass);

            if (strcmp(adminPass, enteredPass) == 0) {

                int adminChoice;

                while (1) {
                    printf("\n--- ADMIN MENU ---\n");
                    printf("1.Add\n2.View\n3.Update\n4.Delete\n5.Payslip\n6.Highest Salary\n7.Lowest Salary\n8.Back\n");
                    scanf("%d", &adminChoice);

                    if (adminChoice == 1) addEmployee();
                    else if (adminChoice == 2) viewEmployees();
                    else if (adminChoice == 3) updateEmployee();
                    else if (adminChoice == 4) deleteEmployee();
                    else if (adminChoice == 5) generatePayslip();
                    else if (adminChoice == 6) showHighestSalary();
                    else if (adminChoice == 7) showLowestSalary();
                    else if (adminChoice == 8) break;
                    else printf("Invalid!\n");
                }
                

            } else {
                printf("Wrong password!\n");
            }
        }

        else if (choice == 2) {
            int id;
            printf("Enter ID: ");
            scanf("%d", &id);

            int i = findEmployee(id);

            if (i == -1)
                printf("Not found!\n");
            else {
                float hra, ta, tax;
                float net = calculateNet(emp[i].salary, emp[i].designation, &hra, &ta, &tax);

                printf("\n--- EMPLOYEE DETAILS ---\n");
                printf("Name: %s\n", emp[i].name);
                printf("Designation: %s\n", emp[i].designation);

                printf("\n--- SALARY BREAKDOWN ---\n");
                printf("Basic Salary: %.2f\n", emp[i].salary);
                printf("HRA: %.2f\n", hra);
                printf("TA: %.2f\n", ta);
                printf("Tax: %.2f\n", tax);

                printf("--------------------------\n");
                printf("Net Salary: %.2f\n", net);
            }
        }
        

        else if (choice == 3) {
            printf("Exiting program...\n");
            break;
        }
        

        else {
            printf("Invalid choice\n");
        }
    }

    return 0;
}