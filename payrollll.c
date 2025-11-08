#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <stdlib.h>

char id[1000][20], ch;
int age[1000], payrollExists[1000][13], present[1000][13], absent[1000][13], overtimeHours[1000][13], undertimeHours[1000][13], lateMinutes[1000][13], monthsWorked[1000][13];
float salary[1000], perDay[1000], perHour[1000], perMinute[1000], positionSalary[50], thirteenthMonth[1000];
float partialIncome[1000][13], overtimePay[1000][13], absentDeduction[1000][13], undertimeDeduction[1000][13], lateDeduction[1000][13];
float grossIncome[1000][13], sss[1000][13], philhealth[1000][13], pagibig[1000][13], incomeTax[1000][13], totalDeduction[1000][13], netIncome[1000][13];
char name[1000][50], gender[1000][10], position[1000][20], empUser[1000][20], empPass[1000][20];
char adminUser[20] = "group5";
char adminPass[20] = "comprog";
char username[50], password[50], oldPass[20], newPass[20], confirmPass[20], confirm, positionList[50][50];
int n = 0, loginChoice, found, choice, i, j, empIndex, monthChoice, usernameExists, valid, p = 0, editChoice, payrollChoice, posChoice, genChoice, positionCount = 0, m, availableMonths;

void saveData()
{
    FILE *femp = fopen("employees.txt", "w");
    if(femp == NULL)
    return;

    fprintf(femp, "=============================================================\n");
    fprintf(femp, "                      EMPLOYEE'S DATABASE                    \n");
    fprintf(femp, "=============================================================\n");
    fprintf(femp, "FIELD                | INFORMATION\n");
    fprintf(femp, "-------------------------------------------------------------\n");
    for(i = 0; i < n; i++)
    {
        fprintf(femp, "Employee ID          | %s\n", id[i]);
        fprintf(femp, "Full Name            | %s\n", name[i]);
        fprintf(femp, "Position             | %s\n", position[i]);
        fprintf(femp, "Gender               | %s\n", gender[i]);
        fprintf(femp, "Age                  | %d\n", age[i]);
        fprintf(femp, "Monthly Salary       | P%.2f\n", salary[i]);
        fprintf(femp, "Username             | %s\n", empUser[i]);
        fprintf(femp, "Password             | %s\n", empPass[i]);
        fprintf(femp, "-------------------------------------------------------------\n");
    }
    fclose(femp);

    FILE *fpay = fopen("payroll.txt", "w");
    if(fpay == NULL)
    return;

    fprintf(fpay, "=============================================================\n");
    fprintf(fpay, "                      PAYROLL'S DATABASE                     \n");
    fprintf(fpay, "=============================================================\n");
    fprintf(fpay, "FIELD                | INFORMATION\n");
    fprintf(fpay, "-------------------------------------------------------------\n");
    for(i = 0; i < n; i++)
    {
        for(m = 1; m <= 12; m++)
        {
            if(payrollExists[i][m])
            {
                fprintf(fpay, "Employee ID          | %s\n", id[i]);
                fprintf(fpay, "Full Name            | %s\n", name[i]);
                fprintf(fpay, "Month                | %d\n", m);
                fprintf(fpay, "Months Worked        | %d\n", monthsWorked[i][m]);
                fprintf(fpay, "Present Days         | %d\n", present[i][m]);
                fprintf(fpay, "Absent Days          | %d\n", absent[i][m]);
                fprintf(fpay, "Late Minutes         | %d\n", lateMinutes[i][m]);
                fprintf(fpay, "Undertime Hours      | %d\n", undertimeHours[i][m]);
                fprintf(fpay, "Overtime Hours       | %d\n", overtimeHours[i][m]);
                fprintf(fpay, "Partial Income       | P%.2f\n", partialIncome[i][m]);
                fprintf(fpay, "Overtime Pay         | P%.2f\n", overtimePay[i][m]);
                fprintf(fpay, "Absent Deduction     | P%.2f\n", absentDeduction[i][m]);
                fprintf(fpay, "Undertime Deduction  | P%.2f\n", undertimeDeduction[i][m]);
                fprintf(fpay, "Late Deduction       | P%.2f\n", lateDeduction[i][m]);
                fprintf(fpay, "Gross Income         | P%.2f\n", grossIncome[i][m]);
                fprintf(fpay, "SSS Contribution     | P%.2f\n", sss[i][m]);
                fprintf(fpay, "PhilHealth           | P%.2f\n", philhealth[i][m]);
                fprintf(fpay, "Pag-IBIG             | P%.2f\n", pagibig[i][m]);
                fprintf(fpay, "Income Tax           | P%.2f\n", incomeTax[i][m]);
                fprintf(fpay, "Total Deduction      | P%.2f\n", totalDeduction[i][m]);
                fprintf(fpay, "13th Month Pay       | P%.2f\n", thirteenthMonth[i]);
                fprintf(fpay, "Net Income           | P%.2f\n", netIncome[i][m]);
                fprintf(fpay, "-------------------------------------------------------------\n\n");
            }
        }
    }
    fclose(fpay);
}

void loadData()
{
    FILE *femp = fopen("employees.txt", "r");
    if(femp != NULL)
    {
        char dummy[200];

        fgets(dummy, sizeof(dummy), femp);
        fgets(dummy, sizeof(dummy), femp);
        fgets(dummy, sizeof(dummy), femp);
        fgets(dummy, sizeof(dummy), femp);
        fgets(dummy, sizeof(dummy), femp);

        while(!feof(femp))
        {
            if(fscanf(femp, "Employee ID          | %s\n", id[n]) != 1)
            break;

            fscanf(femp, "Full Name            | %[^\n]\n", name[n]);
            fscanf(femp, "Position             | %[^\n]\n", position[n]);
            fscanf(femp, "Gender               | %s\n", gender[n]);
            fscanf(femp, "Age                  | %d\n", &age[n]);
            fscanf(femp, "Monthly Salary       | P%f\n", &salary[n]);
            fscanf(femp, "Username             | %s\n", empUser[n]);
            fscanf(femp, "Password             | %s\n", empPass[n]);
            fgets(dummy, sizeof(dummy), femp);

            perDay[n] = salary[n] / 22.0f;
            perHour[n] = perDay[n] / 8.0f;
            perMinute[n] = perHour[n] / 60.0f;
            n++;
        }
        fclose(femp);
    }

    FILE *fpay = fopen("payroll.txt", "r");
    if(fpay != NULL)
    {
        char dummy[200];
        char tempID[20];

        fgets(dummy, sizeof(dummy), fpay);
        fgets(dummy, sizeof(dummy), fpay);
        fgets(dummy, sizeof(dummy), fpay);
        fgets(dummy, sizeof(dummy), fpay);
        fgets(dummy, sizeof(dummy), fpay);

        while(!feof(fpay))
        {
            if(fscanf(fpay, "Employee ID          | %s\n", tempID) != 1)
            break;

            fscanf(fpay, "Full Name            | %[^\n]\n", dummy);
            fscanf(fpay, "Month                | %d\n", &m);
            

            int idx = -1;
            for(i = 0; i < n; i++)
                if(strcmp(id[i], tempID) == 0)
                idx = i;

            if(idx != -1)
            {
                fscanf(fpay, "Months Worked        | %d\n", &monthsWorked[idx][m]);
                fscanf(fpay, "Present Days         | %d\n", &present[idx][m]);
                fscanf(fpay, "Absent Days          | %d\n", &absent[idx][m]);
                fscanf(fpay, "Late Minutes         | %d\n", &lateMinutes[idx][m]);
                fscanf(fpay, "Undertime Hours      | %d\n", &undertimeHours[idx][m]);
                fscanf(fpay, "Overtime Hours       | %d\n", &overtimeHours[idx][m]);

                fscanf(fpay, "Partial Income       | P%f\n", &partialIncome[idx][m]);
                fscanf(fpay, "Overtime Pay         | P%f\n", &overtimePay[idx][m]);
                fscanf(fpay, "Absent Deduction     | P%f\n", &absentDeduction[idx][m]);
                fscanf(fpay, "Undertime Deduction  | P%f\n", &undertimeDeduction[idx][m]);
                fscanf(fpay, "Late Deduction       | P%f\n", &lateDeduction[idx][m]);

                fscanf(fpay, "Gross Income         | P%f\n", &grossIncome[idx][m]);
                fscanf(fpay, "SSS Contribution     | P%f\n", &sss[idx][m]);
                fscanf(fpay, "PhilHealth           | P%f\n", &philhealth[idx][m]);
                fscanf(fpay, "Pag-IBIG             | P%f\n", &pagibig[idx][m]);
                fscanf(fpay, "Income Tax           | P%f\n", &incomeTax[idx][m]);
                fscanf(fpay, "Total Deduction      | P%f\n", &totalDeduction[idx][m]);
                fscanf(fpay, "13th Month Pay       | P%f\n", &thirteenthMonth[idx]);
                fscanf(fpay, "Net Income           | P%f\n", &netIncome[idx][m]);

                fgets(dummy, sizeof(dummy), fpay);
                payrollExists[idx][m] = 1;
            }
        }
        fclose(fpay);
    }
}

void savePositions()
{
    FILE *fp = fopen("positions.txt", "w");
    if(fp == NULL)
    return;

    fprintf(fp, "=============================================================\n");
    fprintf(fp, "                      POSITIONS DATABASE                     \n");
    fprintf(fp, "=============================================================\n");
    fprintf(fp, "FIELD                | INFORMATION\n");
    fprintf(fp, "-------------------------------------------------------------\n");
    for(i = 0; i < positionCount; i++)
    {
        fprintf(fp, "Position Name:        | %s\n", positionList[i]);
        fprintf(fp, "Monthly Salary:       | P%.2f\n", positionSalary[i]);
        fprintf(fp, "-------------------------------------------------------------\n");
    }
    fclose(fp);
}

void loadPositions()
{
    FILE *fp = fopen("positions.txt", "r");
    if(fp == NULL)
    {
        strcpy(positionList[0], "Department Chairperson"); positionSalary[0] = 60000;
        strcpy(positionList[1], "Program Head"); positionSalary[1] = 45000;
        strcpy(positionList[2], "Programmer / Developer"); positionSalary[2] = 40000;
        strcpy(positionList[3], "Laboratory Technician"); positionSalary[3] = 30000;
        strcpy(positionList[4], "MIS Staff"); positionSalary[4] = 25000;
        strcpy(positionList[5], "IT Support"); positionSalary[5] = 20000;
        strcpy(positionList[6], "Research Assistant"); positionSalary[6] = 15000;
        positionCount = 7;

        savePositions();
        return;
    }

    char temp[200];
    positionCount = 0;

    for(i = 0; i < 5; i++)
    fgets(temp, sizeof(temp), fp);
    while(!feof(fp))
    {
        if(fscanf(fp, "Position Name:        | %[^\n]\n", positionList[positionCount]) != 1)
        break;
        fscanf(fp, "Monthly Salary:       | P%f\n", &positionSalary[positionCount]);
        fgets(temp, sizeof(temp), fp);
        positionCount++;

        if(positionCount >= 50)
        break;
    }
    fclose(fp);
}

int main()
{
    loadPositions();
    loadData();
    do
    {
        printf("\n============================================\n");
        printf("                  LOGIN PAGE                \n");
        printf("============================================\n");
        printf("[1] Admin Login\n");
        printf("[2] Employee Login\n");
        printf("[3] Exit\n");
        printf("============================================\n");
        printf("Enter choice: ");
        if(scanf("%d", &loginChoice) != 1)
        {
            fflush(stdin); loginChoice = 0; 
        }

        if(loginChoice == 1)
        {
            system("cls");
            printf("\n============================================\n");
            printf("                 ADMIN LOGIN                \n");
            printf("============================================\n");

            printf("Username : ");
            scanf("%s", username);
            printf("Password : ");
            p = 0;
            while(1)
            {
                ch = getch();
                if(ch == 13)
                break;
                else if(ch == 8)
                {
                    if(p > 0)
                    {
                        p--; printf("\b \b");
                    }
                }
                else
                {
                    password[p++] = ch;
                    printf("*");
                }
            }
            password[p] = '\0';
            printf("\n============================================\n");
            printf("\n");

            if(strcmp(username, adminUser) == 0 && strcmp(password, adminPass) == 0)
            {
                system("cls");
                printf("\n\033[33mLogin Successful! Welcome, Admin.\033[0m\n");

                do
                {
                    printf("\n============================================\n");
                    printf("                 ADMIN MENU                 \n");
                    printf("============================================\n");
                    printf("[1] Add Employee\n");
                    printf("[2] View Employees\n");
                    printf("[3] Edit Employee\n");
                    printf("[4] Delete Employee\n");
                    printf("[5] Add Payroll\n");
                    printf("[6] View Payroll\n");
                    printf("[7] Manage Positions\n");
                    printf("[8] Logout\n");
                    printf("============================================\n");
                    printf("Enter choice: ");

                    if(scanf("%d", &choice) != 1)
                    {
                        fflush(stdin); choice = 0;
                    }   
                    system("cls");

                    switch(choice)
                    {
                    case 1:
                        system("cls");
                        printf("\n============================================\n");
                        printf("              ADD EMPLOYEE                  \n");
                        printf("============================================\n");
                        printf("Enter Employee ID     : ");
                        while(1)
                        {
                            valid = 1;
                            scanf("%s", id[n]);

                            if(strlen(id[n]) != 10)
                            valid = 0;
                            for(i = 0; i < 8 && valid; i++)
                            {
                                if(id[n][i] < '0' || id[n][i] > '9')
                                valid = 0;
                            }

                            if(valid && id[n][8] != '-')
                            valid = 0;
                            if(valid && (id[n][9] < 'A' || id[n][9] > 'Z'))
                            valid = 0;

                            if(!valid)
                            {
                                printf("\033[31mInvalid format! Use ID like 20250853-S.\033[0m\nEnter Employee ID     : ");
                                continue;
                            }

                            found = -1;
                            for(i = 0; i < n; i++)
                            {
                                if(strcmp(id[i], id[n]) == 0)
                                {
                                    found = i;
                                    break;
                                }
                            }

                            if(found != -1)
                            {
                                printf("\033[31mError: Employee ID already exists!\033[0m\nEnter Employee ID     : ");
                                continue;                       
                            }
                            break;
                        }
                        system("cls");
                        printf("\n============================================\n");
                        printf("              ADD EMPLOYEE                  \n");
                        printf("============================================\n");
                        printf("Enter Name            : ");
                        scanf(" %[^\n]", name[n]);
                        system("cls");
                        system("cls");
                        printf("\n============================================\n");
                        printf("              ADD EMPLOYEE                  \n");
                        printf("============================================\n");
                        printf("Select Position:\n");
                        for(i = 0; i < positionCount; i++)
                        {
                            printf("[%d] %s\n", i + 1, positionList[i]);
                        }
                        printf("Enter choice          : ");

                        while(1)
                        {
                            if(scanf("%d", &posChoice) != 1)
                            {
                                while (getchar() != '\n');
                                printf("\033[31mInvalid input!\033[0m\nEnter again (1-%d)     : ", positionCount);
                                continue;
                            }
                            if(posChoice < 1 || posChoice > positionCount)
                            {
                                printf("\033[31mInvalid choice!\033[0m\nPlease enter 1-%d      : ", positionCount);
                                continue;
                            }
                            break;
                        }

                        strcpy(position[n], positionList[posChoice - 1]);
                        salary[n] = positionSalary[posChoice - 1];
                        
                        system("cls");
                        printf("\033[32mPosition set as %s with P%.2f monthly salary.\033[0m\n",
                            position[n], salary[n]);
                        printf("\n============================================\n");
                        printf("              ADD EMPLOYEE                  \n");
                        printf("============================================\n");
                        printf("Select Gender:\n");
                        printf("[1] Male\n");
                        printf("[2] Female\n");
                        printf("Enter choice          : ");
                        while(1)
                        {
                            if(scanf("%d", &genChoice) != 1)
                            {
                                while(getchar() != '\n');
                                printf("\033[31mInvalid input!\033[0m\nEnter again (1-2)     : ");
                                continue;
                            }
                            if(genChoice < 1 || genChoice > 2)
                            {
                                printf("\033[31mInvalid choice!\033[0m\nPlease enter 1-2      : ");
                                continue;
                            }
                            break;
                        }

                        switch(genChoice)
                        {
                            case 1:
                                strcpy(gender[n], "Male");
                            break;

                            case 2:
                                strcpy(gender[n], "Female");
                            break;
                        }
                        system("cls");
                        printf("\n============================================\n");
                        printf("              ADD EMPLOYEE                  \n");
                        printf("============================================\n");
                        printf("Enter Age             : ");
                        while(1)
                        {
                            if(scanf("%d",&age[n])!=1)
                            {
                                while(getchar()!='\n');
                                printf("\033[31mInvalid!\033[0m\nEnter Age             : ");
                                continue;
                            }
                            if(age[n]<0)
                            {
                                printf("\033[31mAge cannot be negative.\033[0m\nEnter again           : ");
                                continue;
                            }
                            break;
                        }
                        system("cls");
                        printf("\n============================================\n");
                        printf("              ADD EMPLOYEE                  \n");
                        printf("============================================\n");
                        printf("Set Employee Username : ");
                        scanf("%s", empUser[n]);
                        while(1)
                        {
                            usernameExists = 0;
                            for(i = 0; i < n; i++)
                            {
                                if(strcmp(empUser[n], empUser[i]) == 0)
                                {
                                    usernameExists = 1;
                                    break;
                                }
                            }
                            if(usernameExists)
                            {
                                printf("\033[31mUsername already exists!\033[0m\nSet Another Username  : ");
                                scanf("%s", empUser[n]);
                            }
                            else
                            break;
                        }
                        printf("Set Employee Password : ");
                        while(1)
                        {
                            scanf("%s", empPass[n]);
                            int len = strlen(empPass[n]);
                            int hasUpper = 0, hasNumber = 0, hasSpecial = 0;

                            if(len < 8)
                            {
                                printf("\033[31mPassword must be at least 8 characters.\n\033[0mSet Employee Password : ");
                                continue;
                            }

                            for(i = 0; i < len; i++)
                            {
                                if(empPass[n][i] >= 'A' && empPass[n][i] <= 'Z')
                                hasUpper = 1;
                                else if(empPass[n][i] >= '0' && empPass[n][i] <= '9')
                                hasNumber = 1;
                                else
                                hasSpecial = 1;
                            }
                            if(hasUpper && hasNumber && hasSpecial)
                            break;

                            printf("\033[31mPassword must have 1 uppercase, 1 number, and 1 special character.\n\033[0mSet Employee Password : ");
                        }

                        perDay[n] = salary[n] / 22.0f;
                        perHour[n] = perDay[n] / 8.0f;
                        perMinute[n] = perHour[n] / 60.0f;

                        system("cls");
                        printf("\n============================================\n");
                        printf("\033[32mEmployee %s added successfully!\033[0m\n", name[n]);
                        printf("\033[34mPayroll must be added separately via Add Payroll.\033[0m\n");
                        printf("============================================\n");
                        n++;
                        saveData();
                        break;

                    case 2:
                    system("cls");
                    printf("\n========================================================================================================\n");
                    printf("                                           EMPLOYEE LIST                                                \n");
                    printf("========================================================================================================\n");
                    if(n == 0)
                    {
                        printf("\033[31mNo employees found!\033[0m\n");
                    }
                    else
                    {
                        printf("%-5s | %-12s | %-25s | %-15s | %-8s | %-6s | %-12s\n", 
                            "No.", "Employee ID", "Name", "Position", "Gender", "Age", "Username");
                            printf("--------------------------------------------------------------------------------------------------------\n");
                            for(i = 0; i < n; i++)
                            {
                                printf("%-5d | %-12s | %-25s | %-15s | %-8s | %-6d | %-12s\n",
                                    i+1, id[i], name[i], position[i], gender[i], age[i], empUser[i]);
                                }
                                printf("--------------------------------------------------------------------------------------------------------\n");
                                printf("Total Employees: %d\n", n);
                            }
                            printf("========================================================================================================\n");
                            system("pause");
                            system("cls");
                            saveData();
                            break;

                    case 3:
                        system("cls");
                        if(n == 0)
                        {
                            printf("\033[31mNo employees to edit.\033[0m\n"); break;
                        }
                        printf("\n=============================================================\n");
                        printf("                    EMPLOYEE LIST (EDIT)                     \n");
                        printf("=============================================================\n");
                        printf("%-5s | %-12s | %-25s | %-15s\n", "No.", "Employee ID", "Name", "Position");
                        printf("-------------------------------------------------------------\n");
                        for(i = 0; i < n; i++)
                        {
                            printf("%-5d | %-12s | %-25s | %-15s\n", i+1, id[i], name[i], position[i]);
                        }
                        printf("-------------------------------------------------------------\n");
                        printf("Total Employees: %d\n", n);
                        printf("=============================================================\n");
                        printf("Choose employee number to edit (1-%d): ", n);
                        if(scanf("%d", &choice) != 1)
                        {
                            fflush(stdin); choice = 0;
                        }
                        if(choice < 1 || choice > n)
                        {
                            system("cls");
                            printf("\033[31mInvalid selection.\033[0m\n");
                            break;
                        }
                        empIndex = choice - 1;

                        while(1)
                        {
                            system("cls");
                            printf("\n============================================\n");
                            printf("               EDIT EMPLOYEE                 \n");
                            printf("============================================\n");
                            printf("Selected Employee: %s (ID: %s)\n", name[empIndex], id[empIndex]);
                            printf("============================================\n");
                            printf("[1] Edit Personal Details\n");
                            printf("[2] Edit Payroll\n");
                            printf("[3] Back\n");
                            printf("============================================\n");
                            printf("Enter choice: ");
                            if(scanf("%d", &choice) != 1)
                            {
                                fflush(stdin); choice = 0; 
                            }
                            system("cls");

                            if(choice == 1)
                            {
                                do
                                {
                                    printf("\n============================================\n");
                                    printf("           EDIT PERSONAL DETAILS            \n");
                                    printf("============================================\n");
                                    printf("[1] Employee ID\n");
                                    printf("[2] Name\n");
                                    printf("[3] Position\n");
                                    printf("[4] Gender\n");
                                    printf("[5] Age\n");
                                    printf("[6] Username\n");
                                    printf("[7] Password\n");
                                    printf("[8] Back\n");
                                    printf("============================================\n");
                                    printf("Choose what to edit: ");
                                    if(scanf("%d", &editChoice) != 1)
                                    {
                                        fflush(stdin); editChoice = 0; 
                                    }

                                    switch(editChoice)
                                    {
                                    case 1:
                                        system("cls");
                                        printf("\n============================================\n");
                                        printf("               CURRENT DETAILS              \n");
                                        printf("============================================\n");
                                        printf("Employee ID     : %s\n", id[empIndex]);
                                        printf("Name            : %s\n", name[empIndex]);
                                        printf("Position        : %s\n", position[empIndex]);
                                        printf("Gender          : %s\n", gender[empIndex]);
                                        printf("Age             : %d\n", age[empIndex]);
                                        printf("Monthly Salary  : P%.2f\n", salary[empIndex]);
                                        printf("Username        : %s\n", empUser[empIndex]);
                                        printf("Password        : %s\n", empPass[empIndex]);
                                        printf("============================================\n");
                                        printf("Enter new details:\n");
                                        printf("New Employee ID : ");
                                        while(1)
                                        {
                                            int valid = 1;
                                            scanf("%s", id[empIndex]);

                                            if(strlen(id[empIndex]) != 10)
                                            valid = 0;
                                            for(i = 0; i < 8 && valid; i++)
                                            {
                                                if(id[empIndex][i] < '0' || id[empIndex][i] > '9')
                                                valid = 0;
                                            }
                                            if(valid && id[empIndex][8] != '-')
                                            valid = 0;
                                            if(valid && (id[empIndex][9] < 'A' || id[empIndex][9] > 'Z'))
                                            valid = 0;

                                            if(!valid)
                                            {
                                                printf("\033[31mInvalid format! Use ID like 20250853-S.\033[0m\nEnter Employee ID     : ");
                                                continue;
                                            }

                                            found = -1;
                                            for(i = 0; i < n; i++)
                                            {
                                                if(strcmp(id[empIndex], id[empIndex]) == 0)
                                                {
                                                    found = i;
                                                    break;
                                                }
                                            }

                                            if(found != -1)
                                            {
                                                printf("\033[31mError: Employee ID already exists!\033[0m\nEnter Employee ID     : ");
                                                continue;                       
                                            }
                                            break;
                                        }
                                        break;

                                    case 2:
                                        system("cls");
                                        printf("\n============================================\n");
                                        printf("               CURRENT DETAILS              \n");
                                        printf("============================================\n");
                                        printf("Employee ID     : %s\n", id[empIndex]);
                                        printf("Name            : %s\n", name[empIndex]);
                                        printf("Position        : %s\n", position[empIndex]);
                                        printf("Gender          : %s\n", gender[empIndex]);
                                        printf("Age             : %d\n", age[empIndex]);
                                        printf("Monthly Salary  : P%.2f\n", salary[empIndex]);
                                        printf("Username        : %s\n", empUser[empIndex]);
                                        printf("Password        : %s\n", empPass[empIndex]);
                                        printf("============================================\n");
                                        printf("Enter new details:\n");
                                        printf("New Name        : ");
                                        scanf(" %[^\n]", name[empIndex]);

                                    case 3:
                                        system("cls");
                                        printf("\n============================================\n");
                                        printf("               CURRENT DETAILS              \n");
                                        printf("============================================\n");
                                        printf("Employee ID     : %s\n", id[empIndex]);
                                        printf("Name            : %s\n", name[empIndex]);
                                        printf("Position        : %s\n", position[empIndex]);
                                        printf("Gender          : %s\n", gender[empIndex]);
                                        printf("Age             : %d\n", age[empIndex]);
                                        printf("Monthly Salary  : P%.2f\n", salary[empIndex]);
                                        printf("Username        : %s\n", empUser[empIndex]);
                                        printf("Password        : %s\n", empPass[empIndex]);
                                        printf("============================================\n");
                                        printf("Enter new details:\n");
                                        printf("Select New Position:\n");
                                        for(i = 0; i < positionCount; i++)
                                        {
                                            printf("[%d] %s\n", i + 1, positionList[i]);
                                        }
                                        printf("Enter choice          : ");

                                        while(1)
                                        {
                                            if(scanf("%d", &posChoice) != 1)
                                            {
                                                while (getchar() != '\n');
                                                printf("\033[31mInvalid input!\033[0m\nEnter again (1-%d)     : ", positionCount);
                                                continue;
                                            }
                                            if(posChoice < 1 || posChoice > positionCount)
                                            {
                                                printf("\033[31mInvalid choice!\033[0m\nPlease enter 1-%d      : ", positionCount);
                                                continue;
                                            }
                                            break;
                                        }

                                        strcpy(position[empIndex], positionList[posChoice - 1]);
                                        salary[empIndex] = positionSalary[posChoice - 1];
                                        perDay[empIndex] = salary[empIndex] / 22.0f;
                                        perHour[empIndex] = perDay[empIndex] / 8.0f;
                                        perMinute[empIndex] = perHour[empIndex] / 60.0f;    
                                        break;

                                    case 4:
                                        system("cls");
                                        printf("\n============================================\n");
                                        printf("               CURRENT DETAILS              \n");
                                        printf("============================================\n");
                                        printf("Employee ID     : %s\n", id[empIndex]);
                                        printf("Name            : %s\n", name[empIndex]);
                                        printf("Position        : %s\n", position[empIndex]);
                                        printf("Gender          : %s\n", gender[empIndex]);
                                        printf("Age             : %d\n", age[empIndex]);
                                        printf("Monthly Salary  : P%.2f\n", salary[empIndex]);
                                        printf("Username        : %s\n", empUser[empIndex]);
                                        printf("Password        : %s\n", empPass[empIndex]);
                                        printf("============================================\n");
                                        printf("Enter new details:\n");
                                        printf("Select New Gender:\n");
                                        printf("[1] Male\n");
                                        printf("[2] Female\n");
                                        printf("Enter choice    : ");
                                        while(1)
                                        {
                                            if(scanf("%d", &genChoice) != 1)
                                            {
                                                while(getchar() != '\n');
                                                printf("\033[31mInvalid input!\nEnter again 1-2 : \033[0m");
                                                continue;
                                            }
                                            if(genChoice < 1 || genChoice > 2)
                                            {
                                                printf("\033[31mInvalid choice!\nEnter Again 1-2 : \033[0m");
                                                continue;
                                            }
                                            break;
                                        }

                                        switch(genChoice)
                                        {
                                            case 1:
                                                strcpy(gender[empIndex], "Male");
                                            break;

                                            case 2:
                                                strcpy(gender[empIndex], "Female");
                                            break;
                                        }
                                        break;

                                    case 5:
                                        system("cls");
                                        printf("\n============================================\n");
                                        printf("               CURRENT DETAILS              \n");
                                        printf("============================================\n");
                                        printf("Employee ID     : %s\n", id[empIndex]);
                                        printf("Name            : %s\n", name[empIndex]);
                                        printf("Position        : %s\n", position[empIndex]);
                                        printf("Gender          : %s\n", gender[empIndex]);
                                        printf("Age             : %d\n", age[empIndex]);
                                        printf("Monthly Salary  : P%.2f\n", salary[empIndex]);
                                        printf("Username        : %s\n", empUser[empIndex]);
                                        printf("Password        : %s\n", empPass[empIndex]);
                                        printf("============================================\n");
                                        printf("Enter new details:\n");
                                        printf("New Age         : ");
                                        while(1)
                                        {
                                            if(scanf("%d",&age[empIndex])!=1)
                                            {
                                                while(getchar()!='\n');
                                                printf("\033[31mInvalid!\033[0m\nEnter age       : ");
                                                continue;
                                            }
                                            if(age[empIndex]<0)
                                            {
                                                printf("\033[31mAge cannot be negative.\033[0m\nEnter again     : ");
                                                continue;
                                            }
                                            break;
                                        }
                                        break;

                                    case 6:
                                        system("cls");
                                        printf("\n============================================\n");
                                        printf("               CURRENT DETAILS              \n");
                                        printf("============================================\n");
                                        printf("Employee ID     : %s\n", id[empIndex]);
                                        printf("Name            : %s\n", name[empIndex]);
                                        printf("Gender          : %s\n", gender[empIndex]);
                                        printf("Position        : %s\n", position[empIndex]);
                                        printf("Age             : %d\n", age[empIndex]);
                                        printf("Monthly Salary  : P%.2f\n", salary[empIndex]);
                                        printf("Username        : %s\n", empUser[empIndex]);
                                        printf("Password        : %s\n", empPass[empIndex]);
                                        printf("============================================\n");
                                        printf("Enter new details:\n");
                                        printf("New Username    : ");
                                        scanf("%s", empUser[empIndex]);
                                        while(1)
                                        {
                                            usernameExists = 0;
                                            for(i = 0; i < n; i++)
                                            {
                                                if(strcmp(empUser[n], empUser[i]) == 0)
                                                {
                                                    usernameExists = 1;
                                                    break;
                                                }
                                            }
                                            if(usernameExists)
                                            {
                                                printf("\033[31mUsername already exists!\033[0m\nSet Another Username  : ");
                                                scanf("%s", empUser[n]);
                                            }
                                            else
                                            break;
                                        }
                                        break;

                                    case 7:
                                        system("cls");
                                        printf("\n============================================\n");
                                        printf("               CURRENT DETAILS              \n");
                                        printf("============================================\n");
                                        printf("Employee ID     : %s\n", id[empIndex]);
                                        printf("Name            : %s\n", name[empIndex]);
                                        printf("Gender          : %s\n", gender[empIndex]);
                                        printf("Position        : %s\n", position[empIndex]);
                                        printf("Age             : %d\n", age[empIndex]);
                                        printf("Monthly Salary  : P%.2f\n", salary[empIndex]);
                                        printf("Username        : %s\n", empUser[empIndex]);
                                        printf("Password        : %s\n", empPass[empIndex]);
                                        printf("============================================\n");
                                        printf("Enter new details:\n");
                                        printf("New Password    : ");
                                        while(1)
                                        {
                                            scanf("%s", empPass[n]);
                                            int len = strlen(empPass[n]);
                                            int hasUpper = 0, hasNumber = 0, hasSpecial = 0;

                                            if(len < 8)
                                            {
                                                printf("\033[31mPassword must be at least 8 characters.\n\033[0mSet Employee Password : ");
                                                continue;
                                            }

                                            for(i = 0; i < len; i++)
                                            {
                                                if(empPass[n][i] >= 'A' && empPass[n][i] <= 'Z')
                                                hasUpper = 1;
                                                else if(empPass[n][i] >= '0' && empPass[n][i] <= '9')
                                                hasNumber = 1;
                                                else
                                                hasSpecial = 1;
                                            }
                                            if(hasUpper && hasNumber && hasSpecial)
                                            break;

                                            printf("\033[31mPassword must have 1 uppercase, 1 number, and 1 special character.\n\033[0mSet Employee Password : ");
                                        }
                                        break;

                                    case 8:
                                        break;

                                    default:
                                        printf("\033[31mInvalid choice!\033[0m\n");
                                        system("pause");
                                        system("cls");
                                    }
                                    if (editChoice >= 1 && editChoice <= 8)
                                    {
                                        system("cls");
                                        printf("\033[32mPersonal details updated successfully!\033[0m\n");
                                    }
                                }
                                while(editChoice != 8);
                            }

                            else if(choice == 2)
                            {
                                printf("\nEnter Month to Edit Payroll (1-12): ");
                                scanf("%d", &monthChoice);
                                if(!payrollExists[empIndex][monthChoice])
                                {
                                    system("cls");
                                    printf("\033[31mPayroll for month %d not found. Add payroll first.\033[0m\n", monthChoice);
                                }
                                else
                                {
                                    do
                                    {
                                        printf("\n============================================\n");
                                        printf("           EDIT PAYROLL (MONTH %d)          \n", monthChoice);
                                        printf("============================================\n");
                                        printf("[1] Days Present\n");
                                        printf("[2] Late Minutes\n");
                                        printf("[3] Undertime Hours\n");
                                        printf("[4] Overtime Hours\n");
                                        printf("[5] Months Worked\n");
                                        printf("[5] Back\n");
                                        printf("============================================\n");
                                        printf("Choose what to edit: ");
                                        if(scanf("%d", &payrollChoice) != 1)
                                        {
                                            fflush(stdin); payrollChoice = 0; 
                                        }

                                        switch(payrollChoice)
                                        {
                                            case 1:
                                                system("cls");
                                                printf("\n============================================\n");
                                                printf("      CURRENT PAYROLL FOR %s (MONTH %d)     \n", name[empIndex], monthChoice);
                                                printf("============================================\n");
                                                printf("Months Worked      : %d\n", monthsWorked[empIndex][monthChoice]);
                                                printf("Present Days       : %d\n", present[empIndex][monthChoice]);
                                                printf("Absent Days        : %d\n", absent[empIndex][monthChoice]);
                                                printf("Late (minutes)     : %d\n", lateMinutes[empIndex][monthChoice]);
                                                printf("Undertime (hours)  : %d\n", undertimeHours[empIndex][monthChoice]);
                                                printf("Overtime (hours)   : %d\n", overtimeHours[empIndex][monthChoice]);
                                                printf("Partial Income     : P%.2f\n", partialIncome[empIndex][monthChoice]);
                                                printf("Overtime Pay       : P%.2f\n", overtimePay[empIndex][monthChoice]);
                                                printf("SSS                : P%.2f\n", sss[empIndex][monthChoice]);
                                                printf("PhilHealth         : P%.2f\n", philhealth[empIndex][monthChoice]);
                                                printf("Pag-IBIG           : P%.2f\n", pagibig[empIndex][monthChoice]);
                                                printf("Income Tax         : P%.2f\n", incomeTax[empIndex][monthChoice]);
                                                printf("Gross Income       : P%.2f\n", grossIncome[empIndex][monthChoice]);
                                                printf("Total Deduction    : P%.2f\n", totalDeduction[empIndex][monthChoice]);
                                                if(monthChoice == 12)
                                                {
                                                    printf("13th Month Pay : P%.2f\n", thirteenthMonth[empIndex]);
                                                }
                                                printf("Net Income         : P%.2f\n", netIncome[empIndex][monthChoice]);
                                                printf("============================================\n");
                                                printf("Enter new values:\n");
                                                printf("Days Present       : ");
                                                while(1)
                                                {
                                                    if(scanf("%d",&present[empIndex][monthChoice])!=1)
                                                    {
                                                        while(getchar()!='\n');
                                                        printf("\033[31mInvalid!\033[0m\nDays Present       : ");
                                                        continue;
                                                    }
                                                    if(present[empIndex][monthChoice]<0)
                                                    {
                                                        printf("\033[31mDays cannot be negative.\033[0m\nEnter again        : ");
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                absent[empIndex][monthChoice] = 22 - present[empIndex][monthChoice];
                                                break;

                                            case 2:
                                                system("cls");
                                                printf("\n============================================\n");
                                                printf("      CURRENT PAYROLL FOR %s (MONTH %d)     \n", name[empIndex], monthChoice);
                                                printf("============================================\n");
                                                printf("Months Worked      : %d\n", monthsWorked[empIndex][monthChoice]);
                                                printf("Present Days       : %d\n", present[empIndex][monthChoice]);
                                                printf("Absent Days        : %d\n", absent[empIndex][monthChoice]);
                                                printf("Late (minutes)     : %d\n", lateMinutes[empIndex][monthChoice]);
                                                printf("Undertime (hours)  : %d\n", undertimeHours[empIndex][monthChoice]);
                                                printf("Overtime (hours)   : %d\n", overtimeHours[empIndex][monthChoice]);
                                                printf("Partial Income     : P%.2f\n", partialIncome[empIndex][monthChoice]);
                                                printf("Overtime Pay       : P%.2f\n", overtimePay[empIndex][monthChoice]);
                                                printf("SSS                : P%.2f\n", sss[empIndex][monthChoice]);
                                                printf("PhilHealth         : P%.2f\n", philhealth[empIndex][monthChoice]);
                                                printf("Pag-IBIG           : P%.2f\n", pagibig[empIndex][monthChoice]);
                                                printf("Income Tax         : P%.2f\n", incomeTax[empIndex][monthChoice]);
                                                printf("Gross Income       : P%.2f\n", grossIncome[empIndex][monthChoice]);
                                                printf("Total Deduction    : P%.2f\n", totalDeduction[empIndex][monthChoice]);
                                                if(monthChoice == 12)
                                                {
                                                    printf("13th Month Pay : P%.2f\n", thirteenthMonth[empIndex]);
                                                }
                                                printf("Net Income         : P%.2f\n", netIncome[empIndex][monthChoice]);
                                                printf("============================================\n");
                                                printf("Enter new values:\n");
                                                printf("Late Minutes       : ");
                                                while(1)
                                                {
                                                    if(scanf("%d",&lateMinutes[empIndex][monthChoice])!=1)
                                                    {
                                                        while(getchar()!='\n');
                                                        printf("\033[31mInvalid!\033[0m\nLate Minutes       : ");
                                                        continue;
                                                    }
                                                    if(lateMinutes[empIndex][monthChoice]<0)
                                                    {
                                                        printf("\033[31mMinutes cannot be negative.\033[0m\nEnter again        : ");
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                break;

                                            case 3:
                                                system("cls");
                                                printf("\n============================================\n");
                                                printf("      CURRENT PAYROLL FOR %s (MONTH %d)     \n", name[empIndex], monthChoice);
                                                printf("============================================\n");
                                                printf("Months Worked      : %d\n", monthsWorked[empIndex][monthChoice]);
                                                printf("Present Days       : %d\n", present[empIndex][monthChoice]);
                                                printf("Absent Days        : %d\n", absent[empIndex][monthChoice]);
                                                printf("Late (minutes)     : %d\n", lateMinutes[empIndex][monthChoice]);
                                                printf("Undertime (hours)  : %d\n", undertimeHours[empIndex][monthChoice]);
                                                printf("Overtime (hours)   : %d\n", overtimeHours[empIndex][monthChoice]);
                                                printf("Partial Income     : P%.2f\n", partialIncome[empIndex][monthChoice]);
                                                printf("Overtime Pay       : P%.2f\n", overtimePay[empIndex][monthChoice]);
                                                printf("SSS                : P%.2f\n", sss[empIndex][monthChoice]);
                                                printf("PhilHealth         : P%.2f\n", philhealth[empIndex][monthChoice]);
                                                printf("Pag-IBIG           : P%.2f\n", pagibig[empIndex][monthChoice]);
                                                printf("Income Tax         : P%.2f\n", incomeTax[empIndex][monthChoice]);
                                                printf("Gross Income       : P%.2f\n", grossIncome[empIndex][monthChoice]);
                                                printf("Total Deduction    : P%.2f\n", totalDeduction[empIndex][monthChoice]);
                                                if(monthChoice == 12)
                                                {
                                                    printf("13th Month Pay : P%.2f\n", thirteenthMonth[empIndex]);
                                                }
                                                printf("Net Income         : P%.2f\n", netIncome[empIndex][monthChoice]);
                                                printf("============================================\n");
                                                printf("Enter new values:\n");
                                                printf("Undertime Hours    : ");
                                                while(1)
                                                {
                                                    if(scanf("%d",&undertimeHours[empIndex][monthChoice])!=1)
                                                    {
                                                        while(getchar()!='\n');
                                                        printf("\033[31mInvalid!\033[0m\nUndertime Hours    : ");
                                                        continue;
                                                    }
                                                    if(undertimeHours[empIndex][monthChoice]<0)
                                                    {
                                                        printf("\033[31mHours cannot be negative.\033[0m\nEnter again        : ");
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                break;

                                            case 4:
                                                system("cls");
                                                printf("\n============================================\n");
                                                printf("      CURRENT PAYROLL FOR %s (MONTH %d)     \n", name[empIndex], monthChoice);
                                                printf("============================================\n");
                                                printf("Months Worked      : %d\n", monthsWorked[empIndex][monthChoice]);
                                                printf("Present Days       : %d\n", present[empIndex][monthChoice]);
                                                printf("Absent Days        : %d\n", absent[empIndex][monthChoice]);
                                                printf("Late (minutes)     : %d\n", lateMinutes[empIndex][monthChoice]);
                                                printf("Undertime (hours)  : %d\n", undertimeHours[empIndex][monthChoice]);
                                                printf("Overtime (hours)   : %d\n", overtimeHours[empIndex][monthChoice]);
                                                printf("Partial Income     : P%.2f\n", partialIncome[empIndex][monthChoice]);
                                                printf("Overtime Pay       : P%.2f\n", overtimePay[empIndex][monthChoice]);
                                                printf("SSS                : P%.2f\n", sss[empIndex][monthChoice]);
                                                printf("PhilHealth         : P%.2f\n", philhealth[empIndex][monthChoice]);
                                                printf("Pag-IBIG           : P%.2f\n", pagibig[empIndex][monthChoice]);
                                                printf("Income Tax         : P%.2f\n", incomeTax[empIndex][monthChoice]);
                                                printf("Gross Income       : P%.2f\n", grossIncome[empIndex][monthChoice]);
                                                printf("Total Deduction    : P%.2f\n", totalDeduction[empIndex][monthChoice]);
                                                if(monthChoice == 12)
                                                {
                                                    printf("13th Month Pay : P%.2f\n", thirteenthMonth[empIndex]);
                                                }
                                                printf("Net Income         : P%.2f\n", netIncome[empIndex][monthChoice]);
                                                printf("============================================\n");
                                                printf("Enter new values:\n");
                                                printf("Overtime Hours     : ");
                                                while(1)
                                                {
                                                    if(scanf("%d",&overtimeHours[empIndex][monthChoice])!=1)
                                                    {
                                                        while(getchar()!='\n');
                                                        printf("\033[31mInvalid!\033[0m\nOvertime Hours     : ");
                                                        continue;
                                                    }
                                                    if(overtimeHours[empIndex][monthChoice]<0)
                                                    {
                                                        printf("\033[31mHours cannot be negative.\033[0m\nEnter again        : ");
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                break;

                                            case 5:
                                                system("cls");
                                                printf("\n============================================\n");
                                                printf("      CURRENT PAYROLL FOR %s (MONTH %d)     \n", name[empIndex], monthChoice);
                                                printf("============================================\n");
                                                printf("Months Worked      : %d\n", monthsWorked[empIndex][monthChoice]);
                                                printf("Present Days       : %d\n", present[empIndex][monthChoice]);
                                                printf("Absent Days        : %d\n", absent[empIndex][monthChoice]);
                                                printf("Late (minutes)     : %d\n", lateMinutes[empIndex][monthChoice]);
                                                printf("Undertime (hours)  : %d\n", undertimeHours[empIndex][monthChoice]);
                                                printf("Overtime (hours)   : %d\n", overtimeHours[empIndex][monthChoice]);
                                                printf("Partial Income     : P%.2f\n", partialIncome[empIndex][monthChoice]);
                                                printf("Overtime Pay       : P%.2f\n", overtimePay[empIndex][monthChoice]);
                                                printf("SSS                : P%.2f\n", sss[empIndex][monthChoice]);
                                                printf("PhilHealth         : P%.2f\n", philhealth[empIndex][monthChoice]);
                                                printf("Pag-IBIG           : P%.2f\n", pagibig[empIndex][monthChoice]);
                                                printf("Income Tax         : P%.2f\n", incomeTax[empIndex][monthChoice]);
                                                printf("Gross Income       : P%.2f\n", grossIncome[empIndex][monthChoice]);
                                                printf("Total Deduction    : P%.2f\n", totalDeduction[empIndex][monthChoice]);
                                                if(monthChoice == 12)
                                                {
                                                    printf("13th Month Pay : P%.2f\n", thirteenthMonth[empIndex]);
                                                }
                                                printf("Net Income         : P%.2f\n", netIncome[empIndex][monthChoice]);
                                                printf("============================================\n");
                                                printf("Enter new values:\n");
                                                printf("Months Worked      : ");
                                                while(1)
                                                {
                                                    if(scanf("%d",&monthsWorked[empIndex][monthChoice])!=1)
                                                    {
                                                        while(getchar()!='\n');
                                                        printf("\033[31mInvalid!\033[0m\nOvertime Hours     : ");
                                                        continue;
                                                    }
                                                    if(monthsWorked[empIndex][monthChoice] < 1 || monthsWorked[empIndex][monthChoice] > 12)
                                                    {
                                                        printf("\033[31mInvalid range! Must be 1-12.\033[0m\nEnter again        : ");
                                                        continue;
                                                    }
                                                    break;
                                                }
                                                break;

                                            case 6:
                                                break;

                                            default:
                                                printf("\033[31mInvalid choice!\033[0m\n");
                                                system("pause");
                                                system("cls");
                                                }
                                                
                                                if(payrollChoice >= 1 && payrollChoice <= 5)
                                                {
                                                    partialIncome[empIndex][monthChoice] = salary[empIndex];
                                                    overtimePay[empIndex][monthChoice] = overtimeHours[empIndex][monthChoice] * 150.0f;
                                                    absentDeduction[empIndex][monthChoice] = perDay[empIndex] * absent[empIndex][monthChoice];
                                                    lateDeduction[empIndex][monthChoice] = perMinute[empIndex] * lateMinutes[empIndex][monthChoice];
                                                    undertimeDeduction[empIndex][monthChoice] = perHour[empIndex] * undertimeHours[empIndex][monthChoice];
                                                    sss[empIndex][monthChoice] = salary[empIndex] * 0.05f;
                                                    philhealth[empIndex][monthChoice] = salary[empIndex] * 0.025f;
                                                    pagibig[empIndex][monthChoice] = 100.0f;
                                                    incomeTax[empIndex][monthChoice] = (partialIncome[empIndex][monthChoice] + overtimePay[empIndex][monthChoice]) * 0.10f;

                                                    thirteenthMonth[empIndex] = (salary[empIndex] * monthsWorked[empIndex][monthChoice]) / 12;
                                                    grossIncome[empIndex][monthChoice] = partialIncome[empIndex][monthChoice] + overtimePay[empIndex][monthChoice];
                                                    totalDeduction[empIndex][monthChoice] = sss[empIndex][monthChoice] + philhealth[empIndex][monthChoice] + pagibig[empIndex][monthChoice] + incomeTax[empIndex][monthChoice] + lateDeduction[empIndex][monthChoice] + undertimeDeduction[empIndex][monthChoice] + absentDeduction[empIndex][monthChoice];
                                                    netIncome[empIndex][monthChoice] = grossIncome[empIndex][monthChoice] - totalDeduction[empIndex][monthChoice];

                                                    system("cls");
                                                    printf("\033[32mPayroll updated successfully for month %d.\033[0m\n", monthChoice);
                                                }
                                            }
                                            while(payrollChoice != 6);
                                        }
                                    }

                                    else if(choice == 3)
                                    {
                                        break;
                                    }
                                    else
                                    {   
                                        printf("\033[31mInvalid choice!\033[0m\n");
                                        system("pause");
                                        system("cls");
                                    }
                                }
                                saveData();
                                break;

                    case 4:
                        system("cls");
                        if(n == 0)
                        {
                            printf("\033[31mNo employees to delete.\033[0m\n"); break;
                        }
                        printf("\n=============================================================\n");
                        printf("                   EMPLOYEE LIST (DELETE)                    \n");
                        printf("=============================================================\n");
                        printf("%-5s | %-12s | %-25s | %-15s\n", "No.", "Employee ID", "Name", "Position");
                        printf("-------------------------------------------------------------\n");
                        for(i = 0; i < n; i++)
                        {
                            printf("%-5d | %-12s | %-25s | %-15s\n", i+1, id[i], name[i], position[i]);
                        }
                        printf("-------------------------------------------------------------\n");
                        printf("[0] Return | Total Employees: %d\n", n);
                        printf("=============================================================\n");
                        printf("Enter employee number to delete (1-%d): ", n);
                        scanf("%d", &choice);
                        
                        if(choice == 0)
                        {
                            system("cls");
                            break;
                        }
                        if(choice < 1 || choice > n)
                        {
                            system("cls");
                            printf("\033[31mInvalid selection.\033[0m\n");
                            continue;
                        }
                        choice--;

                        printf("\nEmployee Found:\n");
                        printf("ID: %s\n", id[choice]);
                        printf("Name: %s\n", name[choice]);
                        printf("Position: %s\n", position[choice]);
                        printf("\n\033[34mAre you sure you want to delete this employee? (Y/N): \033[0m");
                        scanf(" %c", &confirm);

                        if(confirm == 'Y' || confirm == 'y')
                        {
                            for(j = choice; j < n - 1; j++)
                            {
                                strcpy(id[j], id[j + 1]);
                                strcpy(name[j], name[j + 1]);
                                strcpy(position[j], position[j + 1]);
                                strcpy(gender[j], gender[j + 1]);
                                age[j] = age[j + 1];
                                salary[j] = salary[j + 1];
                                strcpy(empUser[j], empUser[j + 1]);
                                strcpy(empPass[j], empPass[j + 1]);
                                for(monthChoice = 0; monthChoice < 13; monthChoice++)
                                {
                                    present[j][monthChoice] = present[j+1][monthChoice];
                                    absent[j][monthChoice] = absent[j+1][monthChoice];
                                    overtimeHours[j][monthChoice] = overtimeHours[j+1][monthChoice];
                                    undertimeHours[j][monthChoice] = undertimeHours[j+1][monthChoice];
                                    lateMinutes[j][monthChoice] = lateMinutes[j+1][monthChoice];
                                    partialIncome[j][monthChoice] = partialIncome[j+1][monthChoice];
                                    overtimePay[j][monthChoice] = overtimePay[j+1][monthChoice];
                                    absentDeduction[j][monthChoice] = absentDeduction[j+1][monthChoice];
                                    lateDeduction[j][monthChoice] = lateDeduction[j+1][monthChoice];
                                    undertimeDeduction[j][monthChoice] = undertimeDeduction[j+1][monthChoice];
                                    sss[j][monthChoice] = sss[j+1][monthChoice];
                                    philhealth[j][monthChoice] = philhealth[j+1][monthChoice];
                                    pagibig[j][monthChoice] = pagibig[j+1][monthChoice];
                                    incomeTax[j][monthChoice] = incomeTax[j+1][monthChoice];
                                    grossIncome[j][monthChoice] = grossIncome[j+1][monthChoice];
                                    totalDeduction[j][monthChoice] = totalDeduction[j+1][monthChoice];
                                    netIncome[j][monthChoice] = netIncome[j+1][monthChoice];
                                    payrollExists[j][monthChoice] = payrollExists[j+1][monthChoice];
                                }
                            }                        
                            n--;

                            system("cls");
                            printf("\033[32mEmployee deleted successfully!\033[0m\n");
                            break;
                        }
                        else if(confirm == 'N' || confirm == 'n')
                        {
                            system("cls");
                            printf("\033[33mDeletion cancelled.\033[0m\n");
                            break;
                        }
                        else
                        {
                            system("cls");
                            printf("\033[31mInvalid input. Deletion cancelled.\033[0m\n");
                            break;
                        }
                        saveData();
                        break;

                    case 5:
                        system("cls");
                        if(n == 0)
                        {
                            system("cls");
                            printf("\033[31mNo employees found. Add employees first.\033[0m\n");
                            break;
                        }
                        printf("\n=============================================================\n");
                        printf("                   EMPLOYEE LIST (PAYROLL)                   \n");
                        printf("=============================================================\n");
                        printf("%-5s | %-12s | %-25s | %-15s\n", "No.", "Employee ID", "Name", "Position");
                        printf("-------------------------------------------------------------\n");
                        for(i = 0; i < n; i++)
                        {
                            printf("%-5d | %-12s | %-25s | %-15s\n", i+1, id[i], name[i], position[i]);
                        }
                        printf("-------------------------------------------------------------\n");
                        printf("[0] Return | Total Employees: %d\n", n);
                        printf("=============================================================\n");
                        printf("Choose employee number to add payroll for (1-%d): ", n);
                        scanf("%d", &choice);

                        if(choice == 0)
                        {
                            system("cls");
                            break;
                        }
                        if(choice < 1 || choice > n)
                        {
                            system("cls");
                            printf("\033[31mInvalid selection.\033[0m\n");
                            break;
                        }
                        empIndex = choice - 1;

                        printf("Enter Month (1-12): ");
                        scanf("%d", &monthChoice);
                        if(monthChoice < 1 || monthChoice > 12)
                        {
                            system("cls");
                            printf("\033[31mInvalid month!\033[0m\n");
                            break;
                        }
                        if(payrollExists[empIndex][monthChoice])
                        {
                            system("cls");
                            printf("\033[31mPayroll already exists for %s for month %d. Use Edit Payroll to modify.\033[0m\n", name[empIndex], monthChoice);
                            break;
                        }

                        system("cls");
                        printf("\n============================================\n");
                        printf("         ADD PAYROLL FOR %s (Month %d)      \n", name[empIndex], monthChoice);
                        printf("============================================\n");
                        printf("Enter payroll details (leave 0 if none):\n\n");

                        printf("Days Present (0-22)     : ");
                        while(1)
                                {
                                    if(scanf("%d",&present[empIndex][monthChoice])!=1)
                                    {
                                        while(getchar()!='\n');
                                        printf("\033[31mInvalid!\033[0m\nDays Present            : ");
                                        continue;
                                    }
                                    if(present[empIndex][monthChoice]<0)
                                    {
                                        printf("\033[31mDays cannot be negative.\033[0m\nEnter again             : ");
                                        continue;
                                    }
                                    break;
                                }

                        if(present[empIndex][monthChoice] < 0) present[empIndex][monthChoice] = 0;
                        if(present[empIndex][monthChoice] > 22) present[empIndex][monthChoice] = 22;
                        absent[empIndex][monthChoice] = 22 - present[empIndex][monthChoice];

                        printf("Late Minutes            : ");
                        while(1)
                                {
                                    if(scanf("%d",&lateMinutes[empIndex][monthChoice])!=1)
                                    {
                                        while(getchar()!='\n');
                                        printf("\033[31mInvalid!\033[0m\nLate Minutes            : ");
                                        continue;
                                    }
                                    if(lateMinutes[empIndex][monthChoice]<0)
                                    {
                                        printf("\033[31mMinutes cannot be negative.\033[0m\nEnter again             : ");
                                        continue;
                                    }
                                    break;
                                }
                        printf("Undertime Hours         : ");
                        while(1)
                                {
                                    if(scanf("%d",&undertimeHours[empIndex][monthChoice])!=1)
                                    {
                                        while(getchar()!='\n');
                                        printf("\033[31mInvalid!\033[0m\nUndertime Hours         : ");
                                        continue;
                                    }
                                    if(undertimeHours[empIndex][monthChoice]<0)
                                    {
                                        printf("\033[31mHours cannot be negative.\033[0m\nEnter again             : ");
                                        continue;
                                    }
                                    break;
                                }
                        printf("Overtime Hours          : ");
                        while(1)
                                {
                                    if(scanf("%d",&overtimeHours[empIndex][monthChoice])!=1)
                                    {
                                        while(getchar()!='\n');
                                        printf("\033[31mInvalid!\033[0m\nOvertime Hours          : ");
                                        continue;
                                    }
                                    if(overtimeHours[empIndex][monthChoice]<0)
                                    {
                                        printf("\033[31mHours cannot be negative.\033[0m\nEnter again             : ");
                                        continue;
                                    }
                                    break;
                                }
                        printf("Months Worked (1-12)    : ");
                        while(1)
                        {
                            if(scanf("%d", &monthsWorked[empIndex][monthChoice]) != 1)
                            {
                                while(getchar() != '\n');
                                printf("\033[31mInvalid!\033[0m\nMonths Worked (1-12)    : ");
                                continue;
                            }
                            if(monthsWorked[empIndex][monthChoice] < 1 || monthsWorked[empIndex][monthChoice] > 12)
                            {
                                printf("\033[31mInvalid range! Enter 1-12 only.\033[0m\nMonths Worked (1-12)    : ");
                                continue;
                            }
                            break;
                        }

                        partialIncome[empIndex][monthChoice] = salary[empIndex];
                        overtimePay[empIndex][monthChoice] = overtimeHours[empIndex][monthChoice] * 150.0f;
                        absentDeduction[empIndex][monthChoice] = perDay[empIndex] * absent[empIndex][monthChoice];
                        lateDeduction[empIndex][monthChoice] = perMinute[empIndex] * lateMinutes[empIndex][monthChoice];
                        undertimeDeduction[empIndex][monthChoice] = perHour[empIndex] * undertimeHours[empIndex][monthChoice];
                        sss[empIndex][monthChoice] = salary[empIndex] * 0.05f;
                        philhealth[empIndex][monthChoice] = salary[empIndex] * 0.025f;
                        pagibig[empIndex][monthChoice] = 100.0f;
                        incomeTax[empIndex][monthChoice] = (partialIncome[empIndex][monthChoice] + overtimePay[empIndex][monthChoice]) * 0.10f;

                        grossIncome[empIndex][monthChoice] = partialIncome[empIndex][monthChoice] + overtimePay[empIndex][monthChoice];
                        totalDeduction[empIndex][monthChoice] = sss[empIndex][monthChoice] + philhealth[empIndex][monthChoice] + pagibig[empIndex][monthChoice] + incomeTax[empIndex][monthChoice] + lateDeduction[empIndex][monthChoice] + undertimeDeduction[empIndex][monthChoice] + absentDeduction[empIndex][monthChoice];
                        netIncome[empIndex][monthChoice] = grossIncome[empIndex][monthChoice] - totalDeduction[empIndex][monthChoice];
                        
                        thirteenthMonth[empIndex] = (salary[empIndex] * monthsWorked[empIndex][monthChoice]) / 12;
                        payrollExists[empIndex][monthChoice] = 1;

                        system("cls");
                        printf("\033[32mPayroll added successfully for %s (Month %d).\033[0m\n", name[empIndex], monthChoice);
                        saveData();

                        printf("\n\n============================================\n");
                        printf("                 PAYROLL PREVIEW            \n");
                        printf("============================================\n");
                        printf("Name           : %s\n", name[empIndex]);
                        printf("Employee ID    : %s\n", id[empIndex]);
                        printf("Position       : %s\n", position[empIndex]);
                        printf("Month          : %d\n", monthChoice);
                        printf("Months Worked  : %d\n", monthsWorked[empIndex][monthChoice]);
                        printf("--------------------------------------------\n");
                        printf("Present Days   : %d\n", present[empIndex][monthChoice]);
                        printf("Absent Days    : %d\tDeduction: P%.2f\n", absent[empIndex][monthChoice], absentDeduction[empIndex][monthChoice]);
                        printf("Late (mins)    : %d\tDeduction: P%.2f\n", lateMinutes[empIndex][monthChoice], lateDeduction[empIndex][monthChoice]);
                        printf("Undertime      : %d hr\tDeduction: P%.2f\n", undertimeHours[empIndex][monthChoice], undertimeDeduction[empIndex][monthChoice]);
                        printf("Overtime       : %d hrs\tPay: P%.2f\n", overtimeHours[empIndex][monthChoice], overtimePay[empIndex][monthChoice]);
                        printf("--------------------------------------------\n");
                        printf("Monthly Salary : P%.2f\n", salary[empIndex]);
                        printf("SSS            : P%.2f\n", sss[empIndex][monthChoice]);
                        printf("PhilHealth     : P%.2f\n", philhealth[empIndex][monthChoice]);
                        printf("Pag-IBIG       : P%.2f\n", pagibig[empIndex][monthChoice]);
                        printf("Income Tax     : P%.2f\n", incomeTax[empIndex][monthChoice]);
                        printf("--------------------------------------------\n");
                        printf("Gross Income   : P%.2f\n", grossIncome[empIndex][monthChoice]);
                        printf("Total Deduct.  : P%.2f\n", totalDeduction[empIndex][monthChoice]);
                        printf("============================================\n");
                        if(monthChoice == 12)
                        {
                            printf("13th Month Pay : P%.2f\n", thirteenthMonth[empIndex]);
                        }
                        printf("Net Income     : P%.2f\n", netIncome[empIndex][monthChoice]);
                        printf("============================================\n");
                        system("pause");
                        system("cls");
                        break;

                    case 6:
                        system("cls");
                        printf("\n=============================================================\n");
                        printf("                       VIEW PAYROLL                          \n");
                        printf("=============================================================\n");
                        if(n == 0)
                        {
                            system("cls");
                            printf("\033[31mNo employees found.\033[0m\n");
                            break;
                        }
                        printf("%-5s | %-10s | %-25s | %-20s\n", "No.", "ID", "Name", "Position");
                        printf("-------------------------------------------------------------\n");
                        for(i = 0; i < n; i++)
                        {
                            printf("%-5d | %-10s | %-25s | %-20s\n", i + 1, id[i], name[i], position[i]);
                        }
                        printf("-------------------------------------------------------------\n");
                        printf("Enter employee number to view payroll: ");

                        while(1)
                        {
                            if(scanf("%d", &empIndex) != 1)
                            {
                                while (getchar() != '\n');
                                printf("\033[31mInvalid input!\033[0m\nTry again: ");
                                continue;
                            }
                            if(empIndex < 1 || empIndex > n)
                            {
                                printf("\033[31mInvalid choice!\033[0m\nEnter 1-%d: ", n);
                                continue;
                            }
                            break;
                        }
                        empIndex--;

                        system("cls");
                        printf("\n============================================\n");
                        printf("  AVAILABLE PAYROLL MONTHS FOR %s\n", name[empIndex]);
                        printf("============================================\n");

                        availableMonths = 0;
                        for(m = 1; m <= 12; m++)
                        {
                            if(grossIncome[empIndex][m] > 0)
                            {
                                printf("[%d] Month %d\n", m, m);
                                availableMonths++;
                            }
                        }

                        if(availableMonths == 0)
                        {
                            system("cls");
                            printf("\033[31mNo payroll records available for this employee.\033[0m\n");
                            break;
                        }
                        printf("--------------------------------------------\n");
                        printf("Select month number to view payroll: ");

                        while(1)
                        {
                            if(scanf("%d", &monthChoice) != 1)
                            {
                                while(getchar() != '\n');
                                printf("\033[31mInvalid input!\033[0m\nTry again: ");
                                continue;
                            }
                            if(monthChoice < 1 || monthChoice > 12 || grossIncome[empIndex][monthChoice] == 0)
                            {
                                printf("\033[31mNo payroll record for that month.\033[0m\nTry again: ");
                                continue;
                            }
                            break;
                        }

                        system("cls");
                        printf("\n============================================\n");
                        printf("               PAYROLL (Month %d)\n", monthChoice);
                        printf("============================================\n");
                        printf("Name           : %s\n", name[empIndex]);
                        printf("Employee ID    : %s\n", id[empIndex]);
                        printf("Position       : %s\n", position[empIndex]);
                        printf("Months Worked  : %d\n", monthsWorked[empIndex][monthChoice]);
                        printf("--------------------------------------------\n");
                        printf("Present Days   : %d\n", present[empIndex][monthChoice]);
                        printf("Absent Days    : %d\tDeduction: P%.2f\n", absent[empIndex][monthChoice], absentDeduction[empIndex][monthChoice]);
                        printf("Late (mins)    : %d\tDeduction: P%.2f\n", lateMinutes[empIndex][monthChoice], lateDeduction[empIndex][monthChoice]);
                        printf("Undertime      : %d hr\tDeduction: P%.2f\n", undertimeHours[empIndex][monthChoice], undertimeDeduction[empIndex][monthChoice]);
                        printf("Overtime       : %d hrs\tPay: P%.2f\n", overtimeHours[empIndex][monthChoice], overtimePay[empIndex][monthChoice]);
                        printf("--------------------------------------------\n");
                        printf("Monthly Salary : P%.2f\n", salary[empIndex]);
                        printf("SSS            : P%.2f\n", sss[empIndex][monthChoice]);
                        printf("PhilHealth     : P%.2f\n", philhealth[empIndex][monthChoice]);
                        printf("Pag-IBIG       : P%.2f\n", pagibig[empIndex][monthChoice]);
                        printf("Income Tax     : P%.2f\n", incomeTax[empIndex][monthChoice]);
                        printf("--------------------------------------------\n");
                        printf("Gross Income   : P%.2f\n", grossIncome[empIndex][monthChoice]);
                        printf("Total Deduct.  : P%.2f\n", totalDeduction[empIndex][monthChoice]);
                        printf("============================================\n");
                        if(monthChoice == 12)
                        {
                            printf("13th Month Pay : P%.2f\n", thirteenthMonth[empIndex]);
                        }
                        printf("Net Income     : P%.2f\n", netIncome[empIndex][monthChoice]);
                        printf("============================================\n");
                        system("pause");
                        system("cls");
                        break;

                    case 7:
                    do
                    {
                        printf("\n=============================================================\n");
                        printf("                    MANAGE POSITIONS MENU                    \n");
                        printf("=============================================================\n");
                        printf("[1] Add New Position\n");
                        printf("[2] View All Positions\n");
                        printf("[3] Edit Position Title\n");
                        printf("[4] Edit Position Salary\n");
                        printf("[5] Delete Position\n");
                        printf("[6] Back to Admin Menu\n");
                        printf("=============================================================\n");
                        printf("Enter choice: ");
                        if(scanf("%d", &posChoice) != 1)
                        {
                            fflush(stdin); posChoice = 0;
                        }
                        system("cls");

                        switch(posChoice)
                        {
                            case 1:
                                system("cls");
                                printf("\n=============================================================\n");
                                printf("                     ADD NEW POSITION                        \n");
                                printf("=============================================================\n");
                                printf("Enter position title: ");
                                scanf(" %[^\n]", positionList[positionCount]);
                                printf("Enter monthly salary for %s: ", positionList[positionCount]);
                                scanf("%f", &positionSalary[positionCount]);
                                positionCount++;

                                savePositions();
                                system("cls");
                                printf("\033[32mNew position added successfully!\033[0m\n");
                                break;
                                
                            case 2:
                                system("cls");
                                printf("\n=============================================================\n");
                                printf("                        POSITION LIST                        \n");
                                printf("=============================================================\n");
                                printf("%-5s | %-25s | %-12s\n", "No.", "Position Title", "Salary");
                                printf("-------------------------------------------------------------\n");
                                for(i = 0; i < positionCount; i++)
                                printf("%-5d | %-25s | P%-10.2f\n", i + 1, positionList[i], positionSalary[i]);
                                printf("-------------------------------------------------------------\n");
                                printf("Total Positions: %d\n", positionCount);
                                printf("=============================================================\n");
                                system("pause");
                                system("cls");
                                break;

                            case 3:
                                system("cls");
                                printf("\n=============================================================\n");
                                printf("                   EDIT POSITION TITLE                       \n");
                                printf("=============================================================\n");
                                printf("%-5s | %-25s | %-12s\n", "No.", "Position Title", "Salary");
                                printf("-------------------------------------------------------------\n");
                                for(i = 0; i < positionCount; i++)
                                printf("%-5d | %-25s | P%-10.2f\n", i + 1, positionList[i], positionSalary[i]);
                                printf("-------------------------------------------------------------\n");
                                printf("Enter number to edit: ");
                                scanf("%d", &choice);
                                if(choice < 1 || choice > positionCount)
                                {
                                    printf("\033[31mInvalid selection!\033[0m\n"); 
                                    system("pause");
                                    system("cls");
                                    break;
                                }
                                choice--;

                                printf("Enter new title for '%s': ", positionList[choice]);
                                scanf(" %[^\n]", positionList[choice]);

                                savePositions();
                                system("cls");
                                printf("\033[32mPosition title updated successfully!\033[0m\n");
                                break;

                            case 4:
                                system("cls");
                                printf("\n=============================================================\n");
                                printf("                   EDIT POSITION SALARY                      \n");
                                printf("=============================================================\n");
                                printf("%-5s | %-25s | %-12s\n", "No.", "Position Title", "Salary");
                                printf("-------------------------------------------------------------\n");
                                for(i = 0; i < positionCount; i++)
                                printf("%-5d | %-25s | P%-10.2f\n", i + 1, positionList[i], positionSalary[i]);
                                printf("-------------------------------------------------------------\n");
                                printf("Enter number to edit salary: ");
                                scanf("%d", &choice);
                                if(choice < 1 || choice > positionCount)
                                {
                                    printf("\033[31mInvalid selection!\033[0m\n");
                                    system("pause");
                                    system("cls");
                                    break;
                                }
                                choice--;

                                printf("Enter new salary for %s: ", positionList[choice]);
                                scanf("%f", &positionSalary[choice]);

                                savePositions();
                                system("cls");
                                printf("\033[32mPosition salary updated successfully!\033[0m\n");
                                break;

                            case 5:
                                system("cls");
                                printf("\n=============================================================\n");
                                printf("                      DELETE POSITION                        \n");
                                printf("=============================================================\n");
                                printf("%-5s | %-25s | %-12s\n", "No.", "Position Title", "Salary");
                                printf("-------------------------------------------------------------\n");
                                for(i = 0; i < positionCount; i++)
                                printf("%-5d | %-25s | P%-10.2f\n", i + 1, positionList[i], positionSalary[i]);
                                printf("-------------------------------------------------------------\n");
                                printf("Enter number to delete: ");
                                scanf("%d", &choice);
                                if
                                (choice < 1 || choice > positionCount)
                                {
                                    printf("\033[31mInvalid selection!\033[0m\n");
                                    system("pause");
                                    system("cls");
                                    break;
                                }
                                choice--;

                                for(i = choice; i < positionCount - 1; i++)
                                {
                                    strcpy(positionList[i], positionList[i + 1]);
                                    positionSalary[i] = positionSalary[i + 1];
                                }
                                positionCount--;

                                savePositions();
                                system("cls");
                                printf("\033[32mPosition deleted successfully!\033[0m\n");
                                break;

                            case 6:
                                break;

                            default:
                                printf("\033[31mInvalid choice!\033[0m\n");
                                system("pause");
                                system("cls");
                            }
                        }
                        while(posChoice != 6);
                        break;

                    case 8:
                        printf("\n\033[34mLogging out...\033[0m\n");
                        system("pause");
                        system("cls");
                        break;

                    default:
                        printf("\033[31mInvalid choice!\033[0m\n");
                        system("pause");
                        system("cls");
                    }

                }
                while(choice != 8);
            }
            else
            {
                system("cls");
                printf("\n\033[31mInvalid Admin credentials!\033[0m\n");
            }
        }

        else if(loginChoice == 2)
        {
            if(n == 0)
            {
                system("cls");
                printf("\033[31mNo employees available. Ask admin to add employees first.\033[0m\n");
                continue;
            }
            system("cls");
            printf("\n============================================\n");
            printf("                EMPLOYEE LOGIN              \n");
            printf("============================================\n");

            printf("Username : ");
            scanf("%s", username);
            printf("Password : ");
            p = 0;
            while(1)
            {
                ch = getch();
                if(ch == 13)
                break;
                else if (ch == 8)
                {
                    if(p > 0)
                    {
                        p--; printf("\b \b");
                    }
                }
                else
                {
                    password[p++] = ch;
                    printf("*");
                }
            }
            password[p] = '\0';
            printf("\n============================================\n");
            printf("\n");

            empIndex = -1;
            for(i = 0; i < n; i++)
                if(strcmp(username, empUser[i]) == 0 && strcmp(password, empPass[i]) == 0)
                    empIndex = i;
            if(empIndex != -1)
            {
                system("cls");
                printf("\n\033[33mWelcome, %s!\033[0m\n", name[empIndex]);

                do
                {
                    printf("\n============================================\n");
                    printf("                EMPLOYEE MENU               \n");
                    printf("============================================\n");
                    printf("[1] View Payslip\n");
                    printf("[2] View Details\n");
                    printf("[3] Edit Details\n");
                    printf("[4] Change Password\n");
                    printf("[5] Logout\n");
                    printf("============================================\n");
                    printf("Enter choice: ");
                    if(scanf("%d", &choice) != 1)
                    {
                        fflush(stdin); choice = 0;
                    }
                    system("cls");

                    switch(choice)
                    {
                    case 1:
                        printf("\nEnter Month (1-12): ");
                        scanf("%d", &monthChoice);
                        if(monthChoice < 1 || monthChoice > 12)
                        {
                            system("cls");
                            printf("\033[31mInvalid month!\033[0m\n");
                            break;
                        }
                        if(!payrollExists[empIndex][monthChoice])
                        {
                            system("cls");
                            printf("\033[31mPayslip not found for that month.\033[0m\n");
                            break;
                        }

                        system("cls");
                        printf("\n============================================\n");
                        printf("               PAYSLIP (Month %d)\n", monthChoice);
                        printf("============================================\n");
                        printf("Name           : %s\n", name[empIndex]);
                        printf("Employee ID    : %s\n", id[empIndex]);
                        printf("Position       : %s\n", position[empIndex]);
                        printf("Months Worked  : %d\n", monthsWorked[empIndex][monthChoice]);
                        printf("--------------------------------------------\n");
                        printf("Present Days   : %d\n", present[empIndex][monthChoice]);
                        printf("Absent Days    : %d\tDeduction: P%.2f\n", absent[empIndex][monthChoice], absentDeduction[empIndex][monthChoice]);
                        printf("Late (mins)    : %d\tDeduction: P%.2f\n", lateMinutes[empIndex][monthChoice], lateDeduction[empIndex][monthChoice]);
                        printf("Undertime      : %d hr\tDeduction: P%.2f\n", undertimeHours[empIndex][monthChoice], undertimeDeduction[empIndex][monthChoice]);
                        printf("Overtime       : %d hrs\tPay: P%.2f\n", overtimeHours[empIndex][monthChoice], overtimePay[empIndex][monthChoice]);
                        printf("--------------------------------------------\n");
                        printf("Monthly Salary : P%.2f\n", salary[empIndex]);
                        printf("SSS            : P%.2f\n", sss[empIndex][monthChoice]);
                        printf("PhilHealth     : P%.2f\n", philhealth[empIndex][monthChoice]);
                        printf("Pag-IBIG       : P%.2f\n", pagibig[empIndex][monthChoice]);
                        printf("Income Tax     : P%.2f\n", incomeTax[empIndex][monthChoice]);
                        printf("--------------------------------------------\n");
                        printf("Gross Income   : P%.2f\n", grossIncome[empIndex][monthChoice]);
                        printf("Total Deduct.  : P%.2f\n", totalDeduction[empIndex][monthChoice]);
                        printf("============================================\n");
                        if(monthChoice == 12)
                        {
                            printf("13th Month Pay : P%.2f\n", thirteenthMonth[empIndex]);
                        }
                        printf("Net Income     : P%.2f\n", netIncome[empIndex][monthChoice]);
                        printf("============================================\n");

                        system("pause");
                        system("cls");
                        break;

                    case 2:
                        system("cls");
                        printf("\n=============================================================\n");
                        printf("                      MY PERSONAL DETAILS                    \n");
                        printf("=============================================================\n");
                        printf("%-20s | %-30s\n", "FIELD", "INFORMATION");
                        printf("-------------------------------------------------------------\n");
                        printf("%-20s | %-30s\n", "Employee ID", id[empIndex]);
                        printf("%-20s | %-30s\n", "Full Name", name[empIndex]);
                        printf("%-20s | %-30s\n", "Position", position[empIndex]);
                        printf("%-20s | %-30s\n", "Gender", gender[empIndex]);
                        printf("%-20s | %-30d\n", "Age", age[empIndex]);
                        printf("%-20s | P%-29.2f\n", "Monthly Salary", salary[empIndex]);
                        printf("%-20s | %-30s\n", "Username", empUser[empIndex]);
                        printf("%-20s | %-30s\n", "Password", empPass[empIndex]);
                        printf("-------------------------------------------------------------\n");
                        system("pause");
                        system("cls");
                        break;

                    case 3:
                        do
                        {
                            printf("\n============================================\n");
                            printf("                EDIT MY DETAILS             \n");
                            printf("============================================\n");
                            printf("Employee: %s | ID: %s\n", name[empIndex], id[empIndex]);
                            printf("--------------------------------------------\n");
                            printf("Current Name       : %s\n", name[empIndex]);
                            printf("Current Gender     : %s\n", gender[empIndex]);
                            printf("Current Age        : %d\n", age[empIndex]);
                            printf("Current Username   : %s\n", empUser[empIndex]);
                            printf("============================================\n");
                            printf("[1] Edit Name\n");
                            printf("[2] Edit Gender\n");
                            printf("[3] Edit Age\n");
                            printf("[4] Edit Username\n");
                            printf("[5] Back to Employee Menu\n");
                            printf("============================================\n");
                            printf("Enter choice: ");
                            if(scanf("%d", &editChoice) != 1)
                            {
                                fflush(stdin); editChoice = 0;
                            }
                            system("cls");

                            switch (editChoice)
                            {
                                case 1:
                                    system("cls");
                                    printf("\n============================================\n");
                                    printf("                EDIT MY DETAILS             \n");
                                    printf("============================================\n");
                                    printf("Employee: %s | ID: %s\n", name[empIndex], id[empIndex]);
                                    printf("--------------------------------------------\n");
                                    printf("Current Name       : %s\n", name[empIndex]);
                                    printf("============================================\n");
                                    printf("Enter New Name: ");
                                    scanf(" %[^\n]", name[empIndex]);
                                    system("cls");
                                    break;

                                case 2:
                                    system("cls");
                                    printf("\n============================================\n");
                                    printf("                EDIT MY DETAILS             \n");
                                    printf("============================================\n");
                                    printf("Employee: %s | ID: %s\n", name[empIndex], id[empIndex]);
                                    printf("--------------------------------------------\n");
                                    printf("Current Gender     : %s\n", gender[empIndex]);
                                    printf("============================================\n");
                                    printf("Enter New Gender: ");
                                    scanf("%s", gender[empIndex]);
                                    system("cls");
                                    break;

                                case 3:
                                    system("cls");
                                    printf("\n============================================\n");
                                    printf("                EDIT MY DETAILS             \n");
                                    printf("============================================\n");
                                    printf("Employee: %s | ID: %s\n", name[empIndex], id[empIndex]);
                                    printf("--------------------------------------------\n");
                                    printf("Current Age        : %d\n", age[empIndex]);
                                    printf("============================================\n");
                                    printf("Enter New Age: ");
                                    while (1)
                                    {
                                        if (scanf("%d", &age[empIndex]) != 1)
                                        {
                                            while (getchar() != '\n');
                                            printf("\033[31mInvalid input! Enter a number: \033[0m");
                                            continue;
                                        }
                                        if (age[empIndex] < 0)
                                        {
                                            printf("\033[31mAge cannot be negative.\033[0m\nEnter again: ");
                                            continue;
                                        }
                                        break;
                                    }
                                    system("cls");
                                    break;

                                case 4:
                                    system("cls");
                                    printf("\n============================================\n");
                                    printf("                EDIT MY DETAILS             \n");
                                    printf("============================================\n");
                                    printf("Employee: %s | ID: %s\n", name[empIndex], id[empIndex]);
                                    printf("--------------------------------------------\n");
                                    printf("Current Username   : %s\n", empUser[empIndex]);
                                    printf("============================================\n");
                                    do
                                    {
                                        usernameExists = 0;
                                        printf("Enter New Username: ");
                                        scanf("%s", empUser[empIndex]);

                                        for (i = 0; i < n; i++)
                                        {
                                            if (i != empIndex && strcmp(empUser[empIndex], empUser[i]) == 0)
                                            {
                                                usernameExists = 1;
                                                printf("\033[31mUsername already exists! Try again.\033[0m\n");
                                                break;
                                            }
                                        }
                                    }
                                    while(usernameExists);
                                    system("cls");
                                    break;

                                case 5:
                                    break;

                                default:
                                    printf("\033[31mInvalid choice! Try again.\033[0m\n");
                                    system("pause");
                                    system("cls");
                                }
                                if (editChoice >= 1 && editChoice <= 4)
                                {
                                    system("cls");
                                    printf("\033[32mYour details updated successfully!\033[0m\n");
                                }
                                
                            }
                            while(editChoice != 5);
                            saveData();
                            break;

                    case 4:
                        system("cls");
                        printf("\n============================================\n");
                        printf("               CHANGE PASSWORD              \n");
                        printf("============================================\n");
                        printf("Enter current password: ");
                        scanf("%s", oldPass);
                        if(strcmp(oldPass, empPass[empIndex]) != 0)
                        {
                            printf("\033[31mIncorrect password!\033[0m\n");
                            break;
                        }
                        printf("Enter new password: ");
                        scanf("%s", newPass);
                        printf("Confirm new password: ");
                        scanf("%s", confirmPass);
                        if(strcmp(newPass, confirmPass) != 0)
                        {
                            printf("\033[31mPasswords do not match!\033[0m\n");
                            break;
                        }
                        strcpy(empPass[empIndex], newPass);

                        system("cls");
                        printf("\033[32mPassword changed successfully!\033[0m\n");
                        saveData();
                        break;

                    case 5:
                        printf("\n\033[34mLogging out...\033[0m\n");
                        system("pause");
                        system("cls");
                        break;

                    default:
                        printf("\033[31mInvalid choice!\033[0m\n");
                        system("pause");
                        system("cls");
                    }
                }
                while(choice != 5);
            }
            else
            {
                system("cls");
                printf("\n\033[31mInvalid Employee credentials!\033[0m\n");
            }
        }

        else if(loginChoice == 3)
        {
            printf("\n\033[34mExiting Program...\033[0m\n");
        }
        else
        {
            printf("\033[31mInvalid choice!\033[0m\n");
            system("pause");
            system("cls");
        }
    }
    while(loginChoice != 3);
    return 0;
}