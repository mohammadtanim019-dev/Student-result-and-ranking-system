#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COURSES 10
#define MAX_SEMESTERS 12
#define FILE_NAME "students.dat"

#define RED "\033[1;31m"
#define RESET "\033[0m"

typedef struct Course {
    float credit;
    int isLab;            // 1 = 1.5 Credit Lab Course, 0 = Theory Course

    // Theory Fields
    float q1, q2, q3;
    float mid, pres, assign;

    // Lab Fields
    float labPerf;        // Max 25
    float labProj;        // Max 25

    // Common Fields
    float att;            // Theory Max 7, Lab Max 10
    float finalExam;      // Theory Max 40, Lab Final Max 40

    float totalMarks;
    float gradePoint;
} Course;

typedef struct Semester {
    int semNumber;
    int numCourses;
    float totalCredits;
    float sgpa;
    Course courses[MAX_COURSES];
} Semester;

typedef struct Student {
    int id;
    char name[50];
    char dept[20];
    int semCount;
    Semester semesters[MAX_SEMESTERS];
    float cgpa;
} Student;

typedef struct TreeNode {
    Student data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* createNode(Student s) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    newNode->data = s;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void showHeader() {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    printf("\n");
    printf("                +=============================================================+\n");
    printf("                |             UNIVERSITY RESULT & RANKING SYSTEM              |\n");
    printf("                +=============================================================+\n");
    printf(RED);
    printf("                |  Date: %02d-%02d-%04d                        Time: %02d:%02d:%02d     |\n",
           tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900, tm.tm_hour, tm.tm_min, tm.tm_sec);
    printf("                +=============================================================+\n");
    printf(RESET);
}

void returnToMainMenu() {
    printf("\n                +-------------------------------------------------------------+\n");
    printf("                |  Press ENTER to return to Main Menu...                     |\n");
    printf("                +-------------------------------------------------------------+\n");
    getchar();
    getchar();
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int sameDept(char userChoice[], char studentDept[]) {
    if (strcmp(userChoice, "ALL") == 0 || strcmp(userChoice, "all") == 0) {
        return 1;
    }
    for (int i = 0; userChoice[i] && studentDept[i]; i++) {
        char c1 = (userChoice[i] >= 'a' && userChoice[i] <= 'z') ? userChoice[i] - 32 : userChoice[i];
        char c2 = (studentDept[i] >= 'a' && studentDept[i] <= 'z') ? studentDept[i] - 32 : studentDept[i];
        if (c1 != c2) return 0;
    }
    return strlen(userChoice) == strlen(studentDept);
}

int adminLogin() {
    char user[20], pass[20];
    while (1) {
        printf("\n                +-------------------------------------------------------------+\n");
        printf("                |                      ADMIN AUTHENTICATION                   |\n");
        printf("                |              (Type 'back' or '0' to return to Main Menu)    |\n");
        printf("                +-------------------------------------------------------------+\n");
        printf("                 Username : ");
        scanf("%s", user);

        if (strcmp(user, "back") == 0 || strcmp(user, "BACK") == 0 || strcmp(user, "0") == 0) {
            return 0;
        }

        printf("                 Password : ");
        scanf("%s", pass);
        printf("                +-------------------------------------------------------------+\n");

        if (strcmp(user, "admin") == 0 && strcmp(pass, "admin") == 0) {
            printf("\n                 [ACCESS GRANTED] Welcome, Administrator!\n");
            return 1;
        } else {
            printf("\n                 [ACCESS DENIED] Invalid Credentials! Try again.\n");
        }
    }
}

float getGradePoint(float mark) {
    if (mark >= 80.0) return 4.00;
    else if (mark >= 75.0) return 3.75;
    else if (mark >= 70.0) return 3.50;
    else if (mark >= 65.0) return 3.25;
    else if (mark >= 60.0) return 3.00;
    else if (mark >= 55.0) return 2.75;
    else if (mark >= 50.0) return 2.50;
    else if (mark >= 45.0) return 2.25;
    else if (mark >= 40.0) return 2.00;
    else return 0.00;
}

void calculateCGPA(Student* s) {
    float totalPoints = 0.0;
    float totalCredits = 0.0;

    for (int i = 0; i < s->semCount; i++) {
        totalPoints += (s->semesters[i].sgpa * s->semesters[i].totalCredits);
        totalCredits += s->semesters[i].totalCredits;
    }

    if (totalCredits > 0) {
        s->cgpa = totalPoints / totalCredits;
    } else {
        s->cgpa = 0.0;
    }
}

TreeNode* createNodeStudent(Student s) {
    return createNode(s);
}

TreeNode* insertStudent(TreeNode* root, Student s) {
    if (root == NULL) {
        return createNodeStudent(s);
    }

    if (s.id < root->data.id) {
        root->left = insertStudent(root->left, s);
    } else if (s.id > root->data.id) {
        root->right = insertStudent(root->right, s);
    } else {
        root->data = s;
    }
    return root;
}

TreeNode* searchStudent(TreeNode* root, int id) {
    if (root == NULL || root->data.id == id) {
        return root;
    }

    if (id < root->data.id) {
        return searchStudent(root->left, id);
    }
    return searchStudent(root->right, id);
}

TreeNode* findMin(TreeNode* root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

TreeNode* deleteStudent(TreeNode* root, int id, int* deleted) {
    if (root == NULL) {
        return NULL;
    }

    if (id < root->data.id) {
        root->left = deleteStudent(root->left, id, deleted);
    } else if (id > root->data.id) {
        root->right = deleteStudent(root->right, id, deleted);
    } else {
        *deleted = 1;
        if (root->left == NULL) {
            TreeNode* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            TreeNode* temp = root->left;
            free(root);
            return temp;
        }

        TreeNode* temp = findMin(root->right);
        root->data = temp->data;
        int dummy = 0;
        root->right = deleteStudent(root->right, temp->data.id, &dummy);
    }
    return root;
}

void storeInArray(TreeNode* root, Student arr[], int* index) {
    if (root != NULL) {
        storeInArray(root->left, arr, index);
        arr[*index] = root->data;
        (*index)++;
        storeInArray(root->right, arr, index);
    }
}

int countStudents(TreeNode* root) {
    if (root == NULL) return 0;
    return 1 + countStudents(root->left) + countStudents(root->right);
}

void displayRankings(TreeNode* root, char targetDept[]) {
    int total = countStudents(root);
    if (total == 0) {
        printf("\n                 [!] No student records found in database.\n");
        return;
    }

    Student* list = (Student*)malloc(total * sizeof(Student));
    int index = 0;
    storeInArray(root, list, &index);

    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            if (list[j].cgpa < list[j + 1].cgpa) {
                Student temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printf("\n                +====================================================================+\n");
    printf("                |                       ACADEMIC RANKING LIST                        |\n");
    printf("                +======+============+==================================+========+======+\n");
    printf("                | RANK | STUDENT ID | STUDENT NAME                     | DEPT   | CGPA |\n");
    printf("                +------+------------+----------------------------------+--------+------+\n");

    int rank = 1;
    for (int i = 0; i < total; i++) {
        if (sameDept(targetDept, list[i].dept)) {
            printf("                | %-4d | %-10d | %-32s | %-6s | %-4.2f |\n",
                   rank++, list[i].id, list[i].name, list[i].dept, list[i].cgpa);
        }
    }

    printf("                +======+============+==================================+========+======+\n");

    free(list);
}

void displayClassAnalytics(TreeNode* root, char targetDept[]) {
    int total = countStudents(root);
    if (total == 0) {
        printf("\n                 [!] No student records found in database.\n");
        return;
    }

    Student* list = (Student*)malloc(total * sizeof(Student));
    int index = 0;
    storeInArray(root, list, &index);

    float sumCGPA = 0.0;
    int topIndex = -1;
    int deptCount = 0;

    for (int i = 0; i < total; i++) {
        if (sameDept(targetDept, list[i].dept)) {
            sumCGPA += list[i].cgpa;
            deptCount++;
            if (topIndex == -1 || list[i].cgpa > list[topIndex].cgpa) {
                topIndex = i;
            }
        }
    }

    if (deptCount == 0) {
        printf("\n                 [!] No student records found.\n");
        free(list);
        return;
    }

    printf("\n                +=============================================================+\n");
    printf("                |                 OVERALL CLASS ANALYTICS                     |\n");
    printf("                +=============================================================+\n");
    printf("                  Total Enrolled Students : %d\n", deptCount);
    printf("                  Class Average CGPA      : %.2f\n", sumCGPA / deptCount);
    printf("                  Top Performing Student  : %s (ID: %d | Dept: %s)\n",
           list[topIndex].name, list[topIndex].id, list[topIndex].dept);
    printf("                  Highest CGPA            : %.2f\n", list[topIndex].cgpa);
    printf("                +-------------------------------------------------------------+\n");

    free(list);
}

void displayAllInOrder(TreeNode* root, char targetDept[], int* foundCount) {
    if (root != NULL) {
        displayAllInOrder(root->left, targetDept, foundCount);
        if (sameDept(targetDept, root->data.dept)) {
            printf("                | %-10d | %-25s | %-8s | %-13d | %-4.2f |\n",
                   root->data.id, root->data.name, root->data.dept, root->data.semCount, root->data.cgpa);
            (*foundCount)++;
        }
        displayAllInOrder(root->right, targetDept, foundCount);
    }
}

void printDetailedStudentCard(Student s) {
    printf("\n                +=============================================================+\n");
    printf("                |                   OFFICIAL RESULT SHEET                     |\n");
    printf("                +=============================================================+\n");
    printf("                  Student ID   : %d\n", s.id);
    printf("                  Student Name : %s\n", s.name);
    printf("                  Department   : %s\n", s.dept);
    printf("                  Total Sem    : %d\n", s.semCount);
    printf("                  Overall CGPA : %.2f\n", s.cgpa);
    printf("                +=============================================================+\n");

    for (int sem = 0; sem < s.semCount; sem++) {
        Semester sm = s.semesters[sem];
        printf("\n                 [ SEMESTER %d ] --- Semester SGPA: %.2f | Credits: %.1f\n",
               sm.semNumber, sm.sgpa, sm.totalCredits);

        if (sm.numCourses == 0) {
            printf("                 (Direct SGPA Entry - Previous Semester Record)\n");
            continue;
        }

        printf("                +----+--------+-------+-------+-------+-----+-----+-----+------+-------+-------+\n");
        printf("                | C# | CREDIT | QUIZ1 | QUIZ2 | QUIZ3 | ATT | MID | PRES| ASSGN| FINAL | GRADE |\n");
        printf("                +----+--------+-------+-------+-------+-----+-----+-----+------+-------+-------+\n");

        for (int c = 0; c < sm.numCourses; c++) {
            Course cr = sm.courses[c];
            if (cr.isLab) {
                printf("                | %-2d | %-6.1f |   -   |   -   |   -   | %-3.1f |   - |  -  |  -   | %-5.1f | %-5.2f |\n",
                       c + 1, cr.credit, cr.att, cr.finalExam, cr.gradePoint);
                printf("                |    |        | [LAB MARKS] Perf: %-4.1f | Proj: %-4.1f | Total: %-5.1f      |       |\n",
                       cr.labPerf, cr.labProj, cr.totalMarks);
            } else {
                printf("                | %-2d | %-6.1f | %-5.1f | %-5.1f | %-5.1f | %-3.1f | %-3.1f | %-3.1f | %-4.1f | %-5.1f | %-5.2f |\n",
                       c + 1, cr.credit, cr.q1, cr.q2, cr.q3, cr.att, cr.mid, cr.pres, cr.assign, cr.finalExam, cr.gradePoint);
            }
        }
        printf("                +----+--------+-------+-------+-------+-----+-----+-----+------+-------+-------+\n");
    }
}

void saveInFile(TreeNode* root, FILE* fp) {
    if (root != NULL) {
        saveInFile(root->left, fp);
        fwrite(&(root->data), sizeof(Student), 1, fp);
        saveInFile(root->right, fp);
    }
}

void saveToFile(TreeNode* root) {
    FILE* fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf("\n                 [!] Error opening file for saving data.\n");
        return;
    }
    saveInFile(root, fp);
    fclose(fp);
}

TreeNode* loadFromFile(TreeNode* root) {
    FILE* fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        return root;
    }

    Student s;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        root = insertStudent(root, s);
    }
    fclose(fp);
    return root;
}

void freeTree(TreeNode* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int hasSemester(Student s, int semNum) {
    for (int i = 0; i < s.semCount; i++) {
        if (s.semesters[i].semNumber == semNum) {
            return i;
        }
    }
    return -1;
}

int main() {
    TreeNode* root = NULL;
    int choice;

    root = loadFromFile(root);

    while (1) {
        showHeader();
        printf("                |  [1] Add / Update Student Record (Admin)                    |\n");
        printf("                |  [2] Search Student Result Sheet (by ID)                    |\n");
        printf("                |  [3] Display Merit List & Student Rankings                  |\n");
        printf("                |  [4] Display All Records & Detailed Marksheets              |\n");
        printf("                |  [5] Display Class Analytics & Overall Statistics           |\n");
        printf("                |  [6] Delete Student Record                                  |\n");
        printf("                |  [7] Save Data & Exit Program                               |\n");
        printf("                +=============================================================+\n");
        printf("                 Select Option (1-7): ");

        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1: {
                if (!adminLogin()) {
                    returnToMainMenu();
                    break;
                }

                int studentCount = 1;
                printf("\n                +-------------------------------------------------------------+\n");
                printf("                |                     BATCH ENTRY OPTION                      |\n");
                printf("                +-------------------------------------------------------------+\n");
                printf("                 How many students do you want to entry? (0 = Cancel): ");
                scanf("%d", &studentCount);

                if (studentCount <= 0) {
                    returnToMainMenu();
                    break;
                }

                int mainExitBatch = 0;

                for (int stIndex = 0; stIndex < studentCount; stIndex++) {
                    printf("\n=============================================================\n");
                    printf("          PROCESSING STUDENT ENTRY [%d OF %d]\n", stIndex + 1, studentCount);
                    printf("=============================================================\n");

                    Student s;
                    int isNewStudent = 1;
                    int step = 1;
                    int mainExit = 0;

                    while (step >= 1 && step <= 6) {
                        if (step == 1) {
                            printf("\n                +-------------------------------------------------------------+\n");
                            printf("                |                     STUDENT RECORD ENTRY                    |\n");
                            printf("                |       (Enter 0 or -99 to return to Main Menu)               |\n");
                            printf("                +-------------------------------------------------------------+\n");
                            printf("                 Enter Student ID: ");
                            scanf("%d", &s.id);

                            if (s.id == 0 || s.id == -99) {
                                step = 0;
                                mainExit = 1;
                                break;
                            }

                            TreeNode* existing = searchStudent(root, s.id);
                            if (existing != NULL) {
                                s = existing->data;
                                isNewStudent = 0;
                                printf("\n                 [!] Found Existing Student: %s (ID: %d | Dept: %s)\n", s.name, s.id, s.dept);
                            } else {
                                isNewStudent = 1;
                                s.semCount = 0;
                                s.cgpa = 0.0;
                            }
                            step = 2;
                        }

                        if (step == 2) {
                            if (isNewStudent) {
                                getchar();
                                printf("                 Enter Student Name (or type 'back' / '0' for Main Menu): ");
                                fgets(s.name, sizeof(s.name), stdin);
                                s.name[strcspn(s.name, "\n")] = 0;

                                if (strcmp(s.name, "back") == 0 || strcmp(s.name, "BACK") == 0) {
                                    step = 1;
                                    continue;
                                }
                                if (strcmp(s.name, "0") == 0 || strcmp(s.name, "-99") == 0) {
                                    step = 0;
                                    mainExit = 1;
                                    break;
                                }

                                printf("                 Enter Department (e.g. CSE, EEE, BBA): ");
                                scanf("%s", s.dept);
                                if (strcmp(s.dept, "0") == 0 || strcmp(s.dept, "-99") == 0) {
                                    step = 0;
                                    mainExit = 1;
                                    break;
                                }
                            }
                            step = 3;
                        }

                        int targetSem = 1;
                        if (step == 3) {
                            printf("                 Enter Current Semester Number (-1 = Back, -99 = Main Menu): ");
                            scanf("%d", &targetSem);

                            if (targetSem == -99 || targetSem == 0) {
                                step = 0;
                                mainExit = 1;
                                break;
                            }

                            if (targetSem == -1) {
                                step = isNewStudent ? 2 : 1;
                                continue;
                            }

                            if (targetSem > 1) {
                                for (int prev = 1; prev < targetSem; prev++) {
                                    if (hasSemester(s, prev) == -1) {
                                        printf("\n                 [!] Missing record for Previous Semester %d.\n", prev);
                                        float prevSGPA = 0, prevCred = 0;

                                        printf("                 Enter SGPA for Semester %d: ", prev);
                                        scanf("%f", &prevSGPA);
                                        printf("                 Enter Total Credits for Semester %d: ", prev);
                                        scanf("%f", &prevCred);

                                        Semester prevSm;
                                        prevSm.semNumber = prev;
                                        prevSm.numCourses = 0;
                                        prevSm.totalCredits = prevCred;
                                        prevSm.sgpa = prevSGPA;

                                        s.semesters[s.semCount] = prevSm;
                                        s.semCount++;
                                    }
                                }
                            }
                            step = 4;
                        }

                        int semIndex = hasSemester(s, targetSem);
                        if (semIndex == -1) {
                            semIndex = s.semCount;
                            s.semesters[semIndex].semNumber = targetSem;
                            s.semCount++;
                        }

                        Semester* currentSem = &s.semesters[semIndex];

                        if (step == 4) {
                            printf("                 Enter Total Courses for Semester %d (-1 = Back, -99 = Main Menu): ", targetSem);
                            scanf("%d", &currentSem->numCourses);

                            if (currentSem->numCourses == -99 || currentSem->numCourses == 0) {
                                step = 0;
                                mainExit = 1;
                                break;
                            }

                            if (currentSem->numCourses == -1) {
                                step = 3;
                                continue;
                            }

                            if (currentSem->numCourses > MAX_COURSES) currentSem->numCourses = MAX_COURSES;

                            int courseBack = 0;
                            int c = 0;

                            while (c < currentSem->numCourses) {
                                printf("\n-------------------------------------------------------------\n");
                                printf(" [ Course %d Breakdown ] (-1 = Previous Field, -99 = Main Menu)\n", c + 1);

                                Course* cr = &currentSem->courses[c];
                                int markStep = 1;

                                while (markStep >= 1) {
                                    if (markStep == 1) {
                                        printf(" Enter Credit Hours (-1 = Back, -99 = Menu): ");
                                        scanf("%f", &cr->credit);
                                        if (cr->credit == -99) { mainExit = 1; break; }
                                        if (cr->credit == -1) {
                                            if (c > 0) { c--; break; }
                                            else { courseBack = 1; break; }
                                        }

                                        // Detect Lab Course automatically if Credit is 1.50
                                        if (cr->credit >= 1.49f && cr->credit <= 1.51f) {
                                            cr->isLab = 1;
                                            printf(" >> Detected: 1.50 Credit LAB COURSE\n");
                                        } else {
                                            cr->isLab = 0;
                                            printf(" >> Detected: Standard Theory Course (%.1f Credit)\n", cr->credit);
                                        }
                                        markStep = 2;
                                    }

                                    // ================= LAB COURSE INPUT (1.50 Credit) =================
                                    else if (cr->isLab == 1) {
                                        if (markStep == 2) {
                                            printf(" Enter Attendance Mark (10) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->att);
                                            if (cr->att == -99) { mainExit = 1; break; }
                                            if (cr->att == -1) { markStep = 1; continue; }
                                            markStep = 3;
                                        }
                                        else if (markStep == 3) {
                                            printf(" Enter Lab Performance Mark (25) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->labPerf);
                                            if (cr->labPerf == -99) { mainExit = 1; break; }
                                            if (cr->labPerf == -1) { markStep = 2; continue; }
                                            markStep = 4;
                                        }
                                        else if (markStep == 4) {
                                            printf(" Enter Lab Project Mark (25) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->labProj);
                                            if (cr->labProj == -99) { mainExit = 1; break; }
                                            if (cr->labProj == -1) { markStep = 3; continue; }
                                            markStep = 5;
                                        }
                                        else if (markStep == 5) {
                                            printf(" Enter Lab Final Mark (40) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->finalExam);
                                            if (cr->finalExam == -99) { mainExit = 1; break; }
                                            if (cr->finalExam == -1) { markStep = 4; continue; }

                                            cr->q1 = cr->q2 = cr->q3 = 0;
                                            cr->mid = cr->pres = cr->assign = 0;
                                            cr->totalMarks = cr->att + cr->labPerf + cr->labProj + cr->finalExam;
                                            cr->gradePoint = getGradePoint(cr->totalMarks);

                                            printf(" >> [LAB COURSE] Total Marks: %.2f/100  |  Grade Point: %.2f\n", cr->totalMarks, cr->gradePoint);
                                            c++;
                                            break;
                                        }
                                    }

                                    // ================= THEORY COURSE INPUT (Other Credits) =================
                                    else {
                                        if (markStep == 2) {
                                            printf(" Enter Quiz 1 Mark (15) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->q1);
                                            if (cr->q1 == -99) { mainExit = 1; break; }
                                            if (cr->q1 == -1) { markStep = 1; continue; }
                                            markStep = 3;
                                        }
                                        else if (markStep == 3) {
                                            printf(" Enter Quiz 2 Mark (15) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->q2);
                                            if (cr->q2 == -99) { mainExit = 1; break; }
                                            if (cr->q2 == -1) { markStep = 2; continue; }
                                            markStep = 4;
                                        }
                                        else if (markStep == 4) {
                                            printf(" Enter Quiz 3 Mark (15) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->q3);
                                            if (cr->q3 == -99) { mainExit = 1; break; }
                                            if (cr->q3 == -1) { markStep = 3; continue; }
                                            markStep = 5;
                                        }
                                        else if (markStep == 5) {
                                            printf(" Enter Attendance Mark (7) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->att);
                                            if (cr->att == -99) { mainExit = 1; break; }
                                            if (cr->att == -1) { markStep = 4; continue; }
                                            markStep = 6;
                                        }
                                        else if (markStep == 6) {
                                            printf(" Enter Midterm Mark (25) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->mid);
                                            if (cr->mid == -99) { mainExit = 1; break; }
                                            if (cr->mid == -1) { markStep = 5; continue; }
                                            markStep = 7;
                                        }
                                        else if (markStep == 7) {
                                            printf(" Enter Presentation Mark (8) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->pres);
                                            if (cr->pres == -99) { mainExit = 1; break; }
                                            if (cr->pres == -1) { markStep = 6; continue; }
                                            markStep = 8;
                                        }
                                        else if (markStep == 8) {
                                            printf(" Enter Assignment Mark (5) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->assign);
                                            if (cr->assign == -99) { mainExit = 1; break; }
                                            if (cr->assign == -1) { markStep = 7; continue; }
                                            markStep = 9;
                                        }
                                        else if (markStep == 9) {
                                            printf(" Enter Final Exam Mark (40) [-1 = Back, -99 = Menu]: ");
                                            scanf("%f", &cr->finalExam);
                                            if (cr->finalExam == -99) { mainExit = 1; break; }
                                            if (cr->finalExam == -1) { markStep = 8; continue; }

                                            cr->labPerf = cr->labProj = 0;
                                            float quizAvg = (cr->q1 + cr->q2 + cr->q3) / 3.0;
                                            cr->totalMarks = quizAvg + cr->att + cr->mid + cr->pres + cr->assign + cr->finalExam;
                                            cr->gradePoint = getGradePoint(cr->totalMarks);

                                            printf(" >> Total Marks: %.2f/100  |  Grade Point: %.2f\n", cr->totalMarks, cr->gradePoint);
                                            c++;
                                            break;
                                        }
                                    }
                                }

                                if (mainExit) {
                                    step = 0;
                                    break;
                                }

                                if (courseBack) {
                                    step = 4;
                                    break;
                                }
                            }

                            if (mainExit) {
                                step = 0;
                                break;
                            }

                            if (courseBack) continue;

                            float semPoints = 0.0;
                            currentSem->totalCredits = 0.0;
                            for (int i = 0; i < currentSem->numCourses; i++) {
                                semPoints += (currentSem->courses[i].gradePoint * currentSem->courses[i].credit);
                                currentSem->totalCredits += currentSem->courses[i].credit;
                            }

                            if (currentSem->totalCredits > 0) {
                                currentSem->sgpa = semPoints / currentSem->totalCredits;
                            } else {
                                currentSem->sgpa = 0.0;
                            }

                            calculateCGPA(&s);
                            step = 5;
                        }

                        if (step == 5) {
                            int reviewChoice;
                            printf("\n                +-------------------------------------------------------------+\n");
                            printf("                |                       REVIEW DATA                           |\n");
                            printf("                +-------------------------------------------------------------+\n");
                            printf("                  ID: %d | Name: %s | Dept: %s | Total Semesters: %d | CGPA: %.2f\n",
                                   s.id, s.name, s.dept, s.semCount, s.cgpa);
                            printf("                +-------------------------------------------------------------+\n");
                            printf("                  [1] Confirm & Save Record\n");
                            printf("                  [2] Re-enter Details (Edit from ID)\n");
                            printf("                  [0] Discard & Main Menu\n");
                            printf("                  Select Action: ");
                            scanf("%d", &reviewChoice);

                            if (reviewChoice == 1) {
                                root = insertStudent(root, s);
                                saveToFile(root);
                                printf("\n                 [+] Success: Student ID %d saved successfully!\n", s.id);
                                step = 7;
                            } else if (reviewChoice == 2) {
                                step = 1;
                            } else {
                                printf("\n                 [!] Discarded student entry.\n");
                                step = 7;
                            }
                        }
                    }

                    if (mainExit) {
                        mainExitBatch = 1;
                        break;
                    }
                }

                if (mainExitBatch) {
                    printf("\n                 [!] Batch entry cancelled by user.\n");
                }

                returnToMainMenu();
                break;
            }
            case 2: {
                int searchID;
                while (1) {
                    printf("\n                 Enter Student ID to Search (0 to return to Main Menu): ");
                    scanf("%d", &searchID);

                    if (searchID == 0 || searchID == -99) break;

                    TreeNode* result = searchStudent(root, searchID);
                    if (result != NULL) {
                        printDetailedStudentCard(result->data);
                    } else {
                        printf("\n                 [!] Record with Student ID %d not found.\n", searchID);
                    }
                }
                returnToMainMenu();
                break;
            }
            case 3:
                displayRankings(root, "ALL");
                returnToMainMenu();
                break;

            case 4:
                if (root == NULL) {
                    printf("\n                 [!] No student records found in database.\n");
                } else {
                    printf("\n                +====================================================================+\n");
                    printf("                |                       ALL REGISTERED STUDENTS                      |\n");
                    printf("                +============+===========================+==========+---------------+======+\n");
                    printf("                | STUDENT ID | NAME                      | DEPT     | SEM COUNT     | CGPA |\n");
                    printf("                +------------+---------------------------+----------+---------------+------+\n");

                    int foundCount = 0;
                    displayAllInOrder(root, "ALL", &foundCount);
                    printf("                +============+===========================+==========+---------------+======+\n");

                    int viewID;
                    printf("\n                 Enter Student ID to View Detailed Marksheet (0 to return): ");
                    scanf("%d", &viewID);

                    if (viewID != 0 && viewID != -99) {
                        TreeNode* result = searchStudent(root, viewID);
                        if (result != NULL) {
                            printDetailedStudentCard(result->data);
                        } else {
                            printf("\n                 [!] Student ID %d not found.\n", viewID);
                        }
                    }
                }
                returnToMainMenu();
                break;

            case 5:
                displayClassAnalytics(root, "ALL");
                returnToMainMenu();
                break;

            case 6: {
                if (root == NULL) {
                    printf("\n                 [!] No student records found in database.\n");
                } else {
                    printf("\n                +====================================================================+\n");
                    printf("                |                       REGISTERED STUDENTS LIST                     |\n");
                    printf("                +============+===========================+==========+---------------+======+\n");
                    printf("                | STUDENT ID | NAME                      | DEPT     | SEM COUNT     | CGPA |\n");
                    printf("                +------------+---------------------------+----------+---------------+------+\n");

                    int foundCount = 0;
                    displayAllInOrder(root, "ALL", &foundCount);
                    printf("                +============+===========================+==========+---------------+======+\n");

                    int deleteID, deleted = 0;
                    while (1) {
                        printf("\n                 Enter Student ID to Delete (0 or -99 to return to Main Menu): ");
                        scanf("%d", &deleteID);

                        if (deleteID == 0 || deleteID == -99) break;

                        TreeNode* check = searchStudent(root, deleteID);
                        if (check == NULL) {
                            printf("\n                 [!] Record with Student ID %d not found.\n", deleteID);
                            continue;
                        }

                        int confirm;
                        printf("                 Are you sure you want to delete ID %d? (1 = Yes, 0 = No): ", deleteID);
                        scanf("%d", &confirm);

                        if (confirm == 1) {
                            root = deleteStudent(root, deleteID, &deleted);
                            if (deleted) {
                                saveToFile(root);
                                printf("\n                 [+] Success: Student record deleted successfully!\n");
                                break;
                            }
                        } else {
                            printf("\n                 [!] Deletion cancelled.\n");
                        }
                    }
                }
                returnToMainMenu();
                break;
            }

            case 7:
                saveToFile(root);
                freeTree(root);
                printf("\n                +-------------------------------------------------------------+\n");
                printf("                |         All data saved to file. Exiting system.             |\n");
                printf("                +-------------------------------------------------------------+\n");
                return 0;

            default:
                printf("\n                 [!] Invalid choice! Please select an option between 1 and 7.\n");
                returnToMainMenu();
        }
    }

    return 0;
}
